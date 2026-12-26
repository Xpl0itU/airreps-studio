import { useSyncExternalStore } from "react";

/**
 * What became of the last change to a setting, shown next to its control instead of a toast.
 * `done`: the earbuds have the new value. `sent`: they said nothing back. `refused`: they kept
 * the old one.
 */
export type Mark = "done" | "sent" | "refused";

const DONE_MS = 900;
const marks = new Map<string, Mark>();
/** The settings that a change without an answer was about, under the name of its mark. */
const unanswered = new Map<string, readonly string[]>();
const timers = new Map<string, ReturnType<typeof setTimeout>>();
const listeners = new Set<() => void>();

/** `fields`: for `sent`, the settings that would confirm it. */
export function setMark(key: string, mark: Mark | null, fields: readonly string[] = []): void {
  clearTimeout(timers.get(key));
  timers.delete(key);
  if (mark === "sent") unanswered.set(key, fields);
  else unanswered.delete(key);
  if (mark) marks.set(key, mark);
  else marks.delete(key);
  // Success has been seen after a moment. The others stay until the next change.
  if (mark === "done") timers.set(key, setTimeout(() => setMark(key, null), DONE_MS));
  listeners.forEach((l) => l());
}

/** The earbuds told these settings on their own. What they show now is no longer a guess. */
export function reported(fields: readonly string[]): void {
  for (const [key, waits] of [...unanswered]) {
    if (waits.length && waits.every((f) => fields.includes(f))) setMark(key, null);
  }
}

/** Another pair of earbuds knows nothing of these. */
export function clearMarks(): void {
  unanswered.clear();
  timers.forEach((t) => clearTimeout(t));
  timers.clear();
  marks.clear();
  listeners.forEach((l) => l());
}

export const markOf = (key: string): Mark | null => marks.get(key) ?? null;

const subscribe = (l: () => void) => {
  listeners.add(l);
  return () => listeners.delete(l);
};

export const useMark = (key: string): Mark | null => useSyncExternalStore(subscribe, () => markOf(key), () => null);

/** One of these changes has not been confirmed. */
export const useAnySent = (keys: readonly string[]): boolean =>
  useSyncExternalStore(subscribe, () => keys.some((k) => markOf(k) === "sent"), () => false);
