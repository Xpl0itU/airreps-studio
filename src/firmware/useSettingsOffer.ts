import { useEffect, useMemo, useRef, useState } from "react";
import { restoreToast } from "../components/RestoreProblems";
import { useI18n, type MessageKey } from "../i18n";
import {
  announceSettingsOffer,
  clearPreFlashSettings,
  hasResetSettings,
  loadPreFlashSettings,
  preFlashSettingsMatch,
  SETTINGS_OFFER_CHANGED,
  settlePreFlashSettings,
  type ResetGroup,
} from "../lib/postFlashSettings";
import {
  restoreYfySettingsBackup,
  type RestoreBackupResult,
  type RestoreItem,
  type SettingsBackupSnapshot,
} from "../lib/settingsBackup";
import { asYfy, useSession, type Session } from "../session";
import { currentRun, useFlashRun } from "./run";
import { firstLook, nameAfterUpdate, settingsOffer, type SettingsOffer } from "./settingsOffer";

export const GROUP_LABEL: Record<ResetGroup, MessageKey> = {
  heySiri: "postFlashRestore.group.heySiri",
  inEarDetection: "postFlashRestore.group.inEarDetection",
  popup: "postFlashRestore.group.popup",
  gestures: "postFlashRestore.group.gestures",
  noiseControl: "postFlashRestore.group.noiseControl",
  eq: "postFlashRestore.group.eq",
  savedSounds: "postFlashRestore.group.savedSounds",
  gameMode: "postFlashRestore.group.gameMode",
  windNoise: "postFlashRestore.group.windNoise",
  pressFeel: "postFlashRestore.group.pressFeel",
  spatial: "postFlashRestore.group.spatial",
  caseChime: "postFlashRestore.group.caseChime",
  endCall: "postFlashRestore.group.endCall",
  touchWhileWorn: "postFlashRestore.group.touchWhileWorn",
  inEarSensitivity: "postFlashRestore.group.inEarSensitivity",
  leftRightAdapt: "postFlashRestore.group.leftRightAdapt",
  conversationAwareness: "postFlashRestore.group.conversationAwareness",
  headGestures: "postFlashRestore.group.headGestures",
  multipoint: "postFlashRestore.group.multipoint",
};

/** The copy to offer, and how to drop it once it is used or declined. */
interface Copy {
  id: string;
  before: SettingsBackupSnapshot;
  drop: () => void;
  /** After a restore: drops the copy, unless a part of it is still only there. */
  settle: (result: RestoreBackupResult) => void;
}

/** The demo is never written to storage, so its copy lives as long as the update on screen. */
const declinedRuns = new Set<number>();

function demoCopy(session: Session): Copy | null {
  const run = currentRun();
  const before = run?.result?.settings.snapshot;
  if (!run || !before || session.kind !== "demo" || run.after?.sessionId !== session.id) return null;
  if (declinedRuns.has(run.id)) return null;
  const drop = () => void declinedRuns.add(run.id);
  return { id: `demo-${run.startedAt}`, before, drop, settle: drop };
}

/** The stored copy, only while it still belongs to this connection. */
function storedCopy(session: Session): Copy | null {
  if (session.chipset !== "yfy" || session.kind === "demo") return null;
  const saved = loadPreFlashSettings();
  if (!saved || !preFlashSettingsMatch(saved, session.info, session.id)) return null;
  return {
    id: saved.id,
    before: saved.snapshot,
    drop: () => clearPreFlashSettings(saved),
    settle: (result) => settlePreFlashSettings(saved, result),
  };
}

const copyFor = (session: Session | null): Copy | null =>
  session?.chipset === "yfy" ? (demoCopy(session) ?? storedCopy(session)) : null;

export interface OpenSettingsOffer extends SettingsOffer {
  restoring: boolean;
  /** What came back and what did not, or null when nothing was written. */
  restore: () => Promise<RestoreItem[] | null>;
  keepDefaults: () => void;
}

/**
 * What the last update reset on the connected earbuds, with one button to put it back.
 * Null when there is nothing to offer. Nothing is written until the owner asks for it.
 */
