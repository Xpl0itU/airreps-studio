/**
 * Huilian earbuds are updated one at a time, with a restart and a new connection in between.
 * A note per pair says which one is done and which one was cut off halfway. It is kept in the
 * browser, so closing the page after the first earbud does not lose the second one.
 */
import { useSyncExternalStore } from "react";
import { isAddressKey, stableDeviceKey } from "../lib/deviceKey";
import type { Session } from "../session";
import { readStore, writeStore } from "../util";
import type { EarbudSide, NextEarbud, WhichEarbud } from "./run";

const KEY = "airreps.huilianUpdate";
const ASKED_KEY = "airreps.huilianAsked";
const MAX_NOTES = 4;
const MAX_AGE_MS = 14 * 24 * 3600 * 1000;
/** No earbud plays longer than this without its case, and the case restarts it. */
const ASKED_AGE_MS = 6 * 3600 * 1000;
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

/**
 * How much speaks for something noted earlier being about the earbuds that are connected now.
 * - `same`: the same address, or serial where there is no address.
 * - `likely`: moments ago, and at least one of the two reported no address.
 * - `maybe`: moments ago, with another address. Each earbud can report one of its own.
 * - `model`: only the model. That is enough to warn, and for nothing else.
 */
export type Match = (typeof MATCHES)[number];
const MATCHES = ["same", "likely", "maybe", "model"] as const;

const isDemo = ({ key }: PairId) => Boolean(key?.startsWith("demo-"));
/** What is noted about demo earbuds says nothing about real ones, and the other way round. */
const sameModel = (a: PairId, b: PairId) => a.product === b.product && isDemo(a) === isDemo(b);

const haveOtherAddress = (a: PairId, b: PairId) => isAddressKey(a.key) && isAddressKey(b.key) && a.key !== b.key;

export function matchOf(noted: { pair: PairId; at: number }, pair: PairId, now = Date.now()): Match | null {
  if (!sameModel(noted.pair, pair)) return null;
  if (pair.key !== null && pair.key === noted.pair.key) return "same";
  if (now - noted.at >= SAME_SITTING_MS) return "model";
  return haveOtherAddress(pair, noted.pair) ? "maybe" : "likely";
}

export const isSure = (match?: Match | null): boolean => match === "same" || match === "likely";

export interface Found {
  note: HalfDone;
  match: Match;
}

/** The note that most likely is about these earbuds. Of two that fit as well, the one that warns. */
export function findNote(notes: HalfDone[], pair: PairId, now = Date.now()): Found | null {
  for (const match of MATCHES) {
    const all = notes.filter((n) => matchOf(n, pair, now) === match);
    const note = all.find((n) => n.cutOff) ?? (match === "model" ? undefined : all[0]);
    if (note) return { note, match };
  }
  return null;
}

/** Cut off, as far as any note about this model can tell. Enough to warn, and for nothing else. */
export function maybeCutOff(notes: HalfDone[], pair: PairId, found: Found | null): WhichEarbud | null {
  if (!found || found.note.cutOff) return found?.note.cutOff ?? null;
  // Cut off on the side that is done here: that one is from another pair.
  const fits = (n: HalfDone) => sameModel(n.pair, pair) && (n.cutOff === "one" || n.cutOff !== found.note.done);
  return notes.find((n) => n.cutOff && fits(n))?.cutOff ?? null;
}

export interface PairStatus {
  found: Found | null;
  /** Cut off, as far as the notes can tell. */
  warned: WhichEarbud | null;
  asked: WhichEarbud | null;
  /** The connected earbud says that it waits for the rest of an update. */
  waits: boolean;
  /** Half-written: Studio noted which one, or the one that is connected says so. */
  cutOff: WhichEarbud | null;
  /** It waits for an update for no other reason than that Studio told it to. */
  onlyAsked: boolean;
}

/** What the notes and the connected earbud say together. `inOtaMode` is null until it has answered. */
export function pairStatus(notes: HalfDone[], pair: PairId, inOtaMode: boolean | null): PairStatus {
  const found = findNote(notes, pair);
  const warned = maybeCutOff(notes, pair, found);
  const asked = askedEarbud(pair);
  const waits = inOtaMode === true && !asked;
  return { found, warned, asked, waits, cutOff: warned ?? (waits ? "one" : null), onlyAsked: inOtaMode === true && !waits && !warned };
}

