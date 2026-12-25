/**
 * Airoha 10-band Parametric Equalizer (PEQ) engine.
 *
 * Math & binary layout verified directly against FlyCC's `libnative-peq.so`
 * (`band_pass`, `generate_cofe`, `get_cofe_count`), `AirohaPeqMgr.java`,
 * `PeqStageRealTimeUpdate.java`, and real AB157x `865.10` firmware NVKEYs (`0xE410..0xE436`):
 *   - Peaking / shelf EQ: RBJ Audio EQ Cookbook biquads (b0, b1, b2, a1, a2)
 *   - Fixed-point packing per band (10 int16 shorts):
 *       b0 (Q31), b1 (Q30), b2 (Q31), +a1 (Q30), +a2 (Q31) — each split (hi16, lo16)
 *       (per-band numerator scaling prevents Q31/Q30 clipping on positive boosts,
 *       with the accumulated scale folded into the Q26 master rescale gain)
 *   - Master rescale gain: Q26 split (hi16, lo16)
 *   - Total shorts per sample rate = 10 * numBands + 3
 *   - Sent live over RACE 0x0E03 (DSP_REALTIME_PEQ) for 44.1 kHz (id=1) & 48 kHz (id=2),
 *     and saved persistently to chip-specific NVKEYs on both Agent & Partner:
 *       - AB157x / AB158x / AB1568_V3: coef `0xE42C..0xE42F`, group table `0xE402` (via `0xE401`)
 *       - AB1562 / legacy:             coef `0xF27C..0xF27F`, group table `0xF234` (via `0xF233`)
 */

import {
  RACE_CMD,
  RACE_TYPE_RESPONSE,
  RaceClient,
  buildRaceFrame,
  buildWriteNvkeyFrame,
} from "./race";
import { StudioError } from "./say";

export type BandFilterType = "peaking" | "lowshelf" | "highshelf";

export interface EqBand {
  freq: number; // Hz (20..20000)
  gain: number; // dB (-12..+12)
  q: number; // Q factor (0.3..10)
  type: BandFilterType;
  enabled: boolean;
}

export const DEFAULT_FREQUENCIES = [
  32, 64, 125, 250, 500, 1000, 2000, 4000, 8000, 16000,
] as const;

/** The ready-made sounds: gains in dB for the usual ten bands. Names: `sound.preset.<id>`. */
export const CURATED_PRESETS = [
  { id: "flat", gains: [0, 0, 0, 0, 0, 0, 0, 0, 0, 0] },
  { id: "airpods-target", gains: [2.0, 1.5, 0.5, -1.0, -0.5, 0.5, 1.5, 1.0, 0.5, 1.0] },
  { id: "bass-boost", gains: [5.5, 4.5, 2.5, 0.0, -1.0, 0.0, 0.5, 1.0, 1.0, 0.5] },
  { id: "vocal", gains: [-2.0, -1.5, -0.5, 0.5, 2.0, 3.0, 3.5, 2.0, 0.5, 0.0] },
  { id: "v-shape", gains: [4.5, 3.5, 1.5, -1.5, -2.0, -1.0, 1.5, 3.0, 4.0, 3.0] },
  { id: "treble-smooth", gains: [1.5, 2.0, 1.5, 1.0, 0.0, -0.5, -1.5, -2.5, -2.0, -1.5] },
  { id: "soft-bass", gains: [3.0, 3.0, 2.0, 0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0] },
  { id: "clean-bass", gains: [-1.0, -2.5, -3.5, -3.0, -1.0, 0.0, 0.0, 0.0, 0.0, 0.0] },
  { id: "detail", gains: [0.0, 0.0, 0.0, 0.0, 0.0, 0.5, 1.5, 2.5, 3.0, 2.5] },
  { id: "less-sharp", gains: [0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0, -3.5, -3.0, -1.5] },
  { id: "acoustic", gains: [0.5, 1.0, 1.5, 1.0, 0.0, 0.5, 1.0, 1.5, 2.0, 1.5] },
  { id: "podcast", gains: [-6.0, -5.0, -2.5, 0.0, 1.5, 3.0, 3.5, 2.0, -1.0, -3.0] },
  { id: "movies", gains: [4.0, 3.0, 1.0, -1.0, 0.0, 1.5, 2.5, 1.5, 0.5, 0.0] },
  { id: "games", gains: [-2.0, -1.0, 0.0, -1.0, 0.0, 1.5, 3.0, 3.5, 2.0, 0.5] },
  { id: "quiet", gains: [5.0, 4.0, 2.0, 0.0, 0.0, 0.0, 0.0, 1.0, 2.5, 3.0] },
  { id: "travel", gains: [3.5, 3.0, 1.5, 0.0, 0.5, 1.5, 2.0, 1.5, 0.5, 0.0] },
] as const;

