/**
 * The owner's own sound on Huilian earbuds: the file they keep it in, and how a curve from
 * Studio fits the bands they have.
 *
 * The file (StarFun: `.eq2`, `libuparser-lib.so: buildEq2DataBuffer`) is a list of values, each
 * with a kind, a band and a number. Some earbuds take every kind. Others only take gains: a
 * Pro 3 V7 (AR-BC4D42) has 14 bands whose frequency and width can't be changed.
 */
import {
  HUILIAN_EQ_PARAM_TYPE as KIND,
  crc16Ccitt,
  decodeHuilianFilterType,
  encodeHuilianFilterType,
  type HuilianCustomEqBand,
  type HuilianCustomEqCapabilities,
  type HuilianCustomEqConfig,
} from "./huilian";
import { DEFAULT_FREQUENCIES, computeFrequencyResponse, createDefaultBands, type EqBand } from "./peq";
import { fitBands } from "./peqFit";

/** Page 0 of the file is music; the others are microphones and noise cancelling. */
const MUSIC = 0;
/** "User defined". StarFun writes this one, and earbuds answer 1 to `SLEQ` (AR-BC4D42). */
const OWN = "UDEQ";
const MAGICS = [OWN, "SLEQ", "CLEQ"];
/** The order StarFun writes the values of a band in. */
const ORDER = [KIND.FREQ, KIND.GAIN, KIND.Q, KIND.FILTER_TYPE, KIND.ENABLE] as const;
/** What StarFun shows when the earbuds have no file, and what a Pro 3 V7 reports. */
const FOURTEEN = [25, 50, 75, 150, 300, 600, 1000, 2000, 3000, 6000, 8000, 10000, 12000, 16000];
const WIDE_Q = 0.75;

interface Value {
  kind: number;
  band: number;
  value: number;
}

/** The bands as the earbuds have them, whatever their gains are. */
export interface HuilianBands {
  bands: { freq: number; q: number; type: number }[];
  /** Which values their file holds. A save writes the same ones back. */
  kinds: number[];
}

export interface HuilianEqFile {
  /** Null when the file is damaged, for example by a save that was cut short. */
  config: HuilianCustomEqConfig | null;
  layout: HuilianBands | null;
}

function valuesIn(bytes: Uint8Array): Value[] {
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  const values: Value[] = [];
  for (let at = 0; at + 8 <= bytes.length; at += 8) {
    const value = view.getFloat32(at + 4, true);
    if (bytes[at] === MUSIC && Number.isFinite(value)) values.push({ kind: bytes[at + 1], band: bytes[at + 2], value });
  }
  return values;
}

function configOf(values: Value[], fixedType: boolean): HuilianCustomEqConfig {
  const bands = new Map<number, HuilianCustomEqBand>();
  let preGain = 0;
  for (const { kind, band, value } of values) {
    if (kind === KIND.INPUT_VOLUME) preGain = value;
    if (!(ORDER as readonly number[]).includes(kind)) continue;
    const b = bands.get(band) ?? {
      freq: DEFAULT_FREQUENCIES[band] ?? 1000,
      gain: 0,
      q: 1.4,
      enabled: true,
      type: "peaking",
    };
    bands.set(band, b);
    if (kind === KIND.FREQ) b.freq = Math.round(value);
    if (kind === KIND.GAIN) b.gain = value;
    if (kind === KIND.Q) b.q = value;
    // A kind the owner can't change says 0 for every band, which would be a low shelf.
    if (kind === KIND.FILTER_TYPE && !fixedType) b.type = decodeHuilianFilterType(Math.round(value));
    if (kind === KIND.ENABLE) b.enabled = value !== 0;
  }
  return { preGain, bands: [...bands].sort(([a], [b]) => a - b).map(([, b]) => b) };
}

function layoutOf(values: Value[], { freqCount }: HuilianCustomEqCapabilities): HuilianBands | null {
  // A damaged file can hold anything, so only values a band can have count.
  const find = (kind: number, band: number, low: number, high: number) =>
    values.find((v) => v.kind === kind && v.band === band && v.value >= low && v.value <= high)?.value;
  const spare = freqCount === FOURTEEN.length ? FOURTEEN : [];
  const bands = Array.from({ length: freqCount }, (_, i) => ({
    freq: find(KIND.FREQ, i, 10, 24000) ?? spare[i],
    q: find(KIND.Q, i, 0.05, 50) ?? WIDE_Q,
    type: find(KIND.FILTER_TYPE, i, 0, 5) ?? 0,
  }));
  if (!bands.every(({ freq }) => freq)) return null;
  const known = [...ORDER, KIND.INPUT_VOLUME] as number[];
  return { bands, kinds: known.filter((kind) => values.some((v) => v.kind === kind)) };
}

