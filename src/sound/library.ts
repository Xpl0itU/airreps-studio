/** "My sounds": curves the owner kept, in this browser only. */
import { MAX_SOUND_NAME, cleanSoundName } from "../lib/eqShare";
import type { EqBand } from "../lib/peq";
import { readStore, writeStore } from "../util";
import { asRecord, parseJson, readBands } from "./storedBands";
import { createStore, type Store } from "./store";

export interface MySound {
  id: string;
  name: string;
  bands: EqBand[];
  onTop: boolean;
}

const KEY = "airreps.eq.library.v1";
export const MAX_MY_SOUNDS = 50;

export function readLibrary(text: string | null): MySound[] {
  const raw = parseJson(text);
  if (!Array.isArray(raw)) return [];
  return raw
    .map((entry): MySound | null => {
      const { id, name, bands: stored, onTop } = asRecord(entry);
      const bands = readBands(stored);
      const clean = cleanSoundName(name);
      return bands && clean && typeof id === "string" ? { id, name: clean, bands, onTop: onTop !== false } : null;
    })
    .filter((s) => s !== null)
    .slice(0, MAX_MY_SOUNDS);
}

export const library = createStore<MySound[]>(
  () => readLibrary(readStore(KEY)),
  (all) => writeStore(KEY, JSON.stringify(all)),
);

export const useMySounds = () => library.use();

export const newId = () => crypto.randomUUID?.() ?? `${Date.now()}-${Math.random().toString(36).slice(2)}`;

/** The entry with exactly this curve, whatever it is called. */
export const findKept = (all: readonly MySound[], { bands, onTop }: Pick<MySound, "bands" | "onTop">) =>
  all.find((s) => s.onTop === onTop && JSON.stringify(s.bands) === JSON.stringify(bands));

/** "Rock", or "Rock 2" when there is one already. */
export function freeName(name: string, all: ReadonlyArray<{ name: string }>): string {
  const taken = new Set(all.map((s) => s.name));
  if (!taken.has(name)) return name;
  const base = name.replace(/ \d+$/, "");
  const numbered = (n: number) => `${[...base].slice(0, MAX_SOUND_NAME - ` ${n}`.length).join("")} ${n}`;
  let n = 2;
  while (taken.has(numbered(n))) n++;
  return numbered(n);
}

/** Newest first. Returns the name it is kept under, or null when the list is full. */
export function keepSound(sound: Omit<MySound, "id">): string | null {
  const all = library.get();
  const there = findKept(all, sound);
  if (there) return there.name;
  if (all.length >= MAX_MY_SOUNDS) return null;
  const name = freeName(sound.name, all);
  library.set([{ ...sound, name, id: newId() }, ...all]);
  return name;
}

export function renameSound(id: string, name: string): void {
  const clean = cleanSoundName(name);
  if (clean) library.set(library.get().map((s) => (s.id === id ? { ...s, name: clean } : s)));
}

/** Puts a copy with its own name next to the original. False when the list is full. */
export function duplicateSound(id: string): boolean {
  const all = library.get();
  const at = all.findIndex((s) => s.id === id);
  if (at < 0 || all.length >= MAX_MY_SOUNDS) return false;
  const copy = { ...all[at], id: newId(), name: freeName(all[at].name, all) };
  library.set([...all.slice(0, at + 1), copy, ...all.slice(at + 1)]);
  return true;
}

/** Returns what brings it back to the same place. Once its place was given away it does nothing: no other entry may go for it. */
export function removeEntry<T extends { id: string }>(list: Store<T[]>, id: string, max: number): () => void {
  const all = list.get();
  const at = all.findIndex((s) => s.id === id);
  if (at < 0) return () => {};
  list.set(all.filter((s) => s.id !== id));
  return () => {
    const now = list.get();
    if (now.length < max) list.set([...now.slice(0, at), all[at], ...now.slice(at)]);
  };
}

export const removeSound = (id: string) => removeEntry(library, id, MAX_MY_SOUNDS);

export function resetLibraryForTest(text: string | null = null): void {
  library.set(readLibrary(text));
}