export type PresetId = (typeof CURATED_PRESETS)[number]["id"];

export function createDefaultBands(
  gains: readonly number[] = CURATED_PRESETS[0].gains,
): EqBand[] {
  return DEFAULT_FREQUENCIES.map((freq, idx) => ({
    freq,
    gain: gains[idx] ?? 0,
    q: idx === 0 || idx === 9 ? 1.0 : 1.41,
    type: "peaking",
    enabled: true,
  }));
}

/** The editor always shows ten bands: a shorter curve gets the missing ones, switched off. */
export function padBandsToTen(bands: readonly EqBand[]): EqBand[] {
  return createDefaultBands().map((usual, i) => bands[i] ?? { ...usual, enabled: false });
}

export interface Biquad {
  b0: number;
  b1: number;
  b2: number;
  a1: number;
  a2: number;
}

/**
 * RBJ Audio EQ Cookbook biquad design (matches `libnative-peq.so` `band_pass`).
 */
export function designBiquad(band: EqBand, sampleRate: number): Biquad {
  if (!band.enabled || Math.abs(band.gain) < 0.001) {
    return { b0: 1, b1: 0, b2: 0, a1: 0, a2: 0 };
  }
  const freq = Math.max(10, Math.min(sampleRate * 0.45, band.freq));
  const q = Math.max(0.1, Math.min(20, band.q));
  const w0 = (2 * Math.PI * freq) / sampleRate;
  const cosW0 = Math.cos(w0);
  const sinW0 = Math.sin(w0);
  const A = Math.pow(10, band.gain / 40);
  const alpha = sinW0 / (2 * q);

  let b0: number;
  let b1: number;
  let b2: number;
  let a0: number;
  let a1: number;
  let a2: number;

  if (band.type === "lowshelf") {
    const twoSqrtAAlpha = 2 * Math.sqrt(A) * alpha;
    b0 = A * (A + 1 - (A - 1) * cosW0 + twoSqrtAAlpha);
    b1 = 2 * A * (A - 1 - (A + 1) * cosW0);
    b2 = A * (A + 1 - (A - 1) * cosW0 - twoSqrtAAlpha);
    a0 = A + 1 + (A - 1) * cosW0 + twoSqrtAAlpha;
    a1 = -2 * (A - 1 + (A + 1) * cosW0);
    a2 = A + 1 + (A - 1) * cosW0 - twoSqrtAAlpha;
  } else if (band.type === "highshelf") {
    const twoSqrtAAlpha = 2 * Math.sqrt(A) * alpha;
    b0 = A * (A + 1 + (A - 1) * cosW0 + twoSqrtAAlpha);
    b1 = -2 * A * (A - 1 + (A + 1) * cosW0);
    b2 = A * (A + 1 + (A - 1) * cosW0 - twoSqrtAAlpha);
    a0 = A + 1 - (A - 1) * cosW0 + twoSqrtAAlpha;
    a1 = 2 * (A - 1 - (A + 1) * cosW0);
    a2 = A + 1 - (A - 1) * cosW0 - twoSqrtAAlpha;
  } else {
    // Peaking EQ (matches `_Z9band_passddddPd`)
    b0 = 1 + alpha * A;
    b1 = -2 * cosW0;
    b2 = 1 - alpha * A;
    a0 = 1 + alpha / A;
    a1 = -2 * cosW0;
    a2 = 1 - alpha / A;
  }

  return {
    b0: b0 / a0,
    b1: b1 / a0,
    b2: b2 / a0,
    a1: a1 / a0,
    a2: a2 / a0,
  };
}