/** Reads what `C0 94` returned. */
export function parseHuilianEq(bytes: Uint8Array, caps: HuilianCustomEqCapabilities): HuilianEqFile {
  const nothing = { config: null, layout: null };
  if (bytes.length < 16 || !MAGICS.includes(String.fromCharCode(...bytes.subarray(0, 4)))) return nothing;
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  const lists = bytes[5];
  const sumsAt = 10 + 2 * lists;
  const start = view.getUint16(8, true);
  if (lists < 1 || start < sumsAt + 4 || start > bytes.length) return nothing;

  let count = 0;
  for (let i = 0; i < lists; i++) count += view.getUint16(10 + 2 * i, true);
  const end = start + count * 8;
  const holds = (at: number, from: number, to: number) => {
    const sum = view.getUint16(at, true);
    // The file the earbuds come with has no checksums.
    return sum === 0 || sum === crc16Ccitt(0xffff, bytes.subarray(from, to));
  };
  const whole = end <= bytes.length && holds(sumsAt, 0, sumsAt) && holds(sumsAt + 2, start, end);
  const fixedType = !caps.paramTypes.includes(KIND.FILTER_TYPE);
  return {
    config: whole ? configOf(valuesIn(bytes.subarray(start, end)), fixedType) : null,
    // The bands never move, so what is left of a damaged file still tells where they are.
    layout: layoutOf(valuesIn(bytes.subarray(start)), caps),
  };
}

/** The whole file, the way StarFun writes it. `bands` are the ones `bandsFor` returned. */
export function buildHuilianEq(
  { preGain, bands }: HuilianCustomEqConfig,
  caps: HuilianCustomEqCapabilities,
  layout: HuilianBands | null,
): Uint8Array {
  const kinds = layout?.kinds.length ? layout.kinds : caps.paramTypes;
  // The level counts for the whole curve, so it is stored wherever it can be set.
  const has = (kind: number) => kinds.includes(kind) || (kind === KIND.INPUT_VOLUME && caps.supportsPreGain);
  const values: Value[] = has(KIND.INPUT_VOLUME) ? [{ kind: KIND.INPUT_VOLUME, band: 0, value: preGain }] : [];
  bands.forEach((b, band) => {
    const type = caps.paramTypes.includes(KIND.FILTER_TYPE) ? encodeHuilianFilterType(b.type) : layout?.bands[band]?.type;
    const each: Record<number, number> = {
      [KIND.FREQ]: b.freq,
      // Without an "on" value a band that is off can only be stored as flat.
      [KIND.GAIN]: b.enabled || has(KIND.ENABLE) ? Math.max(-12, Math.min(12, b.gain)) : 0,
      [KIND.Q]: b.q,
      [KIND.FILTER_TYPE]: type ?? 1,
      [KIND.ENABLE]: b.enabled ? 1 : 0,
    };
    for (const kind of ORDER) if (has(kind)) values.push({ kind, band, value: each[kind] });
  });

  const file = new Uint8Array(16 + values.length * 8);
  const view = new DataView(file.buffer);
  file.set([...OWN].map((c) => c.charCodeAt(0)));
  file.set([2, 1], 4);
  view.setUint16(8, 16, true);
  view.setUint16(10, values.length, true);
  values.forEach(({ kind, band, value }, i) => {
    file.set([MUSIC, kind, band], 16 + i * 8);
    view.setFloat32(20 + i * 8, value, true);
  });
  view.setUint16(12, crc16Ccitt(0xffff, file.subarray(0, 12)), true);
  view.setUint16(14, crc16Ccitt(0xffff, file.subarray(16)), true);
  return file;
}

/** Whether the earbuds keep their own frequencies or widths, whatever the curve says. */
export const hasFixedBands = ({ paramTypes }: HuilianCustomEqCapabilities) =>
  ![KIND.FREQ, KIND.Q].every((kind) => paramTypes.includes(kind));

export interface PlacedBands {
  bands: EqBand[];
  /** Overall level the bands leave out: curve = bands + offset. Only where they can move. */
  offsetDb: number;
  errorDb: number;
}

const exactly = (bands: EqBand[]): PlacedBands => ({ bands, offsetDb: 0, errorDb: 0 });
const rounded = (v: number, digits: number) => Number(v.toFixed(digits));

/**
 * A curve for the bands these earbuds have. Where their frequencies are fixed, the gains that
 * come closest to the curve; before that was known, ten gains went to ten wrong frequencies.
 */
export function bandsFor(curve: EqBand[], caps: HuilianCustomEqCapabilities, layout: HuilianBands | null): PlacedBands {
  const free = !hasFixedBands(caps);
  const shapes = caps.supportsFilterType || curve.every((b) => b.type === "peaking");
  if (!layout || (free && shapes && curve.length === caps.freqCount)) return exactly(curve);
  const own = layout.bands.map(({ freq, q }): EqBand => ({ ...createDefaultBands()[0], freq, q, gain: 0, type: "peaking" }));
  // More bands than the curve needs: the rest stays flat instead of keeping an old gain.
  const filled = (bands: EqBand[]) => [...bands, ...own.slice(bands.length)];
  if (free && shapes && curve.length < own.length) return exactly(filled(curve));
  if (!curve.some((b) => b.enabled && b.gain)) return exactly(own);
  const response = (freqs: readonly number[]) => computeFrequencyResponse(curve, freqs);
  if (free) {
    const { bands, offsetDb, errorDb } = fitBands(response, curve, { maxBands: own.length });
    const drawn = bands.map((b) => ({ ...b, freq: Math.round(b.freq), gain: rounded(b.gain, 1), q: rounded(b.q, 2) }));
    return { bands: filled(drawn), offsetDb, errorDb };
  }
  const { bands, errorDb } = fitBands(response, own, { onlyGains: true });
  return { bands: bands.map((b, i) => ({ ...own[i], gain: rounded(b.gain, 1) })), offsetDb: 0, errorDb };
}
