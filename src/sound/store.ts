import { useSyncExternalStore } from "react";
import { readStore, writeStore } from "../util";

/** A value that outlives the page it is shown on. */
export interface Store<T> {
  get(): T;
  set(next: T): void;
  use(): T;
}

/** `load` runs on first use, so importing a store never touches the browser's storage. */
export function createStore<T>(load: () => T): Store<T> {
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
      listeners.forEach((l) => l());
    },
    use: () => useSyncExternalStore(subscribe, get, get),
  };
}

/** A value in the browser's storage. */
export interface KeptStore<T> extends Store<T> {
  /** False when the browser did not store it. Then nothing has changed. */
  set(next: T): boolean;
  /** For what has to go on without the browser's storage: it counts in this tab, until it is closed. */
  hold(next: T): void;
  /** Whether the value is only held. */
  isHeld(): boolean;
  /** How often another tab has changed the value since this one first read it. */
  changedElsewhere(): number;
}

/**
 * Every open tab can change the value, so it is looked up anew each time. A tab that went on with
 * what it once read would write that back over what the owner has kept in another one since.
 */
export function createKeptStore<T>(key: string, read: (text: string | null) => T): KeptStore<T> {
  const listeners = new Set<() => void>();
  /** The value, and the text that was stored when it became that. */
  let last: { text: string | null; value: T; held?: true } | null = null;
  let elsewhere = 0;
  const now = () => {
    const text = readStore(key);
    if (last?.text === text) return last;
    if (last) elsewhere++;
    return (last = { text, value: read(text) });
  };
  const get = () => now().value;
  const change = (next: typeof last) => {
    last = next;
    listeners.forEach((l) => l());
  };
  const subscribe = (listener: () => void) => {
    listeners.add(listener);
    window.addEventListener("storage", listener);
    return () => {
      listeners.delete(listener);
      window.removeEventListener("storage", listener);
    };
  };
  return {
    get,
    set(value) {
      const text = JSON.stringify(value);
      const stored = writeStore(key, text);
      if (stored) change({ text, value });
      return stored;
    },
    hold: (value) => change({ text: readStore(key), value, held: true }),
    isHeld: () => now().held === true,
    changedElsewhere: () => elsewhere,
    use: () => useSyncExternalStore(subscribe, get, get),
  };
}
