/**
 * Which ready-made sound comes closest to a curve. Both are sampled as responses on the same
 * points, so custom frequencies, Q and shelves are compared fairly. The mean difference is
 * removed first: the same shape 2 dB louder overall is still a match, because overall level
 * is just volume.
 */
import { DEFAULT_FREQUENCIES, computeFrequencyResponse, createDefaultBands, type EqBand } from "./peq";

/** Log-spaced sample points, 32 Hz to 16 kHz (the span of the usual bands). */
const FREQS = Array.from({ length: 31 }, (_, i) => {
  const [lo, hi] = [DEFAULT_FREQUENCIES[0], DEFAULT_FREQUENCIES[DEFAULT_FREQUENCIES.length - 1]];
  return lo * (hi / lo) ** (i / 30);
});

/** RMS of (a − b) after removing the mean offset. */
export function offsetFreeRmsDb(a: readonly number[], b: readonly number[]): number {
  const diff = a.map((v, i) => v - b[i]);
  const mean = diff.reduce((s, d) => s + d, 0) / diff.length;
  return Math.sqrt(diff.reduce((s, d) => s + (d - mean) ** 2, 0) / diff.length);
}

/** The closest entry and how far off it is; null for an empty list. */
export function closestPreset<P extends { gains: readonly number[] }>(
  target: readonly EqBand[],
  presets: readonly P[],
): { preset: P; rmsDb: number } | null {
  const curve = computeFrequencyResponse(target, FREQS);
  return presets
    .map((preset) => ({
      preset,
      rmsDb: offsetFreeRmsDb(curve, computeFrequencyResponse(createDefaultBands(preset.gains), FREQS)),
    }))
    .reduce<{ preset: P; rmsDb: number } | null>((best, m) => (best && best.rmsDb <= m.rmsDb ? best : m), null);
}