/** Combined magnitude in dB of a chain of filters at each frequency. */
export function sectionResponseDb(
  sections: readonly Biquad[],
  frequencies: readonly number[],
  sampleRate: number,
): number[] {
  return frequencies.map((f) => {
    const w = (2 * Math.PI * f) / sampleRate;
    const cos1 = Math.cos(w);
    const sin1 = Math.sin(w);
    const cos2 = Math.cos(2 * w);
    const sin2 = Math.sin(2 * w);

    let magSq = 1;
    for (const q of sections) {
      const numRe = q.b0 + q.b1 * cos1 + q.b2 * cos2;
      const numIm = -(q.b1 * sin1 + q.b2 * sin2);
      const denRe = 1 + q.a1 * cos1 + q.a2 * cos2;
      const denIm = -(q.a1 * sin1 + q.a2 * sin2);
      const denMagSq = denRe * denRe + denIm * denIm;
      if (denMagSq > 1e-18) {
        magSq *= (numRe * numRe + numIm * numIm) / denMagSq;
      }
    }
    return 10 * Math.log10(Math.max(1e-12, magSq));
  });
}

/** The curve in dB at each frequency, for the graph and for matching loudness. */
export function computeFrequencyResponse(
  bands: readonly EqBand[],
  frequencies: readonly number[],
  sampleRate = 48000,
): number[] {
  const sections = bands.filter((b) => b.enabled).map((b) => designBiquad(b, sampleRate));
  return sectionResponseDb(sections, frequencies, sampleRate);
}

/** The two rates every curve is stored for. */
export const EQ_RATES = [
  { id: 1, hz: 44100 }, // Rate.R441
  { id: 2, hz: 48000 }, // Rate.R48
] as const;

/** Filters that aren't bands, one list per rate: the parts of a maker's sound kept as they are. */
export type SectionsByRate = Record<44100 | 48000, Biquad[]>;

const PEAK_GRID = Array.from({ length: 200 }, (_, i) => 20 * 1000 ** (i / 199));

/** Highest point of a curve given as a function of frequency. `extra`: points to look at too. */
export function peakDb(response: (freqs: readonly number[]) => number[], extra: readonly number[] = []): number {
  return Math.max(...response([...PEAK_GRID, ...extra]));
}

/**
 * The highest point of these bands together, which can be below 0. Bands next to each other
 * add up: four low bands at +6 dB peak at +9.3 dB, so the largest single band says too little.
 */
export function bandsPeakDb(bands: readonly EqBand[]): number {
  // Narrow bands peak between the grid points.
  const centers = bands.filter((b) => b.enabled).map((b) => b.freq);
  return Math.max(
    ...EQ_RATES.map(({ hz }) => peakDb((freqs) => computeFrequencyResponse(bands, freqs, hz), centers)),
  );
}

/**
 * Level change that keeps a curve from distorting: a boost ends at 0 dB, a cut is left alone.
 * Used for the coefficients, for the browser preview and for what the page says about it.
 */
export function headroomDb(bands: readonly EqBand[]): number {
  if (!bands.some((b) => b.enabled && b.gain > 0)) return 0;
  return Math.min(0, -bandsPeakDb(bands));
}

function toFixed32(val: number, fracBits: number): number {
  const scaled = Math.trunc(val * Math.pow(2, fracBits));
  return Math.max(-0x80000000, Math.min(0x7fffffff, scaled)) | 0;
}

/**
 * Pack biquad sections into Airoha DSP coefficient array (`10 * N + 3` int16 shorts, LE).
 * Without `masterGainDb` the level comes from `headroomDb()`, so a boost never distorts.
 */
