/**
 * The comparison of what is on the earbuds with the builds Studio knows.
 *
 * It reads for a while, so its answer is kept for the connection: the status page, the
 * receipt and the page about it all show the same one.
 */
import { useSyncExternalStore } from "react";
import { describeSession } from "../deviceView";
import { COMMUNITY_FIRMWARES } from "../lib/models";
import type { FirmwareVerificationResult } from "../lib/yfy";
import type { Session } from "../session";
import { installedOn, rememberFound } from "./installs";

export interface InstalledCheck {
  sessionId: number;
  running: boolean;
  result: FirmwareVerificationResult | null;
  error: unknown;
  /** When it ended; 0 while it runs. */
  at: number;
}

let check: InstalledCheck | null = null;
const listeners = new Set<() => void>();

function set(next: InstalledCheck) {
  check = next;
  listeners.forEach((l) => l());
}

const checkOf = (session: Session | null) => (check && check.sessionId === session?.id ? check : null);

/** The answer for this connection, or null when nobody asked yet. */
export function useInstalledCheck(session: Session | null): InstalledCheck | null {
  return useSyncExternalStore(
    (l) => {
      listeners.add(l);
      return () => listeners.delete(l);
    },
    () => checkOf(session),
    () => checkOf(session),
  );
}

/**
 * The official 865.10 has no iPhone popup. Early builds of the community have it but kept that
 * number, so only the comparison tells them apart, or what is noted about this pair from before.
 */
export function lacksPopup(session: Session | null, compared = checkOf(session)): boolean {
  if (session?.chipset !== "yfy" || !session.info.isUnpatched86510) return false;
  const found = compared?.result ? compared.result.matchedEntry : installedOn(session)?.build;
  return !found || found.channel === "official";
}

/** When the comparison read one earbud and did not reach the other; 0 when that did not happen. */
export const otherMissedAt = (compared: InstalledCheck | null): number =>
  compared?.result?.cm4Sha256 && compared.result.partnerMatchesAgent === null ? compared.at : 0;

/** Only some models can be compared: Studio needs to know what their memory should hold. */
export function canCheckInstalled(session: Session | null): session is Extract<Session, { chipset: "yfy" }> {
  if (session?.chipset !== "yfy") return false;
  const id = describeSession(session).model?.id;
  return COMMUNITY_FIRMWARES.some((f) => f.modelId === id && f.activePartitions);
}

export async function runInstalledCheck(session: Session): Promise<void> {
  if (!canCheckInstalled(session)) return;
  const sessionId = session.id;
  if (check?.sessionId === sessionId && check.running) return;
  set({ sessionId, running: true, result: null, error: null, at: 0 });
  let result: FirmwareVerificationResult | null = null;
  let error: unknown = null;
  try {
    result = await session.yfy.verifyInstalledFirmware();
    // Not when only one of the two earbuds runs it.
    if (result.matchedEntry && result.partnerMatchesAgent !== false) rememberFound(session, result.matchedEntry.id);
  } catch (e) {
    error = e;
  }
  // Other earbuds were connected meanwhile, and may have asked for themselves.
  if (check?.sessionId === sessionId) set({ sessionId, running: false, result, error, at: Date.now() });
}
