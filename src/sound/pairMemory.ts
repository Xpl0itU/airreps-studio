/**
 * What Studio remembers about the sounds on one pair. The earbuds store curves but no names,
 * and a firmware update can empty the slots, so names and copies are kept in this browser.
 */
import { stableDeviceKey } from "../lib/deviceKey";
import { cleanSoundName } from "../lib/eqShare";
import type { EqBand } from "../lib/peq";
import type { YfySession } from "../session";
import type { SoundSource } from "./draft";
import { gallerySound } from "./gallery";
import { asRecord, parseJson, readBands } from "./storedBands";
import { createKeptStore, createStore, type KeptStore } from "./store";

export type Slot = 1 | 2 | 3 | 4;
export const SLOTS: readonly Slot[] = [1, 2, 3, 4];

export type Side = "left" | "right" | "unknown";

/** What a title is made of. It is put together when it is shown, in the language of that moment. */
export interface SoundName {
  /** What the owner called it; empty when they did not. */
  name: string;
  /** The ready-made sound it started as. */
  origin?: string | null;
  from?: SoundSource | null;
}

export interface KeptSlot extends SoundName {
  /** Fingerprint of the record in the slot (`curveSig`). */
  sig: string;
  /** What the owner drew, to open it in the editor again; null for a curve from elsewhere. */
  bands: EqBand[] | null;
  /** Coefficient key of the maker's sound it was added to; null for a curve from zero. */
  base: number | null;
  /** The record itself, in base64. */
  coefs: string;
}

/** A curve that sits in slot 4 only to be tried, and what to go back to. */
export interface Trial {
  sig: string;
  presetIndex: number;
  before: KeptSlot | null;
}

export interface PairMemory {
  slots: Partial<Record<Slot, KeptSlot>>;
  /** Coefficient key of the maker's sound that changes are added to; null until one was used. */
  base: number | null;
  /** Slots whose last save reached only this earbud. */
  oneSided: Partial<Record<Slot, Side>>;
  trial: Trial | null;
}

const EMPTY: PairMemory = { slots: {}, base: null, oneSided: {}, trial: null };
const PREFIX = "airreps.eq.pair.v1.";
const MAX_COEFS_CHARS = 1400;

export const toBase64 = (bytes: Uint8Array) => btoa(Array.from(bytes, (b) => String.fromCharCode(b)).join(""));
export const fromBase64 = (text: string) => Uint8Array.from(atob(text), (c) => c.charCodeAt(0));

function readKept(raw: unknown): KeptSlot | null {
  const { sig, name, origin, from, bands, base, coefs } = asRecord(raw);
  if (typeof sig !== "string" || typeof coefs !== "string" || coefs.length > MAX_COEFS_CHARS) return null;
  if (!/^[A-Za-z0-9+/]+={0,2}$/.test(coefs)) return null;
  return {
    sig,
    name: cleanSoundName(name),
    origin: typeof origin === "string" && gallerySound(origin) ? origin : undefined,
    from: from === "link" || from === "file" ? from : undefined,
    bands: readBands(bands),
    base: typeof base === "number" ? base : null,
    coefs,
  };
}

export function readPairMemory(text: string | null): PairMemory {
  const raw = asRecord(parseJson(text));
  const trial = asRecord(raw.trial);
  const slots: PairMemory["slots"] = {};
  const oneSided: PairMemory["oneSided"] = {};
  for (const slot of SLOTS) {
    const kept = readKept(asRecord(raw.slots)[slot]);
    if (kept) slots[slot] = kept;
    const side = asRecord(raw.oneSided)[slot];
    if (side === "left" || side === "right" || side === "unknown") oneSided[slot] = side;
  }
  return {
    slots,
    oneSided,
    base: typeof raw.base === "number" ? raw.base : null,
    trial:
      typeof trial.sig === "string" && Number.isInteger(trial.presetIndex)
        ? { sig: trial.sig, presetIndex: trial.presetIndex as number, before: readKept(trial.before) }
        : null,
  };
}

const memories = new Map<string, KeptStore<PairMemory>>();
const nobody = createStore(() => EMPTY);

/**
 * Without an address or serial the memory lasts for this connection. The same goes for the
 * demo, whose earbuds are factory-new on every visit.
 */
const lastingKey = (s: YfySession) => (s.kind === "demo" ? null : stableDeviceKey(s));

function memoryOf(s: YfySession): KeptStore<PairMemory> {
  const key = lastingKey(s) ?? `session-${s.id}`;
  const memory = memories.get(key) ?? createKeptStore(PREFIX + key, readPairMemory);
  memories.set(key, memory);
  return memory;
}

export const pairMemory = (s: YfySession): PairMemory => memoryOf(s).get();

/** How often another tab has changed what is remembered about the pair. */
export const pairChangedElsewhere = (s: YfySession): number => memoryOf(s).changedElsewhere();

/** False when the browser refused to store it. It counts until the page is closed then. */
export function rememberPair(s: YfySession, patch: Partial<PairMemory>): boolean {
  const memory = memoryOf(s);
  const next = { ...memory.get(), ...patch };
  const lasts = lastingKey(s) !== null;
  if (lasts && memory.set(next)) return true;
  memory.hold(next);
  return !lasts;
}

/** False like `rememberPair`. */
export function rememberSlot(s: YfySession, slot: Slot, kept: KeptSlot | null): boolean {
  const { [slot]: _, ...others } = pairMemory(s).slots;
  return rememberPair(s, { slots: kept ? { ...others, [slot]: kept } : others });
}

/** Which earbud is the only one that has a slot's sound; null when nothing is missing. */
export function rememberSide(s: YfySession, slot: Slot, side: Side | null): void {
  const { [slot]: before, ...others } = pairMemory(s).oneSided;
  if (before !== (side ?? undefined)) rememberPair(s, { oneSided: side ? { ...others, [slot]: side } : others });
}

/** Re-renders when anything about the pair's memory changes. */
export const usePairMemory = (s: YfySession | null): PairMemory => (s ? memoryOf(s) : nobody).use();

export const forgetPairsForTest = () => memories.clear();
