/**
 * Which settings an update really reset, and which of those can still be put back.
 *
 * Comparing the copy from before the update with what the earbuds report today is not enough:
 * a week later the owner has changed things, and Studio would call their own choice a reset.
 * So the first report after the update is kept too. Only what differed then, and has not been
 * touched since, is offered.
 */
import {
  settingsResetReport,
  type SettingsResetReport,
} from "../lib/postFlashSettings";
import {
  backupSettingsFromCurrent,
  type SettingsBackupSettings,
  type SettingsBackupSnapshot,
} from "../lib/settingsBackup";
import type { DeviceInfo, YfySettings } from "../lib/yfy";
import { readStore, writeStore } from "../util";

const KEY = "studio.settingsAfterUpdate";

/** What the earbuds go by. */
export interface NameNow {
  /** The Bluetooth name, the one Studio shows. */
  name: string | null;
  /**
   * The update put back some of the places a name is kept in, and left this one alone (S505, #65):
   * a phone sees the other. Kept apart from `name`, or a new name could not be told from the old one.
   */
  half?: boolean;
}

/** What the earbuds reported the first time they were connected after an update. */
export interface FirstLook extends NameNow {
  /** The backup it belongs to. */
  id: string;
  settings: SettingsBackupSettings;
}

let memory: FirstLook | null = null;

/** The first look for this backup. Takes it when there is none yet. */
export function firstLook(id: string, current: YfySettings, now: NameNow): FirstLook {
  if (memory?.id !== id) memory = parseLook(readStore(KEY));
  if (memory?.id !== id) {
    memory = { id, ...now, settings: backupSettingsFromCurrent(current) };
    writeStore(KEY, JSON.stringify(memory));
  }
  return memory;
}

function parseLook(raw: string | null): FirstLook | null {
  try {
    const v = JSON.parse(raw || "null") as FirstLook | null;
    return typeof v?.id === "string" && typeof v.settings === "object" && v.settings !== null ? v : null;
  } catch {
    return null;
  }
}

/** The name the earbuds go by now. It is not `half` when the names differed before the update already. */
export const nameAfterUpdate = (
  before: SettingsBackupSnapshot,
  info: Pick<DeviceInfo, "bluetoothName" | "nameMismatch">,
): NameNow => ({ name: info.bluetoothName, half: Boolean(info.nameMismatch && !before.device.namesDiffer) });

export interface SettingsOffer extends SettingsResetReport {
  /** Only the values this offer is about: nothing else is written back. */
  snapshot: SettingsBackupSnapshot;
}

export function settingsOffer(
  before: SettingsBackupSnapshot,
  look: FirstLook,
  current: YfySettings,
  { name, half = false }: NameNow,
): SettingsOffer {
  const now = backupSettingsFromCurrent(current);
  const untouched = <K extends keyof SettingsBackupSettings>(k: K) =>
    look.settings[k] !== before.settings[k] && look.settings[k] === now[k];
  const settings = Object.fromEntries(
    Object.entries(before.settings).filter(
      ([k, v]) => v !== undefined && untouched(k as keyof SettingsBackupSettings),
    ),
  ) as SettingsBackupSettings;
  // Of the saved sounds only those the update removed: one the owner has replaced since is
  // theirs. The one that was on has to be there to be chosen again.
  const { customPeqSlots, lostSlots } = before;
  const wanted = settings.eqPresetIndex === undefined ? undefined : before.activeSlot;
  const snapshot = {
    ...before,
    settings,
    customPeqSlots: lostSlots
      ? customPeqSlots?.filter(({ slot }) => lostSlots.includes(slot) || slot === wanted)
      : customPeqSlots,
  };
  const report = settingsResetReport(snapshot, current, half ? null : name);
  return {
    ...report,
    name: look.name === name && Boolean(look.half) === half ? report.name : null,
    snapshot,
  };
}
