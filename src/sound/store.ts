import { useSyncExternalStore } from "react";

/** A value that outlives the page it is shown on. */
export interface Store<T> {
  get(): T;
  set(next: T): void;
  use(): T;
}

/** `load` runs on first use, so importing a store never touches the browser's storage. */
export function createStore<T>(load: () => T, onSet?: (value: T) => void): Store<T> {
  const listeners = new Set<() => void>();
  let state: { value: T } | null = null;
  const get = () => (state ??= { value: load() }).value;
  const subscribe = (listener: () => void) => {
    listeners.add(listener);
    return () => void listeners.delete(listener);
  };
  return {
    get,
    set(value) {
      if (value === get()) return;
      state = { value };
      onSet?.(value);
      listeners.forEach((l) => l());
    },
    use: () => useSyncExternalStore(subscribe, get, get),
  };
}
