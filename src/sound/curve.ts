/** The editor's curve in the form the connected earbuds take. */
import { bandsFor } from "../lib/huilianEq";
import { buildSavePeqCoefPayload, headroomDb, type EqBand } from "../lib/peq";
import { applyTuningLayer, type StoredTuning } from "../lib/personalTuning";
import type { Session } from "../session";
import { bandsSig, curveSig, type EarbudSound, type EarbudState } from "./earbudSounds";
import { bandsOnTop, combineOnTop, onTopLevelDb } from "./onTop";
import type { PairMemory, SoundName } from "./pairMemory";

export interface SendableCurve {
  bands: EqBand[];
  /** Coefficient record, for TigerBuilder earbuds. */
  coefs: Uint8Array | null;
  /** The level it is made for, on Huilian earbuds; without one it plays at the level the owner set. */
  preGainDb?: number;
  /** The same curve has the same one, wherever it was read from or sent to. */
  sig: string;
}

/** A curve with its name and what a slot remembers about it. */
export interface NamedCurve extends SoundName {
  curve: SendableCurve;
  /** What the owner drew, without Tune to my hearing. */
  bands: EqBand[];
  /** Coefficient key of the maker's sound underneath; null for a curve from zero. */
  base: number | null;
}

/** The editor's curve with what the page has to say about it. */
export interface DrawnCurve extends SendableCurve {
  /** How much quieter it has to play to stay clean, in dB (0 or less). */
  levelDb: number;
  /** How far it is from the exact curve at most, in dB: the earbuds take ten filters, or have fixed bands. */
  errorDb: number;
  /** These earbuds can't play it that much quieter, so loud music can distort. */
  mayDistort: boolean;
}

/** The lowest level Huilian earbuds take for a curve. */
export const LOWEST_LEVEL_DB = -12;

/**
 * The maker's sound that changes are added to: the one used last on this pair, else the first.
 * Null while it isn't read, and for earbuds that don't let Studio read it.
 */
export function ownSound({ sounds, huilian }: EarbudState, memory: PairMemory): EarbudSound | null {
  // Without a place for the bands nothing can be added to anything.
  if (huilian && huilian !== "reading") return (huilian.layout && huilian.maker) || null;
  const makers = Array.isArray(sounds) ? sounds.filter((x) => x.builtIn && x.curve) : [];
  return makers.find((x) => x.key === memory.base) ?? makers[0] ?? null;
}

export function sendable(
  s: Session | null,
  { huilian }: EarbudState,
  bands: EqBand[],
  base: EarbudSound | null,
): DrawnCurve {
  const own = base?.curve;
  if (s?.chipset !== "yfy") {
    const eq = huilian && huilian !== "reading" ? huilian : null;
    const caps = eq?.caps;
    if (caps && own) {
      const { bands: sum, gainDb, levelDb, errorDb } = bandsOnTop(own, bands, caps, eq.layout);
      return {
        bands: sum,
        coefs: null,
        preGainDb: caps.supportsPreGain ? Math.max(LOWEST_LEVEL_DB, gainDb) : undefined,
        sig: bandsSig(sum, caps.paramTypes),
        levelDb,
        errorDb,
        mayDistort: !caps.supportsPreGain || gainDb < LOWEST_LEVEL_DB,
      };
    }
    const { bands: placed, errorDb } = caps ? bandsFor(bands, caps, eq.layout) : { bands, errorDb: 0 };
    const mayDistort = s?.chipset === "huilian";
    return { bands: placed, coefs: null, sig: bandsSig(placed, caps?.paramTypes), levelDb: headroomDb(placed), errorDb, mayDistort };
  }
  if (!own) {
    const coefs = buildSavePeqCoefPayload(bands);
    return { bands, coefs, sig: curveSig(coefs), levelDb: headroomDb(bands), errorDb: 0, mayDistort: false };
  }
  const { coefs, levelDb, errorDb } = combineOnTop(own, bands);
  return { bands, coefs, sig: curveSig(coefs), levelDb, errorDb, mayDistort: false };
}

/** Further from the exact curve than this and it can be heard. */
export const INEXACT_DB = 1;
/** Quieter than this and the owner notices that everything got quieter. */
export const QUIET_DB = -9;
const REDUCED_DB = -7;

/**
 * As much of a boost as plays at most 7 dB quieter. The hearing result gives way by the same
 * share as the curve; otherwise a curve could end up flat because of the result alone.
 */
export function reduceBoost(bands: EqBand[], tuned: StoredTuning | null, base: EarbudSound | null) {
  const reduced = (percent: number) => ({
    bands: bands.map((b) => ({ ...b, gain: Math.round((b.gain * percent) / 50) / 2 })),
    amount: Math.round((tuned?.amount ?? 0) * percent) / 100,
  });
  const level = (percent: number) => {
    const less = reduced(percent);
    const sum = tuned ? applyTuningLayer(less.bands, tuned.curve, less.amount) : less.bands;
    return base?.curve ? onTopLevelDb(base.curve, sum) : headroomDb(sum);
  };
  let percent = 95;
  while (percent > 0 && level(percent) < REDUCED_DB) percent -= 5;
  return reduced(percent);
}
