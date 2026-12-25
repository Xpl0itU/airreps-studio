/** "My setups": how the owner's earbuds were set at some point, in this browser only. */
import { cleanSoundName } from "../lib/eqShare";
import { freeName, newId } from "../sound/library";
import { asRecord, parseJson } from "../sound/storedBands";
import { createStore } from "../sound/store";
import { readStore, writeStore } from "../util";
import { readValues, type NamedValues } from "./code";
import type { Values } from "./settings";

export interface MySetup extends NamedValues {
  id: string;
}

const KEY = "airreps.setups.v1";
export const MAX_MY_SETUPS = 20;

function readValuesOrNull(raw: unknown): Values | null {
  try {
    return readValues(raw);
  } catch {
    return null;
  }
}

export function readMySetups(text: string | null): MySetup[] {
  const raw = parseJson(text);
  if (!Array.isArray(raw)) return [];
  return raw
    .map((entry): MySetup | null => {
      const { id, name, values: stored } = asRecord(entry);
      const values = readValuesOrNull(stored);
      const clean = cleanSoundName(name);
      return values && clean && typeof id === "string" ? { id, name: clean, values } : null;
    })
    .filter((s) => s !== null)
    .slice(0, MAX_MY_SETUPS);
}

export const mySetups = createStore<MySetup[]>(
  () => readMySetups(readStore(KEY)),
  (all) => writeStore(KEY, JSON.stringify(all)),
);

/** Newest first. Returns the name it is kept under, or null when the list is full. */
export function keepSetup({ name, values }: NamedValues): string | null {
  const all = mySetups.get();
  if (all.length >= MAX_MY_SETUPS) return null;
  const free = freeName(name, all);
  mySetups.set([{ id: newId(), name: free, values }, ...all]);
  return free;
}

export function renameSetup(id: string, name: string): void {
  if (name) mySetups.set(mySetups.get().map((s) => (s.id === id ? { ...s, name } : s)));
}

/** Returns what brings it back to the same place. */
export function removeSetup(id: string): () => void {
  const all = mySetups.get();
  const at = all.findIndex((s) => s.id === id);
  mySetups.set(all.filter((s) => s.id !== id));
  return () => {
    const now = mySetups.get();
    mySetups.set([...now.slice(0, at), all[at], ...now.slice(at)].slice(0, MAX_MY_SETUPS));
  };
}