export function packAirohaCoefShorts(
  bands: EqBand[],
  sampleRate: 44100 | 48000,
  masterGainDb?: number,
  other?: SectionsByRate,
): Uint8Array {
  const sections = [
    ...(other?.[sampleRate] ?? []),
    ...bands.filter((b) => b.enabled).map((b) => designBiquad(b, sampleRate)),
  ];
  const count = sections.length;
  const shortCount = count * 10 + 3;
  const out = new Uint8Array(shortCount * 2);
  const dv = new DataView(out.buffer);

  const linearGain = Math.pow(10, (masterGainDb ?? headroomDb(bands)) / 20);

  let pos = 0;
  const writeShort = (s: number) => {
    dv.setInt16(pos, s, true);
    pos += 2;
  };
  const writeFixed32AsHiLo = (fixed: number) => {
    const hi = (fixed >> 16) & 0xffff;
    const lo = fixed & 0xffff;
    writeShort(hi > 0x7fff ? hi - 0x10000 : hi);
    writeShort(lo > 0x7fff ? lo - 0x10000 : lo);
  };

  writeShort(count);
  let totalNumeratorScale = 1;
  for (const bq of sections) {
    // Keep b0, b2 strictly inside Q31 [-1, +1) and b1 strictly inside Q30 [-2, +2),
    // folding the scale factor into masterGain just like `libnative-peq.so` `generate_cofe`.
    const scale = Math.max(
      1,
      Math.abs(bq.b0) / 0.999999,
      Math.abs(bq.b1) / 1.999998,
      Math.abs(bq.b2) / 0.999999,
    );
    totalNumeratorScale *= scale;
    writeFixed32AsHiLo(toFixed32(bq.b0 / scale, 31));
    writeFixed32AsHiLo(toFixed32(bq.b1 / scale, 30));
    writeFixed32AsHiLo(toFixed32(bq.b2 / scale, 31));
    // Verified against libnative-peq.so (`generate_cofe` 0x12a44..0x12ae4) and
    // AB157x 865.10 stock NVKEYs (0xE410..0xE436): Airoha DSP stores +a1 (Q30) and +a2 (Q31).
    writeFixed32AsHiLo(toFixed32(bq.a1, 30));
    writeFixed32AsHiLo(toFixed32(bq.a2, 31));
  }
  writeFixed32AsHiLo(toFixed32(linearGain * totalNumeratorScale, 26));
  return out;
}

/**
 * The coefficient record of one curve, the same bytes the earbuds keep per group
 * (`AirohaPeqMgr.genSaveCoefPayload`): `[numRates u16][0 u16]`, then per rate
 * `[rateId u16][shortCount u16][shorts…]`. `other` comes first and needs an explicit level.
 */
export function buildSavePeqCoefPayload(
  bands: EqBand[],
  masterGainDb?: number,
  other?: SectionsByRate,
): Uint8Array {
  const rateBlocks = EQ_RATES.map(({ id, hz }) => {
    const coefBytes = packAirohaCoefShorts(bands, hz, masterGainDb, other);
    const block = new Uint8Array(4 + coefBytes.length);
    const dv = new DataView(block.buffer);
    dv.setUint16(0, id, true);
    dv.setUint16(2, coefBytes.length / 2, true);
    block.set(coefBytes, 4);
    return block;
  });
  const payload = new Uint8Array(4 + rateBlocks.reduce((sum, b) => sum + b.length, 0));
  new DataView(payload.buffer).setUint16(0, rateBlocks.length, true);
  let offset = 4;
  for (const block of rateBlocks) {
    payload.set(block, offset);
    offset += block.length;
  }
  return payload;
}

/** `DSP_REALTIME_PEQ` (0x0E03) for a coefficient record: phase 0, then the record itself. */
export function buildRealtimeCoefFrame(coefs: Uint8Array): Uint8Array {
  const payload = new Uint8Array(1 + coefs.length);
  payload.set(coefs, 1);
  return buildRaceFrame(RACE_CMD.DSP_REALTIME_PEQ, payload);
}

/** Matches `PeqStageRealTimeUpdate.java`. */
export function buildRealtimePeqFrame(
  bands: EqBand[],
  masterGainDb?: number,
): Uint8Array {
  return buildRealtimeCoefFrame(buildSavePeqCoefPayload(bands, masterGainDb));
}

export type PeqChipFamily = "ab157x" | "ab1562";

export interface PeqNvkeyMap {
  readonly audioPath: number;
  readonly groupBase: number;
  readonly coefBase: number;
  readonly customCoefBase: number;
}

/**
 * AB157x / AB158x / AB1568_V3 PEQ NVKEY map (`AirohaPeqMgr.setChipType` + `MgrPeqData`):
 *   - `0xE401`: Audio path -> PEQ subset map (`[numPaths u16][pathId u16, subsetNvkey u16]...`)
 *   - `0xE402`: A2DP PEQ subset group list
 *   - `0xE410`: Preset coefficient base (`+28` = `0xE42C..0xE42F` for custom slots 1..4)
 */
export const PEQ_NVKEY_AB157X: PeqNvkeyMap = {
  audioPath: 0xe401,
  groupBase: 0xe402,
  coefBase: 0xe410,
  customCoefBase: 0xe42c,
};

