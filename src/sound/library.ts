/** "My sounds": curves the owner kept, in this browser only. */
import { MAX_SOUND_NAME, cleanSoundName } from "../lib/eqShare";
import type { EqBand } from "../lib/peq";
import { asRecord, parseJson, readBands } from "./storedBands";
import { createKeptStore, type KeptStore } from "./store";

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

export const library = createKeptStore(KEY, readLibrary);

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

/** The name something is kept under, or why it is not: the list is full, or the browser stored nothing. */
export type Kept = { name: string; problem?: undefined } | { name?: undefined; problem: "full" | "refused" };

/** Newest first. */
export function keepSound(sound: Omit<MySound, "id">): Kept {
  const all = library.get();
  const there = findKept(all, sound);
  if (there) return { name: there.name };
  if (all.length >= MAX_MY_SOUNDS) return { problem: "full" };
  const name = freeName(sound.name, all);
  return library.set([{ ...sound, name, id: newId() }, ...all]) ? { name } : { problem: "refused" };
}

/** False when the browser did not store it. */
export function renameSound(id: string, name: string): boolean {
  const clean = cleanSoundName(name);
  return !clean || library.set(library.get().map((s) => (s.id === id ? { ...s, name: clean } : s)));
}

/** Puts a copy with its own name next to the original. */
export function duplicateSound(id: string): Kept {
  const all = library.get();
  const at = all.findIndex((s) => s.id === id);
  if (at < 0 || all.length >= MAX_MY_SOUNDS) return { problem: "full" };
  const name = freeName(all[at].name, all);
  const copy = { ...all[at], id: newId(), name };
  return library.set([...all.slice(0, at + 1), copy, ...all.slice(at + 1)]) ? { name } : { problem: "refused" };
}

/**
 * Returns what brings it back to the same place, which is false when the browser did not store it.
 * Once its place was given away that does nothing: no other entry may go for it. Null when the
 * browser did not store the list without it.
 */
export function removeEntry<T extends { id: string }>(list: KeptStore<T[]>, id: string, max: number): (() => boolean) | null {
  const all = list.get();
  const at = all.findIndex((s) => s.id === id);
  if (at < 0) return () => true;
  if (!list.set(all.filter((s) => s.id !== id))) return null;
  return () => {
    const now = list.get();
    return now.length >= max || list.set([...now.slice(0, at), all[at], ...now.slice(at)]);
  };
}

export const removeSound = (id: string) => removeEntry(library, id, MAX_MY_SOUNDS);
