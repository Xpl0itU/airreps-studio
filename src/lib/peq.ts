/**
 * Airoha 10-band Parametric Equalizer (PEQ) engine.
 *
 * Math & binary layout verified directly against FlyCC's `libnative-peq.so`
 * (`band_pass`, `generate_cofe`, `get_cofe_count`) and `PeqStageRealTimeUpdate.java`:
 *   - Peaking EQ: textbook RBJ Audio EQ Cookbook biquads (b0, b1, b2, a1, a2)
 *   - Fixed-point packing per band (10 int16 shorts):
 *       b0 (Q31), b1 (Q30), b2 (Q31), -a1 (Q30), -a2 (Q31) — each split (hi16, lo16)
 *   - Master rescale gain: Q26 split (hi16, lo16)
 *   - Total shorts per sample rate = 10 * numBands + 3
 *   - Sent live over RACE 0x0E03 (DSP_REALTIME_PEQ) for 44.1 kHz (id=1) & 48 kHz (id=2),
 *     and saved persistently to custom NVKEY 0xF27C + slot (relayed to peer bud).
 */

import {
  RACE_CMD,
  RACE_TYPE_RESPONSE,
  RaceClient,
  buildRaceFrame,
  buildWriteNvkeyFrame,
} from "./race";

export type BandFilterType = "peaking" | "lowshelf" | "highshelf";

export interface EqBand {
  freq: number; // Hz (20..20000)
  gain: number; // dB (-12..+12)
  q: number; // Q factor (0.3..10)
  type: BandFilterType;
  enabled: boolean;
}

export interface EqPreset {
  id: string;
  name: string;
  description: string;
  gains: number[]; // 10 band gains in dB
}

export const DEFAULT_FREQUENCIES = [
  32, 64, 125, 250, 500, 1000, 2000, 4000, 8000, 16000,
] as const;

