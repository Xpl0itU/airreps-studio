import { padBandsToTen, type BandFilterType, type EqBand } from "../lib/peq";
import { TONE_KEYS, TONE_LIMIT_DB, type ToneMix } from "./tone";

/**
 * Reading curves back from the browser's storage. An old version, another tab or a curious
 * owner may have written anything there, and one bad number would break the graph and the
 * bytes sent to the earbuds.
 */
const TYPES: readonly BandFilterType[] = ["peaking", "lowshelf", "highshelf"];

export const asRecord = (v: unknown): Record<string, unknown> =>
  typeof v === "object" && v !== null && !Array.isArray(v) ? (v as Record<string, unknown>) : {};

const within = (v: unknown, lo: number, hi: number): number | null =>
  typeof v === "number" && Number.isFinite(v) && v >= lo && v <= hi ? v : null;

function readBand(raw: unknown): EqBand | null {
  const b = asRecord(raw);
  const freq = within(b.freq, 20, 20000);
  const gain = within(b.gain, -12, 12);
  const q = within(b.q, 0.3, 10);
  const type = TYPES.find((t) => t === b.type);
  if (freq === null || gain === null || q === null || !type || typeof b.enabled !== "boolean") return null;
  return { freq, gain, q, type, enabled: b.enabled };
}

/** Ten bands, or null when the stored list is damaged. */
export function readBands(raw: unknown): EqBand[] | null {
  if (!Array.isArray(raw) || raw.length === 0 || raw.length > 10) return null;
  const bands = raw.map(readBand);
  return bands.includes(null) ? null : padBandsToTen(bands as EqBand[]);
}

export function readTone(raw: unknown): ToneMix {
  const stored = asRecord(raw);
  return Object.fromEntries(
    TONE_KEYS.map((k) => [k, within(stored[k], -TONE_LIMIT_DB, TONE_LIMIT_DB) ?? 0]),
  ) as ToneMix;
}

export function parseJson(text: string | null): unknown {
  try {
    return text === null ? null : JSON.parse(text);
  } catch {
    return null;
  }
}