/**
 * Legacy AB1562 / AB155x PEQ NVKEY map (`AirohaPeqMgr.setChipType` + `MgrPeqData`):
 *   - `0xF233`: Audio path -> PEQ subset map
 *   - `0xF234`: A2DP PEQ subset group list
 *   - `0xF260`: Preset coefficient base (`+28` = `0xF27C..0xF27F` for custom slots 1..4)
 */
export const PEQ_NVKEY_AB1562: PeqNvkeyMap = {
  audioPath: 0xf233,
  groupBase: 0xf234,
  coefBase: 0xf260,
  customCoefBase: 0xf27c,
};

/** AB157x/AB158x/AB1568 custom PEQ coefficient NVKEY base (`0xE410 + 28 = 0xE42C`). */
export const CUSTOM_PEQ_COEF_NVKEY_BASE_AB157X = PEQ_NVKEY_AB157X.customCoefBase;
/** AB1562 custom PEQ coefficient NVKEY base (`0xF260 + 28 = 0xF27C`). */
export const CUSTOM_PEQ_COEF_NVKEY_BASE_AB1562 = PEQ_NVKEY_AB1562.customCoefBase;
/** Default custom PEQ coefficient NVKEY base (AB157x: `0xE42C`). */
export const CUSTOM_PEQ_COEF_NVKEY_BASE = CUSTOM_PEQ_COEF_NVKEY_BASE_AB157X;

/** Classify an Airoha chip/build string into its PEQ NVKEY family (defaults to `"ab157x"`). */
export function detectPeqChipFamily(
  chipOrBuildInfo?: string | null,
): PeqChipFamily {
  if (!chipOrBuildInfo) return "ab157x";
  if (/AB15(62|5\d)/i.test(chipOrBuildInfo)) return "ab1562";
  if (/AB15(7\d|8\d|68|65)/i.test(chipOrBuildInfo)) return "ab157x";
  return "ab157x";
}

export function getPeqNvkeyMap(family: PeqChipFamily): PeqNvkeyMap {
  return family === "ab1562" ? PEQ_NVKEY_AB1562 : PEQ_NVKEY_AB157X;
}

/**
 * Parse `NVKEY_AUDIO_PATH` (`0xE401` / `0xF233`) to resolve the A2DP (`audioPathId === 0`)
 * PEQ group subset NVKEY (`PeqStageReadAudiPath.java`).
 */
export function parsePeqAudioPathSubsetKey(
  raw: Uint8Array | null,
  fallbackGroupBase: number,
): number {
  if (!raw?.length) return fallbackGroupBase;
  if (raw.length < 2) throw new Error("Incomplete EQ audio path.");
  const dv = new DataView(raw.buffer, raw.byteOffset, raw.byteLength);
  const numPaths = dv.getUint16(0, true);
  if (2 + 4 * numPaths > raw.length) throw new Error("Incomplete EQ audio path.");
  for (let i = 0; i < numPaths; i++) {
    const off = 2 + i * 4;
    const pathId = dv.getUint16(off, true);
    const subsetKey = dv.getUint16(off + 2, true);
    if (pathId === 0 && subsetKey !== 0) {
      return subsetKey;
    }
  }
  return fallbackGroupBase;
}

/**
 * Ensure `targetCoefNvkey` is registered in the PEQ subset group NVKEY (`0xE402` / `0xF234`),
 * matching `PeqStageReadPeqSubset.java` & `PeqStageUpdatePeqSubset.java`.
 *
 * Binary layout:
 *   `[numSets: u16 LE]` followed by `numSets` entries of:
 *   `[numPhases: u16 LE]` followed by `numPhases` pairs of `[phaseId: u16 LE, coefNvkey: u16 LE]`
 */