const listeners = new Set<() => void>();

/** "Left is done" and "right is done" can be one pair, where each earbud reports its own address. */
const completes = (a: HalfDone, b: HalfDone) =>
  sameModel(a.pair, b.pair) && !a.cutOff && !b.cutOff && (a.done !== b.done || a.done === "one");

/** Puts a note in the place of another one. Null: there is none, or there is no more to note. */
export function replaceNote(old: HalfDone | null, next: HalfDone | null): void {
  const others = parseNotes(readStore(KEY)).filter(
    (n) => (n.at !== old?.at || n.pair.key !== old.pair.key) && !(next && completes(n, next)),
  );
  writeStore(KEY, JSON.stringify([...(next ? [next] : []), ...others].slice(0, MAX_NOTES)));
  listeners.forEach((l) => l());
}

const DONE: ReadonlyArray<unknown> = ["left", "right", "one", null] satisfies Array<PairState["done"]>;
const CUT_OFF: ReadonlyArray<unknown> = [...DONE, "both"];

function isNote(v: Partial<HalfDone> | null, now: number): v is HalfDone {
  return (
    v !== null &&
    DONE.includes(v.done) &&
    CUT_OFF.includes(v.cutOff) &&
    Boolean(v.done || v.cutOff) &&
    [v.sha256, v.name, v.fileName, v.pair?.product].every((s) => typeof s === "string") &&
    typeof v.at === "number" &&
    now - v.at < MAX_AGE_MS
  );
}

/** Newest first. */
export function parseNotes(raw: string | null, now = Date.now()): HalfDone[] {
  try {
    const all: unknown = JSON.parse(raw || "[]");
    return Array.isArray(all) ? all.filter((v) => isNote(v, now)) : [];
  } catch {
    return [];
  }
}

/** Told to wait for an update, and nothing was written after that. `which` can be one of a pair. */
interface Asked {
  pair: PairId;
  which: WhichEarbud;
  at: number;
}

function askedOnes(now: number): Asked[] {
  try {
    const all: unknown = JSON.parse(readStore(ASKED_KEY) || "[]");
    return Array.isArray(all)
      ? all.filter((a) => a?.pair && CUT_OFF.includes(a.which) && a.which && now - a.at < ASKED_AGE_MS)
      : [];
  } catch {
    return [];
  }
}

const askedOf = (all: Asked[], pair: PairId, now: number) =>
  all.find((a) => matchOf(a, pair, now) === "same") ?? all.find((a) => isSure(matchOf(a, pair, now)));

/** The earbud of this pair that waits for an update for no other reason. `one`: any of them. */
export const askedEarbud = (pair: PairId, now = Date.now()): WhichEarbud | null =>
  askedOf(askedOnes(now), pair, now)?.which ?? null;

/** Any earbud waits in its updater because Studio told it to. The case does not get it out of there. */
export const anyAsked = (now = Date.now()): boolean => askedOnes(now).some((a) => !isDemo(a.pair));

function noteAsked(pair: PairId, which: WhichEarbud | null): void {
  const at = Date.now();
  const all = askedOnes(at);
  const old = askedOf(all, pair, at);
  const next = [...(which ? [{ pair, which, at }] : []), ...all.filter((a) => a !== old)];
  writeStore(ASKED_KEY, JSON.stringify(next.slice(0, MAX_NOTES)));
}

/** An earbud was told to wait for an update, and nothing was written on it. */
export function rememberAsked(pair: PairId, which: WhichEarbud): void {
  const asked = askedEarbud(pair);
  noteAsked(pair, !asked || asked === which ? which : "both");
}

/**
 * Something is written on this earbud now, or it was restarted. `one`: it did not say which it is,
 * and that says nothing about an earbud that did.
 */
export function forgetAsked(pair: PairId, which: WhichEarbud): void {
  const asked = askedEarbud(pair);
  const rest = asked === "one" ? null : without(asked, which);
  if (rest !== asked) noteAsked(pair, rest);
}

export const NOTHING: PairState = { done: null, cutOff: null };

/** What an update with this file starts from. Another file makes both earbuds start over. */
export const stateFor = (found: Found | null, sha256: string | undefined): PairState => ({
  done: found && found.match !== "model" && found.note.sha256 === sha256 ? found.note.done : null,
  cutOff: found?.note.cutOff ?? null,
});

