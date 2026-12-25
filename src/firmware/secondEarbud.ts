/**
 * Huilian earbuds are updated one at a time, with a restart and a new connection in between.
 * This note says which one is done and which one was cut off halfway. It is kept in the browser,
 * so closing the page after the first earbud does not lose the second one.
 */
import { useSyncExternalStore } from "react";
import { stableDeviceKey } from "../lib/deviceKey";
import type { Session } from "../session";
import { readStore, writeStore } from "../util";
import type { EarbudSide, NextEarbud, WhichEarbud } from "./run";

const KEY = "airreps.huilianUpdate";
const MAX_AGE_MS = 14 * 24 * 3600 * 1000;
/** Each earbud can report an address of its own; right after the first one that is fine. */
const SAME_SITTING_MS = 2 * 3600 * 1000;

export type Side = Exclude<EarbudSide, "both">;

const otherSide = (side: Side): Side => (side === "left" ? "right" : "left");

/** How far the two earbuds of a pair are. */
export interface PairState {
  /** Has the file and passed its check. Null when neither has. */
  done: Exclude<WhichEarbud, "both"> | null;
  /** Was being written when an update stopped, with this file or with another one. */
  cutOff: WhichEarbud | null;
}

export interface HalfDone extends PairState {
  sha256: string;
  /** Catalog build, or null for a file of one's own. */
  entryId: string | null;
  /** Short name of the build. */
  name: string;
  fileName: string;
  pair: PairId;
  at: number;
}

/** What tells one pair from another: a key from its address or serial, and its model. */
export interface PairId {
  key: string | null;
  product: string;
}

export const pairId = (session: Extract<Session, { chipset: "huilian" }>): PairId => ({
  key: stableDeviceKey(session),
  product: session.info.productModel ?? "",
});

const listeners = new Set<() => void>();

function save(raw: string) {
  writeStore(KEY, raw);
  listeners.forEach((l) => l());
}

export function rememberHalfDone(note: HalfDone): void {
  save(JSON.stringify(note));
}

export function clearHalfDone(): void {
  save("");
}

const DONE: ReadonlyArray<unknown> = ["left", "right", "one", null] satisfies Array<PairState["done"]>;
const CUT_OFF: ReadonlyArray<unknown> = [...DONE, "both"];

export function parseHalfDone(raw: string | null, now = Date.now()): HalfDone | null {
  try {
    const v = JSON.parse(raw || "null") as Partial<HalfDone> | null;
    const known =
      v !== null &&
      DONE.includes(v.done) &&
      CUT_OFF.includes(v.cutOff) &&
      Boolean(v.done || v.cutOff) &&
      [v.sha256, v.name, v.fileName, v.pair?.product].every((s) => typeof s === "string") &&
      typeof v.at === "number";
    return known && now - v.at! < MAX_AGE_MS ? (v as HalfDone) : null;
  } catch {
    return null;
  }
}

/** What an update with this file starts from. Another file makes both earbuds start over. */
export const stateFor = (note: HalfDone | null, sha256: string | undefined): PairState => ({
  done: note && note.sha256 === sha256 ? note.done : null,
  cutOff: note?.cutOff ?? null,
});

const without = (all: WhichEarbud | null, gone: WhichEarbud): WhichEarbud | null =>
  gone === "both" || all === gone ? null : all === "both" && gone !== "one" ? otherSide(gone) : all;

/** From here on an update that stops leaves this earbud half-written. */
export const whileWriting = ({ done, cutOff }: PairState, which: WhichEarbud): PairState => ({
  // One that does not say which it is can also be the one that is not done.
  done: which === "both" || (which === done && which !== "one") ? null : done,
  cutOff: !cutOff || cutOff === which ? which : "both",
});

/**
 * This earbud has the file now. Null when both have it. `waited`: it said itself that it was
 * waiting for the rest of an update, so the earbud that was cut off is this one.
 */
export function whenWritten({ done, cutOff }: PairState, which: WhichEarbud, waited: boolean): PairState | null {
  if (which === "both" || (done && (which === "one" || done === otherSide(which)))) return null;
  return { done: which, cutOff: which === "one" && cutOff === "one" && !waited ? cutOff : without(cutOff, which) };
}

/** The earbud that still needs the file. */
export const nextEarbud = (state: PairState | null): NextEarbud | undefined =>
  !state?.done ? undefined : state.done === "one" ? "other" : otherSide(state.done);

/** Whether the connected earbuds are the pair the note is about. */
export function isSamePair(note: Pick<HalfDone, "pair" | "at">, pair: PairId, now = Date.now()): boolean {
  if (pair.product !== note.pair.product) return false;
  return (pair.key !== null && pair.key === note.pair.key) || now - note.at < SAME_SITTING_MS;
}

export function useHalfDone(): HalfDone | null {
  const raw = useSyncExternalStore(
    (l) => {
      listeners.add(l);
      window.addEventListener("storage", l);
      return () => {
        listeners.delete(l);
        window.removeEventListener("storage", l);
      };
    },
    () => readStore(KEY),
    () => readStore(KEY),
  );
  return parseHalfDone(raw);
}