export function upsertPeqSubsetNvkey(
  existing: Uint8Array | null,
  targetCoefNvkey: number,
): { bytes: Uint8Array; groupIndex: number; added: boolean } {
  const keyLo = targetCoefNvkey & 0xff;
  const keyHi = (targetCoefNvkey >> 8) & 0xff;
  const isBlank =
    !existing ||
    existing.length < 2 ||
    existing.every((b) => b === 0);

  if (isBlank) {
    return {
      bytes: new Uint8Array([0x01, 0x00, 0x01, 0x00, 0x00, 0x00, keyLo, keyHi]),
      groupIndex: 1,
      added: true,
    };
  }

  const match = findPeqGroupIndex(existing, targetCoefNvkey);
  if (match !== undefined) {
    return { bytes: new Uint8Array(existing), groupIndex: match, added: false };
  }

  const numSets = new DataView(existing.buffer, existing.byteOffset, existing.byteLength).getUint16(0, true);
  const next = new Uint8Array(existing.length + 6);
  next.set(existing, 0);
  const nextDv = new DataView(next.buffer);
  nextDv.setUint16(0, numSets + 1, true);
  next.set([0x01, 0x00, 0x00, 0x00, keyLo, keyHi], existing.length);
  return {
    bytes: next,
    groupIndex: numSets + 1,
    added: true,
  };
}

/** One entry of the earbuds' list of sounds. */
export interface PeqGroup {
  /** 1-based, as 0x0900 counts them. */
  group: number;
  /** Coefficient NVKEY of every phase; playback uses the first. */
  coefKeys: number[];
}

/**
 * The whole group list (layout: see `upsertPeqSubsetNvkey`). Throws when it is cut short: a
 * list that does not parse to the end never vouches for any of its entries.
 */
export function parsePeqGroups(raw: Uint8Array): PeqGroup[] {
  const short = () => new Error("Incomplete EQ preset list.");
  if (raw.length < 2) throw short();
  const dv = new DataView(raw.buffer, raw.byteOffset, raw.byteLength);
  const groups: PeqGroup[] = [];
  let pos = 2;
  for (let group = 1; group <= dv.getUint16(0, true); group++) {
    if (pos + 2 > raw.length) throw short();
    const phases = dv.getUint16(pos, true);
    pos += 2;
    if (pos + 4 * phases > raw.length) throw short();
    const coefKeys = Array.from({ length: phases }, (_, p) => dv.getUint16(pos + 4 * p + 2, true));
    groups.push({ group, coefKeys });
    pos += 4 * phases;
  }
  return groups;
}

export function findPeqGroupIndex(existing: Uint8Array, targetCoefNvkey: number): number | undefined {
  return parsePeqGroups(existing).find((g) => g.coefKeys.includes(targetCoefNvkey & 0xffff))?.group;
}

/**
 * The same list is counted in two ways, and mixing them switches on the neighbouring sound:
 * PEQ groups (0x0900) start at 1, the preset in setting 10 starts at 0.
 */
export const groupToPresetIndex = (group: number): number => group - 1;
export const presetIndexToGroup = (index: number): number => index + 1;

/**
 * How many groups the earbuds' EQ preset list registers (valid group indexes are
 * 1..count). Read-only. Null when the list cannot be read or does not parse: an unknown
 * list never vouches for a group.
 */
export async function readPeqGroupCount(
  race: RaceClient,
  map: PeqNvkeyMap,
): Promise<number | null> {
  try {
    const path = await race.readNvkey(map.audioPath);
    if (!path) return null;
    const subset = await race.readNvkey(parsePeqAudioPathSubsetKey(path, map.groupBase));
    if (!subset) return null;
    return parsePeqGroups(subset).length;
  } catch {
    return null;
  }
}

/** A successful empty read can initialize a group. A failed read must never replace it. */
export async function preparePeqGroupUpdate(
  race: RaceClient,
  map: PeqNvkeyMap,
  coefNvkey: number,
) {
  // A timeout, a rejected read and a malformed reply all mean "unknown", and writing a
  // list built from an unknown one would drop every preset already registered.
  const read = async (nvkey: number): Promise<Uint8Array> => {
    const raw = await race.readNvkey(nvkey).catch(() => null);
    if (!raw) throw new StudioError("sound.errListUnread");
    return raw;
  };
  const subsetNvkey = parsePeqAudioPathSubsetKey(await read(map.audioPath), map.groupBase);
  const subset = await read(subsetNvkey);
  if (subset.length === 1) throw new StudioError("sound.errListUnread");
  return { subsetNvkey, ...upsertPeqSubsetNvkey(subset, coefNvkey) };
}

