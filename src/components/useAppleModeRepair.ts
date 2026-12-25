import { identityCheckStarted } from "../identityCheckStore";
import { useI18n } from "../i18n";
import {
  IdentityCheckStoppedError,
  appleModeSpread,
  enableAppleMode,
  undoAppleMode,
  type IphoneIdentityResult,
} from "../lib/iphoneIdentity";
import { textOf } from "../lib/say";
import { useSession, type YfySession } from "../session";
import { createStore } from "../sound/store";

/**
 * - `half`: it was off for both, the change went out, and the two are not known to be the same
 *   again. Not `sure` when it may be on for both, or for none, because one could not be read.
 * - `unconfirmed`: one earbud had it on all along, and the other could not be read afterwards.
 * - `failed`: it was not switched on, and no earbud was changed.
 */
export type AppleModeOutcome =
  | { kind: "on" }
  | { kind: "undone" }
  | { kind: "half"; sure: boolean; sentBoth: boolean; reason: string }
  | { kind: "unconfirmed" }
  | { kind: "failed"; reason: string };

type Half = Extract<AppleModeOutcome, { kind: "half" }>;

interface Repair {
  /** Undo must never reach another pair than the one that was changed. */
  sessionId: number;
  running: "on" | "undo" | null;
  outcome: AppleModeOutcome | null;
}

/** Outlives the page: whoever looks around with one earbud changed still finds Undo on coming back. */
const repair = createStore<Repair | null>(() => null);

/** An earbud that says nothing is still off when the change was never sent to it. */
function halfAfter(result: IphoneIdentityResult, sentBoth: boolean, reason = ""): Half {
  const sure = appleModeSpread(result) === "one" || (!sentBoth && result.connected.mode === 1);
  return { kind: "half", sure, sentBoth, reason };
}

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
  const half = (): Half | null => {
    const now = mine(repair.get()).outcome;
    return now?.kind === "half" ? now : null;
  };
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
      const reason = textOf(t, e);
      if (!(e instanceof IdentityCheckStoppedError)) end = { ...(half() ?? { kind: "failed" }), reason };
    } finally {
      finished();
      // Other earbuds may be connected by now, with a change of their own.
      if (repair.get()?.sessionId === session.id) repair.set({ sessionId: session.id, running: null, outcome: end });
    }
  };

  const switchOn = () =>
    change("on", async () => {
      const { before, after, verified, failure, ...sent } = await enableAppleMode(session.race, input, {
        shouldStop: isFotaLocked,
      });
      onChecked(session.id, after);
      if (verified) return { kind: "on" };
      const spread = appleModeSpread(after);
      // An earbud that had it on before is not Studio's to switch off.
      const wasOnForOne = !half() && appleModeSpread(before) === "one";
      if (wasOnForOne && spread === "unknown") return { kind: "unconfirmed" };
      if (wasOnForOne || spread === "none") return { kind: "failed", reason: t("identity.repair.notTaken") };
      const sentBoth = half() !== null || (sent.sentConnected && sent.sentPartner);
      return halfAfter(after, sentBoth, failure && spread === "unknown" ? textOf(t, failure) : "");
    });

  const undo = () =>
    change("undo", async () => {
      const sentBoth = half()?.sentBoth ?? true;
      const { after, undone } = await undoAppleMode(session.race, input, { shouldStop: isFotaLocked, sentBoth });
      onChecked(session.id, after);
      return undone ? { kind: "undone" } : halfAfter(after, sentBoth, t("identity.repair.undoFailed"));
    });

  /** A new check makes the old outcome stale. Undo stays until both earbuds were seen to be the same. */
  const forget = (result: IphoneIdentityResult | null) => {
    const open = half();
    let left: AppleModeOutcome | null = null;
    if (open) {
      if (!result) return;
      const spread = appleModeSpread(result);
      if (spread === "one" || spread === "unknown") left = halfAfter(result, open.sentBoth);
    }
    repair.set({ ...mine(repair.get()), outcome: left });
  };

  return { running, outcome, switchOn, undo, forget };
}
