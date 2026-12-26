import { useSyncExternalStore } from "react";
import { readStore, writeStore } from "./util";

/**
 * "Show technical names": setting numbers, key IDs and protocol commands next to the plain
 * names. Off for everyone, one switch away for modders and support (Device, Technical details).
 */
const KEY = "airreps.tech";
const listeners = new Set<() => void>();
let on: boolean | null = null;

const read = () => (on ??= readStore(KEY) === "1");

export function setTechNames(next: boolean): void {
  on = next;
  writeStore(KEY, next ? "1" : "0");
  listeners.forEach((l) => l());
}

export function useTechNames(): boolean {
  return useSyncExternalStore(
    (l) => {
      listeners.add(l);
      return () => listeners.delete(l);
    },
    read,
    () => false,
  );
}