export interface SaveCustomSlotOptions {
  /** Override auto-detected chip family (`"ab157x"` -> `0xE42C..0xE42F`, `"ab1562"` -> `0xF27C..0xF27F`). */
  chipFamily?: PeqChipFamily;
  /** Also activate the saved custom slot's group index via `0x0900` (default: false). */
  activate?: boolean;
  /** Register the custom slot NVKEY in the group subset table (`0xE402` / `0xF234`, default: true). */
  registerGroup?: boolean;
  /** An earlier save to this slot missed the other earbud, so its group list may lack the slot. */
  partnerMissedIt?: boolean;
}

export interface SaveCustomSlotResult {
  ok: boolean;
  /** 1-based PEQ group index registered in `0xE402` / `0xF234` (null when `registerGroup: false` or write failed). */
  groupIndex: number | null;
  /** True when `options.activate` succeeded in activating `groupIndex` via `0x0900`. */
  activated: boolean;
  /**
   * `missing`: only the connected earbud was reachable, so left and right now differ. Also
   * the answer of a headset that has no second half.
   */
  partner: "written" | "missing";
}

/**
 * `slots`: a save or restore ended, also a failed one, so the slots may hold something else.
 * `choice`: the earbuds loaded a stored sound, which ends a temporary curve.
 */
export type PeqChange = "slots" | "choice";

export class PeqController {
  private chipFamily: PeqChipFamily | null;

  constructor(
    private readonly race: RaceClient,
    chipFamily?: PeqChipFamily,
  ) {
    this.chipFamily = chipFamily ?? null;
  }

  setChipFamily(family: PeqChipFamily): void {
    this.chipFamily = family;
  }

  /** Resolve chip family lazily from `race.readChipName()`, defaulting to `"ab157x"`. */
  async resolveChipFamily(): Promise<PeqChipFamily> {
    if (this.chipFamily) return this.chipFamily;
    try {
      const chip = await this.race.readChipName(1200);
      this.chipFamily = detectPeqChipFamily(chip);
    } catch {
      this.chipFamily = "ab157x";
    }
    return this.chipFamily;
  }

  /** Apply a 10-band EQ curve live to the earbuds DSP (instant preview while playing music). */
  async applyRealtime(
    bands: EqBand[],
    masterGainDb?: number,
  ): Promise<boolean> {
    return this.applyRealtimeCoefs(buildSavePeqCoefPayload(bands, masterGainDb));
  }

  /** The same for a ready coefficient record. False when the earbuds refuse it. */
  async applyRealtimeCoefs(coefs: Uint8Array): Promise<boolean> {
    const resp = await this.race.request(
      buildRealtimeCoefFrame(coefs),
      (f) =>
        f.cmd === RACE_CMD.DSP_REALTIME_PEQ && f.type === RACE_TYPE_RESPONSE,
      2000,
    );
    return resp.payload.length > 0 && resp.payload[0] === 0;
  }

  /**
   * Save custom EQ coefficients to flash NVKEY (slot 1..4) on both Agent & Partner
   * and register the slot in the A2DP PEQ subset group NVKEY (`0xE402` on AB157x/AB1568,
   * `0xF234` on AB1562) so the earbuds persist and expose the custom slot after reboot.
   *
   * Verified against FlyCC `AirohaPeqMgr.java`, `MgrPeqData.java`,
   * `PeqStageSaveCoef.java`, and `PeqStageUpdatePeqSubset.java`.
   */
  async saveCustomSlot(
    slot: number,
    bands: EqBand[],
    masterGainDb?: number,
    options?: SaveCustomSlotOptions,
  ): Promise<boolean> {
    const res = await this.saveCustomSlotDetailed(
      slot,
      bands,
      masterGainDb,
      options,
    );
    return res.ok;
  }

  /**
   * Same as `saveCustomSlot()`, but also returns the registered 1-based PEQ
   * `groupIndex` and whether hardware activation (`0x0900`) succeeded.
   */
  async saveCustomSlotDetailed(
    slot: number,
    bands: EqBand[],
    masterGainDb?: number,
    options?: SaveCustomSlotOptions,
  ): Promise<SaveCustomSlotResult> {
    return this.saveSlotCoefs(slot, buildSavePeqCoefPayload(bands, masterGainDb), options);
  }

  /** The same for a ready coefficient record, such as one read from this slot earlier. */
  async saveSlotCoefs(
    slot: number,
    coefs: Uint8Array,
    options?: SaveCustomSlotOptions,
  ): Promise<SaveCustomSlotResult> {
    return this.withPresetWrite(() => this.writeCustomSlot(slot, coefs, options));
  }

