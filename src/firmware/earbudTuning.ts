/**
 * The sound tuning of a Huilian earbud (EQ2P) was measured for that earbud at the factory, and
 * nothing brings it back once it is overwritten. An update carries it over. When that update is
 * cut off, the earbud no longer gives it away: the copy kept here is the only one left, and it is
 * what the next try has to write.
 */
import { fromBase64, toBase64 } from "../sound/pairMemory";
import { readStore, writeStore } from "../util";
import type { WhichEarbud } from "./run";
import { matchOf, type PairId } from "./secondEarbud";

const KEY = "airreps.huilianTuning";
/**
 * Two earbuds of twenty pairs, at most 2 kB each. A copy also stays after an update whose restart
 * was not confirmed, and those must not push out the only copy of an earbud that was cut off.
 */
const MAX_COPIES = 40;

interface Copy {
  pair: PairId;
  side: WhichEarbud;
  eq2p: string;
  at: number;
}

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

/** Whether a copy is of the same earbud. Without an address or a side, only the tuning itself tells. */
const isOf = (c: Copy, { pair, side, eq2p }: Omit<Copy, "at">): boolean =>
  c.side === side &&
  c.pair.key === pair.key &&
  c.pair.product === pair.product &&
  (c.eq2p === eq2p || (pair.key !== null && side !== "one"));

/** Keep what was read from an earbud, right before it is erased there. */
export function keepTuning(pair: PairId, side: WhichEarbud, bytes: Uint8Array): void {
  const copy = { pair, side, eq2p: toBase64(bytes), at: Date.now() };
  save([copy, ...copies().filter((c) => !isOf(c, copy))]);
}

/** `unsure`: there is a copy, and nothing tells whether it is from this earbud. */
export type KeptTuning = Uint8Array | "unsure" | null;

/**
 * Looks for what was read from one earbud of this pair before. The tuning of another earbud never
 * takes its place, so it has to be the same side and the same address. One that waits for the rest
 * of an update (`waits`) may report no address, and is recognized by what happened just now.
 */
export function keptTuning(pair: PairId, now = Date.now()): (which: WhichEarbud, waits: boolean) => KeptTuning {
  const all = copies().flatMap((c) => {
    const match = matchOf(c, pair, now);
    return match ? [{ ...c, match }] : [];
  });
  return (which, waits) => {
    const its = all.filter((c) => c.side === which);
    const same = its.filter((c) => c.match === "same");
    const fitting = same.length > 0 || !waits ? same : its.filter((c) => c.match === "likely");
    if (new Set(fitting.map((c) => c.eq2p)).size === 1) return fromBase64(fitting[0].eq2p);
    const mayBeIts = (c: Copy) => c.side === which || [c.side, which].some((s) => s === "one" || s === "both");
    return all.some(mayBeIts) ? "unsure" : null;
  };
}

/** The earbud holds this tuning now, so the copy has done its work. Null: the one in the file. */
export function forgetTuning(pair: PairId, side: WhichEarbud, bytes: Uint8Array | null): void {
  const copy = { pair, side, eq2p: bytes ? toBase64(bytes) : "" };
  save(copies().filter((c) => !isOf(c, copy)));
}
