/**
 * The sound tuning of a Huilian earbud (EQ2P) was measured for that earbud at the factory, and
 * nothing brings it back once it is overwritten. An update carries it over. When that update is
 * cut off, the earbud no longer gives it away: the copy kept here is the only one left, and it is
 * what the next try has to write.
 */
import { fromBase64, toBase64 } from "../sound/pairMemory";
import { readStore, writeStore } from "../util";
import type { EarbudSide, WhichEarbud } from "./run";
import { isSamePair, type PairId } from "./secondEarbud";

const KEY = "airreps.huilianTuning";
/** Two earbuds of a few pairs. */
const MAX_COPIES = 6;

interface Copy {
  pair: PairId;
  /** Null when the earbud did not say which one it is, or had not yet. */
  side: EarbudSide | null;
  eq2p: string;
  at: number;
}

const sideOf = (which: WhichEarbud | null) => (which === "one" ? null : which);

/** Newest first. */
function copies(): Copy[] {
  try {
    const all: unknown = JSON.parse(readStore(KEY) || "[]");
    return Array.isArray(all) ? all.filter((c) => typeof c?.eq2p === "string" && typeof c.pair?.product === "string") : [];
  } catch {
    return [];
  }
}

const save = (all: Copy[]) => writeStore(KEY, JSON.stringify(all.slice(0, MAX_COPIES)));

/** Keep what was read from an earbud. Call it again once the earbud has said which one it is. */
export function keepTuning(pair: PairId, which: WhichEarbud | null, bytes: Uint8Array): void {
  const side = sideOf(which);
  const eq2p = toBase64(bytes);
  const here = (c: Copy) => c.pair.key === pair.key && c.pair.product === pair.product;
  const all = copies();
  if (!side && all.some((c) => here(c) && c.eq2p === eq2p)) return;
  const others = all.filter((c) => !here(c) || (c.side ? c.side !== side : c.eq2p !== eq2p));
  save([{ pair, side, eq2p, at: Date.now() }, ...others]);
}

/**
 * What was read from the earbuds of this pair before. Asked for one of them, it only gives what
 * is certain to be from that one. Null when nothing was kept.
 */
export function keptTuning(pair: PairId, now = Date.now()): ((which: WhichEarbud) => Uint8Array | null) | null {
  const all = copies().filter((c) => isSamePair(c, pair, now));
  // Earbuds that report another key than before are only recognized right afterwards.
  const exact = all.filter((c) => pair.key !== null && c.pair.key === pair.key);
  const own = exact.length > 0 ? exact : all;
  if (own.length === 0) return null;
  const unnamed = own.filter((c) => c.side === null);
  return (which) => {
    const side = sideOf(which);
    const copy = own.find((c) => side && c.side === side) ?? (unnamed.length === 1 ? unnamed[0] : null);
    return copy && fromBase64(copy.eq2p);
  };
}

/** The earbud holds its tuning again, so the copy has done its work. */
export function forgetTuning(pair: PairId, which: WhichEarbud, bytes: Uint8Array | null): void {
  const side = sideOf(which);
  const eq2p = bytes && toBase64(bytes);
  save(copies().filter((c) => !isSamePair(c, pair) || (side ? c.side !== side : c.side || c.eq2p !== eq2p)));
}
