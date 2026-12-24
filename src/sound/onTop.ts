/**
 * Every pair comes with the maker's own tuning, and a curve from Studio takes its place. So a
 * curve that starts from zero can sound worse than doing nothing: one maker's first preset has
 * 11 dB more bass than Studio's flat curve. Here the owner's change is added to that tuning.
 */
import { loudnessGrid, loudnessOffsetDb } from "../lib/findMySound";
import { EQ_RATES, buildSavePeqCoefPayload, computeFrequencyResponse, peakDb, sectionResponseDb, type EqBand } from "../lib/peq";
import { storedPeakDb, type StoredCurve } from "../lib/peqDecode";
import { FIT_FREQS, MAX_FIT_BANDS, fitBands } from "../lib/peqFit";

/** Below this a band changes nothing anyone can hear or see. */
const SILENT_DB = 0.05;
/** Makers use deeper cuts than the ±12 dB an owner can set. */
const MAX_SUM_GAIN_DB = 24;

export const activeBands = (bands: readonly EqBand[]) =>
  bands.filter((b) => b.enabled && Math.abs(b.gain) >= SILENT_DB);

export const isFlat = (bands: readonly EqBand[]) => activeBands(bands).length === 0;

export interface Combined {
  coefs: Uint8Array;
  /** Furthest the result is from the exact sum; 0 when every filter fits as it is. */
  maxErrorDb: number;
}

/**
 * The record for the maker's own sound with `change` on top. The level stays the maker's as
 * long as there is room; a boost lowers it so the result never peaks higher than the maker
 * lets it, or than 0 dB.
 */
export function combineOnTop(own: StoredCurve, change: readonly EqBand[]): Combined {
  const added = activeBands(change);
  if (added.length === 0) return { coefs: own.coefs, maxErrorDb: 0 };

  const all = [...own.bands, ...added];
  const room = MAX_FIT_BANDS - own.other[48000].length;
  const { bands, offsetDb, maxErrorDb } =
    all.length <= room
      ? { bands: all, offsetDb: 0, maxErrorDb: 0 }
      : fitBands(computeFrequencyResponse(all, FIT_FREQS), all, { maxGainDb: MAX_SUM_GAIN_DB, maxBands: room });

  const peak = Math.max(
    ...EQ_RATES.map(({ hz }) =>
      peakDb((freqs) => {
        const fixed = sectionResponseDb(own.other[hz], freqs, hz);
        return computeFrequencyResponse(bands, freqs, hz).map((v, i) => v + fixed[i]);
      }, bands.map((b) => b.freq)),
    ),
  );
  const ceiling = Math.max(0, storedPeakDb(own));
  const level = Math.min(own.gainDb + offsetDb, ceiling - peak);
  return { coefs: buildSavePeqCoefPayload(bands, level, own.other), maxErrorDb };
}

const GRID = loudnessGrid();
const loudnessDb = (c: StoredCurve) => loudnessOffsetDb(c.responseDb(GRID), GRID) + c.gainDb;

/**
 * What "Hold for original" plays: the maker's own sound, or no equalizer at all, as loud as the
 * curve it is compared with. Otherwise the louder one simply wins.
 */
export function originalAsLoudAs(own: StoredCurve | null, curve: StoredCurve): Uint8Array {
  if (!own) return buildSavePeqCoefPayload([], Math.min(0, loudnessDb(curve)));
  const ownPeak = storedPeakDb(own);
  const room = Math.max(0, ownPeak) - ownPeak;
  const change = Math.min(room, loudnessDb(curve) - loudnessDb(own));
  return buildSavePeqCoefPayload(own.bands, own.gainDb + change, own.other);
}
