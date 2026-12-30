/**
 * Every pair comes with the maker's own tuning, and a curve from Studio takes its place. So a
 * curve that starts from zero can sound worse than doing nothing: one maker's first preset has
 * 11 dB more bass than Studio's flat curve. Here the owner's change is added to that tuning.
 */
import { loudnessGrid, loudnessOffsetDb } from "../lib/findMySound";
import { EQ_RATES, buildSavePeqCoefPayload, computeFrequencyResponse, peakDb, sectionResponseDb, type EqBand } from "../lib/peq";
import { storedPeakDb, type StoredCurve } from "../lib/peqDecode";
import { MAX_FIT_BANDS, fitBands } from "../lib/peqFit";
import { bandsFor, type HuilianBands } from "../lib/huilianEq";
import type { HuilianCustomEqCapabilities } from "../lib/huilian";

/** Below this a band changes nothing anyone can hear or see. */
const SILENT_DB = 0.05;
/** Makers use deeper cuts than the ±12 dB an owner can set. */
const MAX_SUM_GAIN_DB = 24;

export const activeBands = (bands: readonly EqBand[]) =>
  bands.filter((b) => b.enabled && Math.abs(b.gain) >= SILENT_DB);

export const isFlat = (bands: readonly EqBand[]) => activeBands(bands).length === 0;

/** How far these bands and the maker's fixed filters would go over the maker's own peak, or over 0 dB. */
function overshootDb(own: StoredCurve, bands: readonly EqBand[]): number {
  const peaks = EQ_RATES.map(({ hz }) =>
    peakDb((freqs) => {
      const fixed = sectionResponseDb(own.other[hz], freqs, hz);
      return computeFrequencyResponse(bands, freqs, hz).map((v, i) => v + fixed[i]);
    }, bands.map((b) => b.freq)),
  );
  return own.gainDb + Math.max(...peaks) - Math.max(0, storedPeakDb(own));
}

/** How much quieter the maker's sound has to play with `change` on top, in dB (0 or less). */
export const onTopLevelDb = (own: StoredCurve, change: readonly EqBand[]) =>
  isFlat(change) ? 0 : Math.min(0, -overshootDb(own, [...own.bands, ...activeBands(change)]));

export interface Combined {
  coefs: Uint8Array;
  /** How much quieter it plays than the maker's sound, in dB (0 or less). */
  levelDb: number;
  /** Furthest the result is from the exact sum; 0 when every filter fits as it is. */
  errorDb: number;
}

/** Drawing the sum again takes a moment, and the page asks for the same one several times. */
const last = new WeakMap<StoredCurve, { key: string; combined: Combined }>();
const lastBands = new WeakMap<StoredCurve, { key: string; combined: CombinedBands }>();

/**
 * The record for the maker's own sound with `change` on top. The level stays the maker's as
 * long as there is room; a boost lowers it so the result never peaks higher than the maker
 * lets it, or than 0 dB.
 */
export function combineOnTop(own: StoredCurve, change: readonly EqBand[]): Combined {
  const added = activeBands(change);
  if (added.length === 0) return { coefs: own.coefs, levelDb: 0, errorDb: 0 };
  const key = JSON.stringify(added);
  const known = last.get(own);
  if (known?.key === key) return known.combined;

  const all = [...own.bands, ...added];
  const maxBands = MAX_FIT_BANDS - own.other[48000].length;
  const { bands, offsetDb, errorDb } =
    all.length <= maxBands
      ? { bands: all, offsetDb: 0, errorDb: 0 }
      : fitBands((freqs) => computeFrequencyResponse(all, freqs), all, { maxGainDb: MAX_SUM_GAIN_DB, maxBands });
  const levelDb = Math.min(0, -overshootDb(own, bands) - offsetDb);
  const coefs = buildSavePeqCoefPayload(bands, own.gainDb + offsetDb + levelDb, own.other);
  const combined = { coefs, levelDb, errorDb };
  last.set(own, { key, combined });
  return combined;
}

export interface CombinedBands extends Omit<Combined, "coefs"> {
  bands: EqBand[];
  /** The level these bands belong to, in dB; the maker's own when nothing was changed. */
  gainDb: number;
}

/** The same for Huilian earbuds, which take bands and a level: the sum in the bands they have. */
export function bandsOnTop(
  own: StoredCurve,
  change: readonly EqBand[],
  caps: HuilianCustomEqCapabilities,
  layout: HuilianBands | null,
): CombinedBands {
  const added = activeBands(change);
  const key = JSON.stringify([added, caps, layout]);
  const known = lastBands.get(own);
  if (known?.key === key) return known.combined;

  const { bands, offsetDb, errorDb } = bandsFor([...own.bands, ...added], caps, layout);
  const levelDb = added.length === 0 ? 0 : Math.min(0, -overshootDb(own, bands) - offsetDb);
  const combined = { bands, gainDb: own.gainDb + offsetDb + levelDb, levelDb, errorDb };
  lastBands.set(own, { key, combined });
  return combined;
}

const GRID = loudnessGrid();
type Heard = Pick<StoredCurve, "responseDb" | "gainDb">;
const loudnessDb = (c: Heard) => loudnessOffsetDb(c.responseDb(GRID), GRID) + c.gainDb;

/** The level at which the maker's own sound is as loud as `curve`, as far as there is room. */
export function originalLevelDb(own: StoredCurve, curve: Heard): number {
  const ownPeak = storedPeakDb(own);
  const room = Math.max(0, ownPeak) - ownPeak;
  return own.gainDb + Math.min(room, loudnessDb(curve) - loudnessDb(own));
}

/**
 * What "Hold for original" plays: the maker's own sound, or no equalizer at all, as loud as the
 * curve it is compared with. Otherwise the louder one simply wins.
 */
export function originalAsLoudAs(own: StoredCurve | null, curve: StoredCurve): Uint8Array {
  if (!own) return buildSavePeqCoefPayload([], Math.min(0, loudnessDb(curve)));
  return buildSavePeqCoefPayload(own.bands, originalLevelDb(own, curve), own.other);
}
