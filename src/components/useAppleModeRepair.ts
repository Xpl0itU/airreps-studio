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
import { createStore } from "../sound/store";

/**
 * - `half`: it is on for one earbud only, and it was off for both before.
 * - `failed`: it was not switched on, and no earbud was changed that can't stay as it is.
 */
export type AppleModeOutcome =
  | { kind: "on" }
  | { kind: "undone" }
  | { kind: "half"; reason: string }
  | { kind: "failed"; reason: string };

interface Repair {
  /** Undo must never reach another pair than the one that was changed. */
  sessionId: number;
  running: "on" | "undo" | null;
  outcome: AppleModeOutcome | null;
}

/** Outlives the page: whoever looks around with one earbud changed still finds Undo on coming back. */
const repair = createStore<Repair | null>(() => null);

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
  const mine = (all: Repair | null): Repair =>
    all?.sessionId === session.id ? all : { sessionId: session.id, running: null, outcome: null };
  const { running, outcome } = mine(repair.use());
  const isHalf = () => mine(repair.get()).outcome?.kind === "half";
  const input = { project, firmwareVersion: session.info.firmwareVersion, partnerFirmwareVersion };

  const change = async (what: "on" | "undo", steps: () => Promise<AppleModeOutcome>) => {
    const before = mine(repair.get());
    if (before.running || isFotaLocked()) return;
    let { outcome: end } = before;
    repair.set({ ...before, running: what });
    // In the same counter as the check, so no firmware update can start meanwhile.
    const finished = identityCheckStarted();
    try {
      end = await steps();
    } catch (e) {
      if (!(e instanceof IdentityCheckStoppedError)) end = { kind: isHalf() ? "half" : "failed", reason: textOf(t, e) };
    } finally {
      finished();
      // Other earbuds may be connected by now, with a change of their own.
      if (repair.get()?.sessionId === session.id) repair.set({ sessionId: session.id, running: null, outcome: end });
    }
  };

  const switchOn = () =>
    change("on", async () => {
      const { before, after, verified, failure } = await enableAppleMode(session.race, input, {
        shouldStop: isFotaLocked,
      });
      onChecked(session.id, after);
      if (verified) return { kind: "on" };
      const changedOne = isAppleModeHalfOn(after) && (isHalf() || !isAppleModeHalfOn(before));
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
    const now = mine(repair.get());
    if (!isHalf() || (result && !isAppleModeHalfOn(result))) repair.set({ ...now, outcome: null });
    else if (result) repair.set({ ...now, outcome: { kind: "half", reason: "" } });
  };

  return { running, outcome, switchOn, undo, forget };
}
