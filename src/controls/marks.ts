import { useSyncExternalStore } from "react";

/**
 * What became of the last change to a setting, shown next to its control instead of a toast.
 * `done`: the earbuds have the new value. `sent`: they said nothing back. `refused`: they kept
 * the old one.
 */
export type Mark = "done" | "sent" | "refused";

const DONE_MS = 900;
const marks = new Map<string, Mark>();
const timers = new Map<string, ReturnType<typeof setTimeout>>();
const listeners = new Set<() => void>();

export function setMark(key: string, mark: Mark | null): void {
  clearTimeout(timers.get(key));
  timers.delete(key);
  if (mark) marks.set(key, mark);
  else marks.delete(key);
  // Success has been seen after a moment. The others stay until the next change.
  if (mark === "done") timers.set(key, setTimeout(() => setMark(key, null), DONE_MS));
  listeners.forEach((l) => l());
}

/** Another pair of earbuds knows nothing of these. */
export function clearMarks(): void {
  timers.forEach((t) => clearTimeout(t));
  timers.clear();
  marks.clear();
  listeners.forEach((l) => l());
}

export const markOf = (key: string): Mark | null => marks.get(key) ?? null;

export function useMark(key: string): Mark | null {
  return useSyncExternalStore(
    (l) => {
      listeners.add(l);
      return () => listeners.delete(l);
    },
    () => markOf(key),
    () => null,
  );
}
