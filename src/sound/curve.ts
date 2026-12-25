/** The editor's curve in the form the connected earbuds take. */
import { buildSavePeqCoefPayload, headroomDb, type EqBand } from "../lib/peq";
import { decodePeqCoefs } from "../lib/peqDecode";
import type { Session } from "../session";
import { bandsSig, curveSig, type EarbudSound, type EarbudState } from "./earbudSounds";
import { combineOnTop } from "./onTop";
import type { PairMemory } from "./pairMemory";

export interface SendableCurve {
  bands: EqBand[];
  /** Coefficient record, for TigerBuilder earbuds. */
  coefs: Uint8Array | null;
  /** The same curve has the same one, wherever it was read from or sent to. */
  sig: string;
  /** How much quieter it has to play to stay clean, in dB (0 or less). */
  levelDb: number;
}

/**
 * The maker's sound that changes are added to: the one used last on this pair, else the first.
 * Null while it isn't read, and for earbuds that don't let Studio read it.
 */
export function ownSound({ sounds }: EarbudState, memory: PairMemory): EarbudSound | null {
  const makers = Array.isArray(sounds) ? sounds.filter((x) => x.builtIn && x.curve) : [];
  return makers.find((x) => x.key === memory.base) ?? makers[0] ?? null;
}

export function sendable(
  s: Session | null,
  { huilian }: EarbudState,
  bands: EqBand[],
  base: EarbudSound | null,
): SendableCurve {
  if (s?.chipset !== "yfy") {
    const params = huilian && huilian !== "reading" ? huilian.caps?.paramTypes : undefined;
    return { bands, coefs: null, sig: bandsSig(bands, params), levelDb: headroomDb(bands) };
  }
  const own = base?.curve;
  if (!own) {
    const coefs = buildSavePeqCoefPayload(bands);
    return { bands, coefs, sig: curveSig(coefs), levelDb: headroomDb(bands) };
  }
  const { coefs } = combineOnTop(own, bands);
  const levelDb = Math.min(0, (decodePeqCoefs(coefs)?.gainDb ?? own.gainDb) - own.gainDb);
  return { bands, coefs, sig: curveSig(coefs), levelDb };
}
