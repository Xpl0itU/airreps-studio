/**
 * Which build Studio put on a pair, remembered in this browser.
 *
 * Many models report the same number before and after an update, so the earbuds themselves
 * cannot say that the new sounds are on them. This is only a note of what Studio did, and it
 * is shown as one. It counts while the earbuds report the number they had right afterwards.
 */
import { useSyncExternalStore } from "react";
import { COMMUNITY_FIRMWARES, type CommunityFirmwareEntry } from "../lib/models";
import { readStore, writeStore } from "../util";
import { sameVersion } from "./builds";

const KEY = "airreps.installs";
const KEEP = 12;

export interface InstallNote {
  /** Catalog id. Files of one's own are not remembered: Studio has no name for them. */
  entryId: string;
  /** The version the earbuds reported after the update. */
  reported: string;
  at: number;
}

const listeners = new Set<() => void>();

function parse(raw: string | null): Record<string, InstallNote> {
  try {
    const all = JSON.parse(raw || "{}") as Record<string, Partial<InstallNote>>;
    return Object.fromEntries(
      Object.entries(all).filter(
        ([, n]) => typeof n?.entryId === "string" && typeof n.reported === "string" && typeof n.at === "number",
      ),
    ) as Record<string, InstallNote>;
  } catch {
    return {};
  }
}

function save(all: Record<string, InstallNote>) {
  const newest = Object.entries(all).sort((a, b) => b[1].at - a[1].at).slice(0, KEEP);
  writeStore(KEY, JSON.stringify(Object.fromEntries(newest)));
  listeners.forEach((l) => l());
}

/** `key` from `stableDeviceKey`; without one nothing is remembered. */
export function rememberInstall(key: string | null, note: InstallNote): void {
  if (key) save({ ...parse(readStore(KEY)), [key]: note });
}

/** The note for this pair, or null when the earbuds report another version by now. */
export function findInstall(
  raw: string | null,
  key: string | null,
  reported: string | null,
): { build: CommunityFirmwareEntry; at: number } | null {
  const note = key ? parse(raw)[key] : undefined;
  if (!note || !sameVersion(note.reported, reported)) return null;
  const build = COMMUNITY_FIRMWARES.find((b) => b.id === note.entryId);
  return build ? { build, at: note.at } : null;
}

export function useInstall(key: string | null, reported: string | null) {
  const raw = useSyncExternalStore(
    (l) => {
      listeners.add(l);
      window.addEventListener("storage", l);
      return () => {
        listeners.delete(l);
        window.removeEventListener("storage", l);
      };
    },
    () => readStore(KEY),
    () => null,
  );
  return findInstall(raw, key, reported);
}
