/**
 * Whether this browser's owner has put away the hint that Apple mode is off.
 * Holds nothing about the device.
 */
import { useSyncExternalStore } from "react";
import { readStore, writeStore } from "./util";

/** Where the hint scrolls to: the iPhone identity check in the Device section. */
export const IDENTITY_CHECK_ID = "iphone-identity-check";

const KEY = "airreps.appleModeHint";
const listeners = new Set<() => void>();

export function dismissAppleModeHint(): void {
  writeStore(KEY, "dismissed");
  for (const cb of listeners) cb();
}

function subscribe(cb: () => void): () => void {
  listeners.add(cb);
  window.addEventListener("storage", cb);
  return () => {
    listeners.delete(cb);
    window.removeEventListener("storage", cb);
  };
}

export function useAppleModeHintDismissed(): boolean {
  return useSyncExternalStore(
    subscribe,
    () => readStore(KEY) === "dismissed",
    () => false,
  );
}
