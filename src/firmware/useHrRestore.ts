import { useEffect, useMemo, useState } from "react";
import { useI18n } from "../i18n";
import {
  clearHrOtaRecovery,
  loadHrOtaRecovery,
  notThisHrPair,
  restoreHrOtaRecovery,
  type HrOtaRecoverySnapshot,
} from "../lib/hrRecovery";
import { announceSettingsOffer, SETTINGS_OFFER_CHANGED } from "../lib/postFlashSettings";
import { textOf } from "../lib/say";
import type { RestoreItem } from "../lib/settingsBackup";
import { useSession } from "../session";

/** What an update can reset on HR earbuds. */
export type HrResetItem = "name" | "serials" | "icon" | "eq";

/** `saved` holds only what the update reset: an empty value means that this one stayed. */
export function hrResetItems(saved: HrOtaRecoverySnapshot): HrResetItem[] {
  const items: HrResetItem[] = [];
  if (saved.btName) items.push("name");
  if (saved.serial || saved.serialLeft || saved.serialRight) items.push("serials");
  if (saved.iconId !== null) items.push("icon");
  if (saved.eqEnable !== null) items.push("eq");
  return items;
}

/** The copy the owner said is from the connected earbuds, by the time it was saved. */
let confirmed: number | null = null;

/**
 * Name, serial numbers, case icon and EQ switch from before the last update of this pair.
 * The page and the receipt show the same offer, so both hear when it changes.
 */
export function useHrRestore() {
  const { session, fotaLock, patchHrInfo, patchHrSettings, toast } = useSession();
  const { t } = useI18n();
  const hr = session?.chipset === "hr" ? session : null;
  const [restoring, setRestoring] = useState(false);
  const [version, setVersion] = useState(0);
  useEffect(() => {
    const again = () => setVersion((v) => v + 1);
    window.addEventListener(SETTINGS_OFFER_CHANGED, again);
    return () => window.removeEventListener(SETTINGS_OFFER_CHANGED, again);
  }, []);

  const recovery = useMemo(
    () => (hr && !fotaLock ? loadHrOtaRecovery(hr) : null),
    // Read again when the offer changes.
    // eslint-disable-next-line react-hooks/exhaustive-deps
    [hr, fotaLock, version],
  );
  if (!hr || !recovery) return null;
  const { snapshot: saved, was } = recovery;

  const keepDefaults = () => {
    clearHrOtaRecovery(saved);
    announceSettingsOffer();
  };

  const restore = async (): Promise<RestoreItem[] | null> => {
    if (restoring) return null;
    setRestoring(true);
    try {
      await restoreHrOtaRecovery(hr.hr, saved);
      patchHrInfo({
        ...(saved.btName ? { bluetoothName: saved.btName } : {}),
        ...(saved.serial ? { serial: saved.serial } : {}),
        ...(saved.serialLeft ? { serialLeft: saved.serialLeft } : {}),
        ...(saved.serialRight ? { serialRight: saved.serialRight } : {}),
      });
      patchHrSettings({
        ...(saved.iconId !== null ? { iconId: saved.iconId } : {}),
        ...(saved.eqEnable !== null ? { eqEnable: saved.eqEnable } : {}),
      });
      keepDefaults();
      toast({ tone: "success", title: t("postFlashRestore.restoreDone") });
      return [];
    } catch (e) {
      toast({ tone: "error", title: t("postFlashRestore.restoreFailed"), body: textOf(t, e) });
      return null;
    } finally {
      setRestoring(false);
    }
  };

  return {
    /** False until the owner has said that `was` is this pair: nothing else can tell. */
    samePair: recovery.samePair || confirmed === saved.savedAt,
    was,
    fromV1: recovery.fromV1,
    answer: (same: boolean) => {
      if (same) confirmed = saved.savedAt;
      else notThisHrPair(hr, saved);
      announceSettingsOffer();
    },
    items: hrResetItems(saved),
    name: saved.btName || null,
    restoring,
    restore,
    keepDefaults,
  };
}
