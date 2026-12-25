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

export interface InstalledCheck {
  sessionId: number;
  running: boolean;
  result: FirmwareVerificationResult | null;
  error: unknown;
}

let check: InstalledCheck | null = null;
const listeners = new Set<() => void>();

function set(next: InstalledCheck) {
  check = next;
  listeners.forEach((l) => l());
}

/** The answer for this connection, or null when nobody asked yet. */
export function useInstalledCheck(session: Session | null): InstalledCheck | null {
  const current = useSyncExternalStore(
    (l) => {
      listeners.add(l);
      return () => listeners.delete(l);
    },
    () => check,
    () => check,
  );
  return current && current.sessionId === session?.id ? current : null;
}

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
  set({ sessionId, running: true, result: null, error: null });
  let result: FirmwareVerificationResult | null = null;
  let error: unknown = null;
  try {
    result = await session.yfy.verifyInstalledFirmware();
  } catch (e) {
    error = e;
  }
  // Other earbuds were connected meanwhile, and may have asked for themselves.
  if (check?.sessionId === sessionId) set({ sessionId, running: false, result, error });
}
