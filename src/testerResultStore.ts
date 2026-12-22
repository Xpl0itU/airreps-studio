/**
 * The tester build this browser installed last, until its owner has said how it went.
 *
 * The headset restarts right after an update, which moves the finish card out of view, and
 * trying a build takes longer than the page stays open anyway (#36, comment 7962994568). So
 * the question is kept in localStorage and asked again on every page and the next visit.
 * Holds the catalog id and a time, nothing about the device.
 */
import { useSyncExternalStore } from "react";
import { COMMUNITY_FIRMWARES, type CommunityFirmwareEntry } from "./lib/models";
import { readStore, writeStore } from "./util";

const KEY = "airreps.testerResult";
/** Two weeks: long enough to try a build, short enough that the answer is still fresh. */
export const TESTER_RESULT_KEEP_MS = 14 * 24 * 60 * 60 * 1000;

const listeners = new Set<() => void>();

function save(raw: string): void {
  writeStore(KEY, raw);
  for (const cb of listeners) cb();
}

/** Call once a tester build is installed. A newer one replaces the older question. */
export function rememberTesterInstall(buildId: string, now = Date.now()): void {
  save(JSON.stringify({ buildId, at: now }));
}

/** The result was sent, or the owner doesn't want to answer. */
export function clearTesterResult(): void {
  save("");
}

/** The build to ask about, or null. Anything unreadable, too old or no longer a tester build is null. */
export function parseTesterResult(raw: string | null, now = Date.now()): CommunityFirmwareEntry | null {
  try {
    const v = JSON.parse(raw || "null") as { buildId?: unknown; at?: unknown } | null;
    if (typeof v?.at !== "number" || v.at > now || now - v.at > TESTER_RESULT_KEEP_MS) return null;
    return COMMUNITY_FIRMWARES.find((f) => f.id === v.buildId && f.tester) ?? null;
  } catch {
    return null;
  }
}

function subscribe(cb: () => void): () => void {
  listeners.add(cb);
  window.addEventListener("storage", cb);
  return () => {
    listeners.delete(cb);
    window.removeEventListener("storage", cb);
  };
}

export function usePendingTesterResult(): CommunityFirmwareEntry | null {
  return parseTesterResult(useSyncExternalStore(subscribe, () => readStore(KEY), () => null));
}
