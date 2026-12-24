import type { EqBand } from "../lib/peq";
import { applyTuningLayer } from "../lib/personalTuning";

/** The three sliders of Simple, in dB. */
export type ToneKey = "bass" | "voices" | "treble";
export type ToneMix = Record<ToneKey, number>;

export const TONE_KEYS: readonly ToneKey[] = ["bass", "voices", "treble"];
export const TONE_LIMIT_DB = 6;
export const NO_TONE: ToneMix = { bass: 0, voices: 0, treble: 0 };

/** How much of each slider reaches the usual ten bands, 32 Hz to 16 kHz. */
const WEIGHTS: Record<ToneKey, readonly number[]> = {
  bass: [1, 1, 0.7, 0.3, 0, 0, 0, 0, 0, 0],
  voices: [0, 0, 0, 0.3, 0.7, 1, 1, 0.5, 0, 0],
  treble: [0, 0, 0, 0, 0, 0, 0.1, 0.5, 1, 1],
};

export const hasTone = (mix: ToneMix) => TONE_KEYS.some((k) => mix[k] !== 0);

/** The sliders added to a curve, within the ±12 dB of the editor. */
export function applyTone(bands: EqBand[], mix: ToneMix): EqBand[] {
  if (!hasTone(mix)) return bands;
  const layer = WEIGHTS.bass.map((_, i) => TONE_KEYS.reduce((sum, k) => sum + mix[k] * WEIGHTS[k][i], 0));
  return applyTuningLayer(bands, layer, 1);
}
