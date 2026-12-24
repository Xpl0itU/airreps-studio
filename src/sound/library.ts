/** "My sounds": curves the owner kept, in this browser only. */
import { MAX_SOUND_NAME, cleanSoundName } from "../lib/eqShare";
import type { EqBand } from "../lib/peq";
import { readStore, writeStore } from "../util";
import { asRecord, parseJson, readBands } from "./storedBands";
import { createStore } from "./store";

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

const newId = () => crypto.randomUUID?.() ?? `${Date.now()}-${Math.random().toString(36).slice(2)}`;

const same = (a: Omit<MySound, "id">, b: Omit<MySound, "id">) =>
  a.onTop === b.onTop && a.name === b.name && JSON.stringify(a.bands) === JSON.stringify(b.bands);

/** Newest first. Returns false when the list is full; the same sound twice is kept once. */
export function keepSound(sound: Omit<MySound, "id">): boolean {
  const all = library.get();
  if (all.some((s) => same(s, sound))) return true;
  if (all.length >= MAX_MY_SOUNDS) return false;
  library.set([{ ...sound, id: newId() }, ...all]);
  return true;
}

export function renameSound(id: string, name: string): void {
  const clean = cleanSoundName(name);
  if (clean) library.set(library.get().map((s) => (s.id === id ? { ...s, name: clean } : s)));
}

/** "Rock" becomes "Rock 2", next to the original. */
export function duplicateSound(id: string): boolean {
  const all = library.get();
  const at = all.findIndex((s) => s.id === id);
  if (at < 0 || all.length >= MAX_MY_SOUNDS) return false;
  const base = all[at].name.replace(/ \d+$/, "");
  const taken = new Set(all.map((s) => s.name));
  const numbered = (n: number) => `${[...base].slice(0, MAX_SOUND_NAME - ` ${n}`.length).join("")} ${n}`;
  let n = 2;
  while (taken.has(numbered(n))) n++;
  library.set([...all.slice(0, at + 1), { ...all[at], id: newId(), name: numbered(n) }, ...all.slice(at + 1)]);
  return true;
}

/** Returns what brings it back to the same place. */
export function removeSound(id: string): () => void {
  const all = library.get();
  const at = all.findIndex((s) => s.id === id);
  if (at < 0) return () => {};
  library.set(all.filter((s) => s.id !== id));
  return () => {
    const now = library.get();
    library.set([...now.slice(0, at), all[at], ...now.slice(at)].slice(0, MAX_MY_SOUNDS));
  };
}

export function resetLibraryForTest(text: string | null = null): void {
  library.set(readLibrary(text));
}
