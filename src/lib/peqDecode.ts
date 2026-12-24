/**
 * Reads the coefficient records the earbuds keep (the maker's own sounds and the four custom
 * slots) back into curves. The layout is the one `buildSavePeqCoefPayload` writes; it was
 * checked on all 30 presets inside the bundled AB156x firmware packages.
 */
import { EQ_RATES, peakDb, sectionResponseDb, type Biquad, type EqBand, type SectionsByRate } from "./peq";

export interface StoredCurve {
  /** The record itself, to send or store again bit by bit. */
  coefs: Uint8Array;
  /** Every plain peak in it, as ordinary bands. */
  bands: EqBand[];
  /** The rest exactly as stored: makers also use shelves and a high-pass below 40 Hz. */
  other: SectionsByRate;
  /** Overall level stored with the curve, in dB. */
  gainDb: number;
  /** Shape of the curve in dB at each frequency, without `gainDb`. */
  responseDb(freqs: readonly number[]): number[];
}

const MAX_RECORD_BYTES = 1024;
const MAX_BANDS = 12;
/** A peak leaves the lowest and highest tones alone. Makers round their numbers to about 1 %. */
const PEAK_TOLERANCE = 0.03;

interface RateBlock {
  rateId: number;
  /** The block's bytes including its 4-byte header. */
  bytes: Uint8Array;
  sections: Biquad[];
  gain: number;
}

function parseBlocks(raw: Uint8Array): RateBlock[] | null {
  if (raw.length < 14 || raw.length > MAX_RECORD_BYTES) return null;
  const dv = new DataView(raw.buffer, raw.byteOffset, raw.byteLength);
  if (dv.getUint16(2, true) !== 0) return null;
  const blocks: RateBlock[] = [];
  let pos = 4;
  for (let r = 0; r < dv.getUint16(0, true); r++) {
    if (pos + 6 > raw.length) return null;
    const rateId = dv.getUint16(pos, true);
    const shorts = dv.getUint16(pos + 2, true);
    const count = dv.getInt16(pos + 4, true);
    const end = pos + 4 + shorts * 2;
    if (count < 0 || count > MAX_BANDS || shorts !== count * 10 + 3 || end > raw.length) return null;
    /** Two int16, high half first. */
    const fixed = (short: number, fracBits: number) => {
      const at = pos + 4 + short * 2;
      return ((dv.getInt16(at, true) << 16) | dv.getUint16(at + 2, true)) / 2 ** fracBits;
    };
    const sections = Array.from({ length: count }, (_, i) => ({
      b0: fixed(1 + i * 10, 31),
      b1: fixed(3 + i * 10, 30),
      b2: fixed(5 + i * 10, 31),
      a1: fixed(7 + i * 10, 30),
      a2: fixed(9 + i * 10, 31),
    }));
    blocks.push({ rateId, bytes: raw.slice(pos, end), sections, gain: fixed(1 + count * 10, 26) });
    pos = end;
  }
  return pos === raw.length && blocks.length > 0 ? blocks : null;
}

/**
 * The packer divides a filter's numerator to fit the number format and makes up for it in the
 * overall gain. For a peaking filter b0 + b2 equals 1 + a2, so the divisor can be recovered.
 */
const numeratorScale = (s: Biquad) => (s.b0 + s.b2 === 0 ? NaN : (1 + s.a2) / (s.b0 + s.b2));

/** Undoes `designBiquad`. Null for anything but a peaking filter; undefined for "does nothing". */
function peakingBand(s: Biquad, hz: number): EqBand | null | undefined {
  const k = numeratorScale(s);
  const [b0, b1, b2] = [s.b0 * k, s.b1 * k, s.b2 * k];
  const atZero = (b0 + b1 + b2) / (1 + s.a1 + s.a2);
  const atTop = (b0 - b1 + b2) / (1 - s.a1 + s.a2);
  if (!(Math.abs(atZero - 1) < PEAK_TOLERANCE && Math.abs(atTop - 1) < PEAK_TOLERANCE)) return null;
  if (Math.abs(b0 - 1) < 1e-5 && Math.abs(b2 - s.a2) < 1e-5) return undefined;
  const a0 = 2 / (1 + s.a2);
  const x = a0 - 1; // alpha / A
  const y = b0 * a0 - 1; // alpha * A
  const cos = (-s.a1 * a0) / 2;
  if (!(x > 0) || !(y > 0) || Math.abs(cos) >= 1) return null;
  const w = Math.acos(cos);
  const round = (v: number, digits: number) => Number(v.toFixed(digits));
  return {
    freq: Math.round((w * hz) / (2 * Math.PI)),
    gain: round(20 * Math.log10(y / x), 2),
    q: round(Math.sin(w) / (2 * Math.sqrt(x * y)), 3),
    type: "peaking",
    enabled: true,
  };
}

/** A record as a curve, or null when it isn't complete or lacks one of the two usual rates. */
export function decodePeqCoefs(raw: Uint8Array | null): StoredCurve | null {
  const blocks = raw && parseBlocks(raw);
  const at44 = blocks?.find((b) => b.rateId === 1);
  const at48 = blocks?.find((b) => b.rateId === 2);
  if (!raw || !at44 || !at48 || at44.sections.length !== at48.sections.length) return null;

  const bands: EqBand[] = [];
  const other: SectionsByRate = { 44100: [], 48000: [] };
  let scale = 1;
  at48.sections.forEach((s, i) => {
    const band = peakingBand(s, 48000);
    if (band === null) {
      // Its divisor can't be told from its shape, so that share stays in `gainDb`.
      other[44100].push(at44.sections[i]);
      other[48000].push(s);
      return;
    }
    scale *= numeratorScale(s);
    if (band) bands.push(band);
  });
  const scaleDb = 20 * Math.log10(scale);
  return {
    coefs: raw.slice(),
    bands,
    other,
    gainDb: 20 * Math.log10(Math.max(1e-6, at48.gain)) - scaleDb,
    responseDb: (freqs) => sectionResponseDb(at48.sections, freqs, 48000).map((db) => db + scaleDb),
  };
}

/** The curve's highest point including its own level: how loud the maker lets it get. */
export function storedPeakDb(curve: StoredCurve): number {
  return peakDb((freqs) => curve.responseDb(freqs)) + curve.gainDb;
}

/** The record with only the two rates a live preview carries. */
export function liveCoefs(coefs: Uint8Array): Uint8Array {
  const blocks = parseBlocks(coefs) ?? [];
  const usual = EQ_RATES.flatMap(({ id }) => blocks.filter((b) => b.rateId === id));
  return new Uint8Array([usual.length, 0, 0, 0, ...usual.flatMap((b) => [...b.bytes])]);
}