/**
 * Whether the earbud that answered is from another pair than the one in the note: it is on the side
 * of the half-written one, and it is whole or has another address. `waits`: whether it says that it
 * is half-written too. Null: it does not say.
 */
export function isOtherPair({ note, match }: Found, pair: PairId, which: WhichEarbud, waits: boolean | null): boolean {
  const { cutOff } = note;
  // Of two that were cut off, the note has the address of only one.
  if (waits) return cutOff === which && haveOtherAddress(note.pair, pair);
  const sameSide = cutOff === which || cutOff === "both" || which === "both";
  const recognized = match === "same" || (match === "likely" && waits === null);
  return !recognized && cutOff !== null && which !== "one" && sameSide;
}

const without = (all: WhichEarbud | null, gone: WhichEarbud): WhichEarbud | null =>
  gone === "both" || all === gone ? null : all === "both" && gone !== "one" ? otherSide(gone) : all;

/** From here on an update that stops leaves this earbud half-written. */
export const whileWriting = ({ done, cutOff }: PairState, which: WhichEarbud): PairState => ({
  // One that does not say which it is can also be the one that is not done.
  done: which === "both" || (which === done && which !== "one") ? null : done,
  cutOff: !cutOff || cutOff === which ? which : "both",
});

/**
 * This earbud has the file now. Null when both have it. `waited`: whether it said that it was
 * waiting for the rest of an update, so that the one that was cut off is this one. Null: it did
 * not say.
 */
export function whenWritten({ done, cutOff }: PairState, which: WhichEarbud, waited: boolean | null): PairState | null {
  if (which === "one" && cutOff && waited === false) return { done: done ?? which, cutOff };
  if (which === "both" || (done && (which === "one" || done === otherSide(which)))) return null;
  return { done: which, cutOff: which === "one" && cutOff === "one" && !waited ? cutOff : without(cutOff, which) };
}

/** The earbud that still needs the file. */
export const nextEarbud = (state: PairState | null): NextEarbud | undefined =>
  !state?.done ? undefined : state.done === "one" ? "other" : otherSide(state.done);

function subscribe(l: () => void) {
  listeners.add(l);
  window.addEventListener("storage", l);
  return () => {
    listeners.delete(l);
    window.removeEventListener("storage", l);
  };
}

/** All of them, whichever earbuds are connected. */
export function useNotes(): HalfDone[] {
  const raw = useSyncExternalStore(
    subscribe,
    () => readStore(KEY),
    () => readStore(KEY),
  );
  return parseNotes(raw);
}

/** The notes about the connected earbuds, or about any real ones while none are connected. */
export function notesFor(notes: HalfDone[], session: Session | null): HalfDone[] {
  if (!session) return notes.filter((n) => !isDemo(n.pair));
  return session.chipset === "huilian" ? notes.filter((n) => matchOf(n, pairId(session)) !== null) : [];
}

/** Put away on this visit. Studio still has to know which earbud must not go into the case. */
const putAway = new Set<string>();
const idOf = (note: HalfDone) => `${note.at} ${note.pair.key}`;

/** Takes a note off the screen. One about an earbud that may not start comes back on the next visit. */
export function hideNote(note: HalfDone): void {
  if (!note.cutOff) return replaceNote(note, null);
  putAway.add(idOf(note));
  listeners.forEach((l) => l());
}

/** What there is to say about an update that is not finished on both earbuds. */
export interface Unfinished extends Pick<PairStatus, "waits" | "onlyAsked"> {
  note: HalfDone | null;
}

/** For the connected earbuds. Without any, it is about the pair that was updated last. */
export function useUnfinished(session: Session | null, inOtaMode: boolean | null): Unfinished {
  const notes = notesFor(useNotes(), session);
  const count = () => putAway.size;
  useSyncExternalStore(subscribe, count, count);
  if (session?.chipset === "huilian") {
    const { found, waits, onlyAsked } = pairStatus(notes, pairId(session), inOtaMode);
    const note = found?.note ?? null;
    // Once the earbud itself asks for the rest of the update, putting it off does not count.
    return { note: note && (waits || !putAway.has(idOf(note))) ? note : null, waits, onlyAsked };
  }
  const shown = notes.filter((n) => !putAway.has(idOf(n)));
  return { note: shown.find((n) => n.cutOff) ?? shown[0] ?? null, waits: false, onlyAsked: false };
}
