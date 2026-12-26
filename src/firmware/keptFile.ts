import { useSyncExternalStore } from "react";

/**
 * The file chosen for an update, one per chip family. It lives outside the components: an update
 * that was put aside goes on with the same file, and the owner may look at Home in between.
 */
export function keptFile<T extends object | null>(nothing: T) {
  let kept = nothing;
  const listeners = new Set<() => void>();
  const get = () => kept;
  return {
    /** Goes up with every choice, so a slow download never replaces a newer one. */
    choice: { current: 0 },
    set(next: T | ((was: T) => T)): void {
      kept = typeof next === "function" ? next(kept) : next;
      listeners.forEach((l) => l());
    },
    use: (): T =>
      useSyncExternalStore(
        (l) => {
          listeners.add(l);
          return () => listeners.delete(l);
        },
        get,
        get,
      ),
  };
}
