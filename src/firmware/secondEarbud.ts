/**
 * Huilian earbuds are updated one at a time, with a restart and a new connection in between.
 * This note says which one is done, or that an update was cut off halfway. It is kept in the
 * browser, so closing the page after the first earbud does not lose the second one.
 */
import { useSyncExternalStore } from "react";
import { stableDeviceKey } from "../lib/deviceKey";
import type { Session } from "../session";
import { readStore, writeStore } from "../util";

const KEY = "airreps.huilianUpdate";
const MAX_AGE_MS = 14 * 24 * 3600 * 1000;
/** Each earbud can report an address of its own; right after the first one that is fine. */
const SAME_SITTING_MS = 2 * 3600 * 1000;

export type Side = "left" | "right";

const otherSide = (side: Side): Side => (side === "left" ? "right" : "left");

export interface HalfDone {
  /** `cut-off`: this side was being written. `other-left`: this side is done. */
  state: "cut-off" | "other-left";
  side: Side;
  /** Cut off: the other side got this file before, and does not need it again. */
  otherDone?: boolean;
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

export function parseHalfDone(raw: string | null, now = Date.now()): HalfDone | null {
  try {
    const v = JSON.parse(raw || "null") as Partial<HalfDone> | null;
    const known =
      v !== null &&
      (v.state === "cut-off" || v.state === "other-left") &&
      (v.side === "left" || v.side === "right") &&
      [v.sha256, v.name, v.fileName, v.pair?.product].every((s) => typeof s === "string") &&
      typeof v.at === "number";
    return known && now - v.at! < MAX_AGE_MS ? (v as HalfDone) : null;
  } catch {
    return null;
  }
}

/** The side that already has this file, as far as the note knows. */
export function doneSide(note: HalfDone | null, sha256: string | undefined): Side | undefined {
  if (!note || note.sha256 !== sha256) return undefined;
  if (note.state === "other-left") return note.side;
  return note.otherDone ? otherSide(note.side) : undefined;
}

/** What to note while `side` is written: nothing about the other one gets lost. */
export const cutOffNote = (side: Side, done: Side | undefined): Pick<HalfDone, "state" | "side" | "otherDone"> => ({
  state: "cut-off",
  side,
  otherDone: done === otherSide(side),
});

/** The side that still needs the file once `side` has it, or null when both have it. */
export const sideAfter = (side: Side, done: Side | undefined): Side | null =>
  done === otherSide(side) ? null : otherSide(side);

/** Whether the connected earbuds are the pair the note is about. */
export function isSamePair(note: HalfDone, pair: PairId, now = Date.now()): boolean {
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
