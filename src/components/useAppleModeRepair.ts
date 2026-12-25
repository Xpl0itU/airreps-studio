import { useState } from "react";
import { identityCheckStarted } from "../identityCheckStore";
import { useI18n } from "../i18n";
import {
  IdentityCheckStoppedError,
  enableAppleMode,
  isAppleModeHalfOn,
  undoAppleMode,
  type IphoneIdentityResult,
} from "../lib/iphoneIdentity";
import { textOf } from "../lib/say";
import { useSession, type YfySession } from "../session";

/**
 * - `half`: it is on for one earbud only, and it was off for both before.
 * - `failed`: it was not switched on, and no earbud was changed that can't stay as it is.
 */
export type AppleModeOutcome =
  | { kind: "on" }
  | { kind: "undone" }
  | { kind: "half"; reason: string }
  | { kind: "failed"; reason: string };

/** Switches Apple mode on for both earbuds, and back off when only one of them took it. */
export function useAppleModeRepair({
  session,
  project,
  partnerFirmwareVersion,
  onChecked,
}: {
  session: YfySession;
  project: string | null;
  partnerFirmwareVersion?: string | null;
  /** Gets what was read after the change. */
  onChecked: (sessionId: number, result: IphoneIdentityResult) => void;
}) {
  const { isFotaLocked } = useSession();
  const { t } = useI18n();
  const [running, setRunning] = useState<"on" | "undo" | null>(null);
  const [ended, setEnded] = useState<{ sessionId: number; outcome: AppleModeOutcome } | null>(null);
  // An outcome belongs to the earbuds it was about: Undo must never reach another pair.
  const outcome = ended?.sessionId === session.id ? ended.outcome : null;
  const half = outcome?.kind === "half";
  const input = { project, firmwareVersion: session.info.firmwareVersion, partnerFirmwareVersion };

  const change = async (what: "on" | "undo", steps: () => Promise<AppleModeOutcome>) => {
    if (running || isFotaLocked()) return;
    const end = (next: AppleModeOutcome) => setEnded({ sessionId: session.id, outcome: next });
    setRunning(what);
    // In the same counter as the check, so no firmware update can start meanwhile.
    const finished = identityCheckStarted();
    try {
      end(await steps());
    } catch (e) {
      if (e instanceof IdentityCheckStoppedError) return;
      end({ kind: half ? "half" : "failed", reason: textOf(t, e) });
    } finally {
      finished();
      setRunning(null);
    }
  };

  const switchOn = () =>
    change("on", async () => {
      const { before, after, verified, failure } = await enableAppleMode(session.race, input, {
        shouldStop: isFotaLocked,
      });
      onChecked(session.id, after);
      if (verified) return { kind: "on" };
      const changedOne = isAppleModeHalfOn(after) && (half || !isAppleModeHalfOn(before));
      return { kind: changedOne ? "half" : "failed", reason: failure ? textOf(t, failure) : "" };
    });

  const undo = () =>
    change("undo", async () => {
      const { after, undone } = await undoAppleMode(session.race, input, { shouldStop: isFotaLocked });
      onChecked(session.id, after);
      return undone ? { kind: "undone" } : { kind: "half", reason: t("identity.repair.undoFailed") };
    });

  /** A new check makes the old outcome stale, except that Undo stays while only one earbud is on. */
  const forget = (result: IphoneIdentityResult | null) => {
    if (!half || (result && !isAppleModeHalfOn(result))) setEnded(null);
    else if (result) setEnded({ sessionId: session.id, outcome: { kind: "half", reason: "" } });
  };

  return { running, outcome, switchOn, undo, forget };
}
