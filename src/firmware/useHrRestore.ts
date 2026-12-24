import { useEffect, useState } from "react";
import { useI18n } from "../i18n";
import type { HrDeviceInfo, HrSettings } from "../lib/hr";
import {
  clearHrOtaRecovery,
  loadHrOtaRecovery,
  restoreHrOtaRecovery,
  type HrOtaRecoverySnapshot,
} from "../lib/hrFota";
import { textOf } from "../lib/say";
import { useSession } from "../session";

/** What an update can reset on HR earbuds. */
export type HrResetItem = "name" | "serials" | "icon" | "eq";

/** Which of the saved values the earbuds no longer report. An empty saved value says nothing. */
export function hrResetItems(
  saved: HrOtaRecoverySnapshot,
  info: Pick<HrDeviceInfo, "bluetoothName" | "serial" | "serialLeft" | "serialRight">,
  settings: Pick<HrSettings, "iconId" | "eqEnable">,
): HrResetItem[] {
  const changed = (before: string, now: string | null) => before !== "" && before !== (now ?? "");
  const items: HrResetItem[] = [];
  if (changed(saved.btName, info.bluetoothName)) items.push("name");
  if (
    changed(saved.serial, info.serial) ||
    changed(saved.serialLeft, info.serialLeft) ||
    changed(saved.serialRight, info.serialRight)
  ) {
    items.push("serials");
  }
  if (saved.iconId !== null && saved.iconId !== settings.iconId) items.push("icon");
  if (saved.eqEnable !== null && saved.eqEnable !== settings.eqEnable) items.push("eq");
  return items;
}

/** Name, serial numbers, case icon and EQ switch, saved right before the last HR update. */
export function useHrRestore() {
  const { session, fotaLock, patchHrInfo, patchHrSettings, toast } = useSession();
  const { t } = useI18n();
  const hr = session?.chipset === "hr" && session.kind !== "demo" ? session : null;
  const [saved, setSaved] = useState<HrOtaRecoverySnapshot | null>(null);
  const [restoring, setRestoring] = useState(false);
  // The connection that saved it still reports the old values. Only a later one can differ.
  const [savedOn, setSavedOn] = useState<number | null>(null);
  const sessionId = hr?.id ?? null;
  useEffect(() => {
    if (fotaLock) setSavedOn(sessionId);
    else setSaved(sessionId === null ? null : loadHrOtaRecovery());
  }, [sessionId, fotaLock]);

  const items =
    hr && saved && !fotaLock && savedOn !== hr.id ? hrResetItems(saved, hr.info, hr.settings) : [];
  if (!hr || !saved || items.length === 0) return null;

  const drop = () => {
    clearHrOtaRecovery();
    setSaved(null);
  };

  const restore = async () => {
    if (restoring) return;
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
      drop();
      toast({ tone: "success", title: t("postFlashRestore.restoreDone") });
    } catch (e) {
      toast({ tone: "error", title: t("postFlashRestore.restoreFailed"), body: textOf(t, e) });
    } finally {
      setRestoring(false);
    }
  };

  return { items, name: saved.btName, restoring, restore, keepDefaults: drop };
}