export const CURATED_PRESETS: EqPreset[] = [
  {
    id: "flat",
    name: "Flat",
    description: "Neutral reference with 0 dB across all 10 bands",
    gains: [0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
  },
  {
    id: "airpods-target",
    name: "Pro 3 Balanced",
    description: "Tight sub-bass, clean mids, smooth upper treble",
    gains: [2.0, 1.5, 0.5, -1.0, -0.5, 0.5, 1.5, 1.0, 0.5, 1.0],
  },
  {
    id: "bass-boost",
    name: "Deep Bass",
    description: "Punchy low end without muddying vocals",
    gains: [5.5, 4.5, 2.5, 0.0, -1.0, 0.0, 0.5, 1.0, 1.0, 0.5],
  },
  {
    id: "vocal",
    name: "Vocal Clarity",
    description: "Forward voices and podcasts, reduced boominess",
    gains: [-2.0, -1.5, -0.5, 0.5, 2.0, 3.0, 3.5, 2.0, 0.5, 0.0],
  },
  {
    id: "v-shape",
    name: "Energetic V",
    description: "Lively lows and crisp sparkling highs",
    gains: [4.5, 3.5, 1.5, -1.5, -2.0, -1.0, 1.5, 3.0, 4.0, 3.0],
  },
  {
    id: "treble-smooth",
    name: "Warm & Smooth",
    description: "Tames harsh sibilance for long listening sessions",
    gains: [1.5, 2.0, 1.5, 1.0, 0.0, -0.5, -1.5, -2.5, -2.0, -1.5],
  },
];

export function createDefaultBands(
  gains: number[] = CURATED_PRESETS[0].gains,
): EqBand[] {
  return DEFAULT_FREQUENCIES.map((freq, idx) => ({
    freq,
    gain: gains[idx] ?? 0,
    q: idx === 0 || idx === 9 ? 1.0 : 1.41,
    type: "peaking",
    enabled: true,
  }));
}

/** Encode a 10-band EQ curve into a compact shareable code for AirReps Discord. */
export function encodeEqShareCode(bands: EqBand[], name = "Custom"): string {
  const compact = bands.map((b) => [
    Math.round(b.freq),
    Math.round(b.gain * 10) / 10,
    Math.round(b.q * 100) / 100,
    b.enabled ? 1 : 0,
  ]);
  const json = JSON.stringify({ v: 1, n: name.slice(0, 24), b: compact });
  return `AIRREPS-EQ1:${btoa(unescape(encodeURIComponent(json)))}`;
}

/** Decode a shareable AirReps Discord EQ code back into EqBand[]. */
export function decodeEqShareCode(code: string): {
  name: string;
  bands: EqBand[];
} {
  const trimmed = code.trim();
  const prefix = "AIRREPS-EQ1:";
  if (!trimmed.startsWith(prefix)) {
    throw new Error("Code must start with AIRREPS-EQ1:");
  }
  const raw = decodeURIComponent(escape(atob(trimmed.slice(prefix.length))));
  const parsed = JSON.parse(raw) as { v: number; n?: string; b: number[][] };
  if (
    !Array.isArray(parsed.b) ||
    parsed.b.length === 0 ||
    parsed.b.length > 10
  ) {
    throw new Error("Invalid EQ band array");
  }
  const bands: EqBand[] = parsed.b.map((row, idx) => ({
    freq: Math.max(
      20,
      Math.min(20000, Number(row[0]) || DEFAULT_FREQUENCIES[idx] || 1000),
    ),
    gain: Math.max(-12, Math.min(12, Number(row[1]) || 0)),
    q: Math.max(0.3, Math.min(10, Number(row[2]) || 1.41)),
    type: "peaking",
    enabled: row[3] !== 0,
  }));
  return { name: parsed.n || "Imported", bands };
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

/**
 * Compute combined magnitude response in dB at each frequency (for interactive EQ curve).
 */
export function computeFrequencyResponse(
  bands: EqBand[],
  frequencies: number[],
  sampleRate = 48000,
): number[] {
  const biquads = bands
    .filter((b) => b.enabled)
    .map((b) => designBiquad(b, sampleRate));
  return frequencies.map((f) => {
    const w = (2 * Math.PI * f) / sampleRate;
    const cos1 = Math.cos(w);
    const sin1 = Math.sin(w);
    const cos2 = Math.cos(2 * w);
    const sin2 = Math.sin(2 * w);

    let magSq = 1;
    for (const q of biquads) {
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

function toFixed32(val: number, fracBits: number): number {
  const scaled = Math.trunc(val * Math.pow(2, fracBits));
  return Math.max(-0x80000000, Math.min(0x7fffffff, scaled)) | 0;
}

/**
 * Pack biquad sections into Airoha DSP coefficient array (`10 * N + 3` int16 shorts, LE).
 * Automatically computes safe headroom rescale gain when peak boost > 0 dB.
 */
export function packAirohaCoefShorts(
  bands: EqBand[],
  sampleRate: number,
  masterGainDb?: number,
): Uint8Array {
  const active = bands.filter((b) => b.enabled);
  const count = active.length;
  const shortCount = count * 10 + 3;
  const out = new Uint8Array(shortCount * 2);
  const dv = new DataView(out.buffer);

  // Automatic anti-clipping headroom if caller doesn't specify explicit masterGainDb.
  let rescaleDb = masterGainDb;
  if (rescaleDb === undefined) {
    const maxBoost = Math.max(0, ...active.map((b) => b.gain));
    rescaleDb = maxBoost > 0 ? -Math.min(maxBoost, 12) : 0;
  }
  const linearGain = Math.pow(10, rescaleDb / 20);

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
  for (const band of active) {
    const bq = designBiquad(band, sampleRate);
    writeFixed32AsHiLo(toFixed32(bq.b0, 31));
    writeFixed32AsHiLo(toFixed32(bq.b1, 30));
    writeFixed32AsHiLo(toFixed32(bq.b2, 31));
    writeFixed32AsHiLo(toFixed32(-bq.a1, 30));
    writeFixed32AsHiLo(toFixed32(-bq.a2, 31));
  }
  writeFixed32AsHiLo(toFixed32(linearGain, 26));
  return out;
}

const RATE_TABLE = [
  { id: 1, hz: 44100 }, // Rate.R441
  { id: 2, hz: 48000 }, // Rate.R48
] as const;

/**
 * Build the `DSP_REALTIME_PEQ` (0x0E03) payload matching `PeqStageRealTimeUpdate.java`.
 */
export function buildRealtimePeqFrame(
  bands: EqBand[],
  masterGainDb?: number,
): Uint8Array {
  const rateBlocks = RATE_TABLE.map(({ id, hz }) => {
    const coefBytes = packAirohaCoefShorts(bands, hz, masterGainDb);
    const shortCount = coefBytes.length / 2;
    const block = new Uint8Array(4 + coefBytes.length);
    const dv = new DataView(block.buffer);
    dv.setUint16(0, id, true);
    dv.setUint16(2, shortCount, true);
    block.set(coefBytes, 4);
    return block;
  });

  const totalBody = rateBlocks.reduce((acc, b) => acc + b.length, 0);
  // Header: [phaseId=0][numRates u16 LE][reserved 2 bytes]
  const payload = new Uint8Array(5 + totalBody);
  const dv = new DataView(payload.buffer);
  payload[0] = 0;
  dv.setUint16(1, rateBlocks.length, true);
  payload[3] = 0;
  payload[4] = 0;

  let offset = 5;
  for (const block of rateBlocks) {
    payload.set(block, offset);
    offset += block.length;
  }
  return buildRaceFrame(RACE_CMD.DSP_REALTIME_PEQ, payload);
}

/** Airoha custom PEQ coefficient NVKEY base (`0xF260 + 28 = 0xF27C`). */
export const CUSTOM_PEQ_COEF_NVKEY_BASE = 0xf27c;

export class PeqController {
  constructor(private readonly race: RaceClient) {}

  /** Apply a 10-band EQ curve live to the earbuds DSP (instant preview while playing music). */
  async applyRealtime(
    bands: EqBand[],
    masterGainDb?: number,
  ): Promise<boolean> {
    const frame = buildRealtimePeqFrame(bands, masterGainDb);
    const resp = await this.race.request(
      frame,
      (f) =>
        f.cmd === RACE_CMD.DSP_REALTIME_PEQ && f.type === RACE_TYPE_RESPONSE,
      2000,
    );
    return resp.payload.length > 0 && resp.payload[0] === 0;
  }

  /**
   * Save custom EQ coefficients to flash NVKEY (slot 1..4 → 0xF27C..0xF27F) on both agent & partner.
   * Offset verified against FlyCC `AirohaPEQControl.java:508` (`offset = catId - 101`)
   * and `MgrPeqData.setPeqCoefTargetNvKey` (`0xF260 + 28 + offset`).
   */
  async saveCustomSlot(
    slot: number,
    bands: EqBand[],
    masterGainDb?: number,
  ): Promise<boolean> {
    if (slot < 1 || slot > 4) {
      throw new Error("Custom EQ slot must be 1–4");
    }
    const nvkey = CUSTOM_PEQ_COEF_NVKEY_BASE + (slot - 1);
    // NVKEY payload mirrors the real-time block (without phase byte).
    const rtFrame = buildRealtimePeqFrame(bands, masterGainDb);
    const coefPayload = rtFrame.slice(7); // drop 6-byte RACE header + 1-byte phaseId
    const ok = await this.race.writeNvkey(nvkey, coefPayload);
    if (!ok) return false;

    const peer = await this.race.getPeerDestination();
    if (peer) {
      await this.race.relayFrame(
        buildWriteNvkeyFrame(nvkey, coefPayload),
        peer,
        RACE_CMD.NVKEY_WRITE,
        2000,
      );
    }
    return true;
  }

  /** Switch active hardware EQ group index (0 = Off, 1..N = presets/custom). */
  async setGroupIndex(index: number): Promise<boolean> {
    const payload = new Uint8Array([0x00, 0x00, index & 0xff]);
    const resp = await this.race.request(
      buildRaceFrame(RACE_CMD.HOSTAUDIO_MMI_SET_ENUM, payload),
      (f) => f.cmd === RACE_CMD.HOSTAUDIO_MMI_SET_ENUM,
      1500,
    );
    return resp.payload.length >= 3 && resp.payload[2] === 0;
  }
}
