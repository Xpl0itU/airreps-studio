/**
 * Which build Studio put on a pair, or found there, remembered in this browser.
 *
 * Many models report the same number before and after an update, so the earbuds themselves
 * cannot say that the new sounds are on them. This is only a note of what Studio did or read, and
 * it is shown as one. It counts while the earbuds report the number they had right afterwards.
 */
import { useSyncExternalStore } from "react";
import { reportedVersion } from "../deviceView";
import { stableDeviceKey } from "../lib/deviceKey";
import { COMMUNITY_FIRMWARES, type CommunityFirmwareEntry } from "../lib/models";
import type { Session } from "../session";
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
  /** Studio found it when it compared their memory. Who installed it, and when, is not known. */
  found?: true;
}

export interface Installed {
  build: CommunityFirmwareEntry;
  at: number;
  found: boolean;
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

/** `key` from `stableDeviceKey`; without one nothing is remembered. Null: what was noted no longer holds. */
export function rememberInstall(key: string | null, note: InstallNote | null): void {
  if (!key) return;
  const { [key]: _old, ...others } = parse(readStore(KEY));
  save(note ? { ...others, [key]: note } : others);
}

/** The note for this pair, or null when the earbuds report another version by now. */
export function findInstall(
  raw: string | null,
  key: string | null,
  reported: string | null,
): Installed | null {
  const note = key ? parse(raw)[key] : undefined;
  if (!note || !sameVersion(note.reported, reported)) return null;
  const build = COMMUNITY_FIRMWARES.find((b) => b.id === note.entryId);
  return build ? { build, at: note.at, found: note.found === true } : null;
}

/** The same outside a component. */
export const installedOn = (session: Session): Installed | null =>
  findInstall(readStore(KEY), stableDeviceKey(session), reportedVersion(session));

/** Notes what the comparison found on real earbuds. A note that Studio installed it says more, and stays. */
export function rememberFound(session: Session, entryId: string): void {
  const reported = reportedVersion(session);
  if (session.kind === "demo" || !reported || installedOn(session)?.build.id === entryId) return;
  rememberInstall(stableDeviceKey(session), { entryId, reported, at: Date.now(), found: true });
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