export function useSettingsOffer(): OpenSettingsOffer | null {
  const { session, act, pending, setSettings, patchInfo, toast, fotaLock } = useSession();
  const { t } = useI18n();
  const [version, setVersion] = useState(0);
  // The demo's copy appears with the update that just ended.
  const runPhase = useFlashRun()?.phase;
  const yfy = session?.chipset === "yfy" ? session : null;
  // The connection as it is now, not as of this render: a restore must not report into
  // a session that replaced the one it ran on.
  const sessionRef = useRef<Session | null>(session);
  sessionRef.current = session;

  // Another tab (storage event) or another offer in this one can save, replace or clear
  // the backup: read it again whenever that happens.
  useEffect(() => {
    const refresh = () => setVersion((v) => v + 1);
    window.addEventListener("storage", refresh);
    window.addEventListener(SETTINGS_OFFER_CHANGED, refresh);
    return () => {
      window.removeEventListener("storage", refresh);
      window.removeEventListener(SETTINGS_OFFER_CHANGED, refresh);
    };
  }, []);

  const copy = useMemo(
    () => copyFor(yfy),
    // Read again for every new connection, after an update and when the store changes.
    // eslint-disable-next-line react-hooks/exhaustive-deps
    [yfy?.id, fotaLock, version, runPhase],
  );
  const name = yfy && copy ? nameAfterUpdate(copy.before, yfy.info) : null;
  const offer =
    yfy && copy && name && !fotaLock
      ? settingsOffer(copy.before, firstLook(copy.id, yfy.settings, name), yfy.settings, name)
      : null;
  const resetNothing = copy !== null && offer !== null && !hasResetSettings(offer);
  // The earbuds are asked right after they are back which saved sounds are gone.
  const askingForSounds = Boolean(copy?.before.customPeqSlots && !copy.before.lostSlots);
  useEffect(() => {
    // The update left everything as it was, or the owner has set it all again by now.
    if (resetNothing && !askingForSounds) copy?.drop();
  }, [resetNothing, askingForSounds, copy]);

  if (!yfy || !copy || !offer || resetNothing) return null;

  const shownSessionId = yfy.id;
  /** The copy, only if it is still the one this offer shows and still belongs to `s`. */
  const stillOffered = (s: Session | null): Copy | null => {
    if (s?.id !== shownSessionId) return null;
    const current = copyFor(s);
    return current?.id === copy.id ? current : null;
  };
  const offerChanged = () => {
    toast({ tone: "info", title: t("postFlashRestore.offerChanged") });
    announceSettingsOffer();
  };

  const keepDefaults = () => {
    const current = stillOffered(sessionRef.current);
    if (!current) {
      offerChanged();
      return;
    }
    current.drop();
    announceSettingsOffer();
  };

  const restore = async () => {
    if (!stillOffered(sessionRef.current)) {
      offerChanged();
      return null;
    }
    const res = await act(
      "postFlashRestore",
      (s) => {
        // Checked again on the connection that will be written to, right before writing.
        if (!stillOffered(s)) throw new Error(t("postFlashRestore.offerChanged"));
        const y = asYfy(s);
        return restoreYfySettingsBackup(offer.snapshot, y.yfy, y.race, y.peq, {
          restoreBluetoothName: offer.name !== null,
        });
      },
      { errorTitle: t("postFlashRestore.restoreFailed") },
    );
    if (!res || sessionRef.current?.id !== shownSessionId) return null;
    setSettings(res.settings);
    if (res.bluetoothNameRestored) {
      patchInfo({ bluetoothName: res.bluetoothNameRestored, nameMismatch: false });
    }
    toast(restoreToast(t, res.items));
    // Only the copy that was restored, never one saved since.
    copy.settle(res);
    announceSettingsOffer();
    return res.items;
  };

  return {
    ...offer,
    restoring: Boolean(pending.postFlashRestore || pending.backupRestore),
    restore,
    keepDefaults,
  };
}
