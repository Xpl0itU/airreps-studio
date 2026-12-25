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

/** Whether a copy is of the same earbud. Without an address, only the tuning itself tells. */
function isOf(c: Copy, { pair, side, eq2p }: Omit<Copy, "at">): boolean {
  const here = c.pair.key === pair.key && c.pair.product === pair.product;
  if (c.eq2p === eq2p) return !c.side || (here && c.side === side);
  return here && pair.key !== null && side !== null && c.side === side;
}

/** Keep what was read from an earbud. Call it again once the earbud has said which one it is. */
export function keepTuning(pair: PairId, which: WhichEarbud | null, bytes: Uint8Array): void {
  const copy = { pair, side: sideOf(which), eq2p: toBase64(bytes) };
  const all = copies();
  if (!copy.side && all.some((c) => c.eq2p === copy.eq2p)) return;
  save([{ ...copy, at: Date.now() }, ...all.filter((c) => !isOf(c, copy))]);
}

/**
 * What was read from the earbuds of this pair before. Null when nothing was kept. Asked for one of
 * them, it only gives what is from that one. An earbud that waits for the rest of an update may
 * report another address than before, or none, and is recognized by what happened just now. One
 * that does not wait can be from another pair, and there it takes the same address and side.
 */
export function keptTuning(
  pair: PairId,
  now = Date.now(),
): ((which: WhichEarbud, waits: boolean) => Uint8Array | null) | null {
  const all = copies().filter((c) => isSamePair(c, pair, now));
  if (all.length === 0) return null;
  const exact = all.filter((c) => pair.key !== null && c.pair.key === pair.key);
  return (which, waits) => {
    const side = sideOf(which);
    const own = waits && exact.length === 0 ? all : exact;
    const named = own.filter((c) => side && c.side === side);
    const fitting = waits && named.length === 0 ? own.filter((c) => !c.side) : named;
    return new Set(fitting.map((c) => c.eq2p)).size === 1 ? fromBase64(fitting[0].eq2p) : null;
  };
}

/** The earbud holds this tuning now, so the copy has done its work. Null: the one in the file. */
export function forgetTuning(pair: PairId, which: WhichEarbud, bytes: Uint8Array | null): void {
  const copy = { pair, side: sideOf(which), eq2p: bytes ? toBase64(bytes) : "" };
  save(copies().filter((c) => !isOf(c, copy)));
}