  private presetWriteInProgress = false;
  private readonly listeners = new Set<(what: PeqChange) => void>();

  onChange(listener: (what: PeqChange) => void): () => void {
    this.listeners.add(listener);
    return () => this.listeners.delete(listener);
  }

  private changed(what: PeqChange): void {
    for (const listener of this.listeners) listener(what);
  }

  // RACE serializes individual commands, but saves and restores share a read-modify-write.
  async withPresetWrite<T>(write: () => Promise<T>): Promise<T> {
    if (this.presetWriteInProgress) {
      throw new StudioError("sound.errSaveBusy");
    }
    this.presetWriteInProgress = true;
    try {
      return await write();
    } finally {
      this.presetWriteInProgress = false;
      this.changed("slots");
    }
  }

  private async writeCustomSlot(
    slot: number,
    coefPayload: Uint8Array,
    options?: SaveCustomSlotOptions,
  ): Promise<SaveCustomSlotResult> {
    if (!Number.isInteger(slot) || slot < 1 || slot > 4) {
      throw new Error("Custom EQ slot must be 1–4");
    }
    const family = options?.chipFamily ?? (await this.resolveChipFamily());
    const map = getPeqNvkeyMap(family);
    const nvkey = map.customCoefBase + (slot - 1);

    const updated =
      options?.registerGroup === false
        ? null
        : await preparePeqGroupUpdate(this.race, map, nvkey);

    const ok = await this.race.writeNvkey(nvkey, coefPayload);
    if (!ok) return { ok: false, groupIndex: null, activated: false, partner: "missing" };

    const peer = await this.race.getPeerDestination();
    let partner: SaveCustomSlotResult["partner"] = peer ? "written" : "missing";
    // The other earbud can go back into its case at any moment. This one already has the
    // sound, so that is not a failed save, but the caller has to say it.
    const copyToPartner = async (key: number, value: Uint8Array) => {
      if (!peer || partner !== "written") return;
      await this.race
        .relayFrame(buildWriteNvkeyFrame(key, value), peer, RACE_CMD.NVKEY_WRITE, 2000)
        .catch(() => (partner = "missing"));
    };
    await copyToPartner(nvkey, coefPayload);

    const groupIndex = updated?.groupIndex ?? null;
    if (updated?.added) {
      const subsetOk = await this.race.writeNvkey(updated.subsetNvkey, updated.bytes);
      if (!subsetOk) return { ok: false, groupIndex: null, activated: false, partner };
    }
    if (updated && (updated.added || options?.partnerMissedIt)) {
      await copyToPartner(updated.subsetNvkey, updated.bytes);
    }

    let activated = false;
    if (options?.activate && groupIndex !== null) {
      try {
        activated = await this.setGroupIndex(groupIndex);
      } catch {
        activated = false;
      }
    }
    return { ok: true, groupIndex, activated, partner };
  }

  /** Switch active hardware EQ group index (0 = Off, 1..N = presets/custom). */
  async setGroupIndex(index: number): Promise<boolean> {
    const payload = new Uint8Array([0x00, 0x00, index & 0xff]);
    const resp = await this.race.request(
      buildRaceFrame(RACE_CMD.HOSTAUDIO_MMI_SET_ENUM, payload),
      (f) => f.cmd === RACE_CMD.HOSTAUDIO_MMI_SET_ENUM,
      1500,
    );
    const chosen = resp.payload.length >= 3 && resp.payload[2] === 0;
    if (chosen) this.changed("choice");
    return chosen;
  }

  /** Query active hardware EQ group index (`HOSTAUDIO_MMI_GET_ENUM` module 0). */
  async getGroupIndex(): Promise<number | null> {
    const resp = await this.race.request(
      buildRaceFrame(
        RACE_CMD.HOSTAUDIO_MMI_GET_ENUM,
        new Uint8Array([0x00, 0x00]),
      ),
      (f) =>
        f.cmd === RACE_CMD.HOSTAUDIO_MMI_GET_ENUM &&
        f.type === RACE_TYPE_RESPONSE,
      1500,
    );
    if (
      resp.payload.length >= 4 &&
      (resp.payload[0] | (resp.payload[1] << 8)) === 0 &&
      resp.payload[2] === 0
    ) {
      return resp.payload[3];
    }
    return null;
  }
}
