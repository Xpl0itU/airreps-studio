/**
 * Keeps the earbuds' settings across a firmware update.
 *
 * A YFY firmware update rewrites the settings area of NVDM from the package's template,
 * so everything stored there returns to its default: the name, the sounds the owner saved,
 * and settings such as Hey Siri (FlyCC's "Voice Control", setting 2, NVKEY 0xFB09, default
 * off), gestures and noise control. Studio saves a settings backup right before an update
 * and, the next time the same earbuds connect, names what the update reset and offers to
 * restore it. The backup stays in this browser only.
 */

import type { DeviceInfo, YfySettings } from "./yfy";
import type { PeqController } from "./peq";
import type { RaceClient } from "./race";
import {
  backupDevice,
  backupSettingsFromCurrent,
  parseSettingsBackup,
  readSavedSounds,
  readUsedSlots,
  type RestoreBackupResult,
  SETTINGS_BACKUP_FORMAT,
  type SettingsBackupSettings,
  type SettingsBackupSnapshot,
} from "./settingsBackup";
import { FlashError } from "./flashText";
import { isFactoryName, projectOf, usableSerial } from "./identityGuard";
import { SETTINGS_KEY } from "./updateRecords";

/** An offer older than this belongs to a long-forgotten update. */
const MAX_AGE_MS = 14 * 24 * 3600 * 1000;

export interface PreFlashSettings {
  savedAt: number;
  /** Serial and model the earbuds reported when the backup was taken. */
  serial: string;
  project: string;
  id: string;
  modelNumber: string | null;
  snapshot: SettingsBackupSnapshot;
}

/**
 * What a user sees for each group of settings. Several stored values make up one control
 * (left and right gestures, the ANC mode and its filter), and the list names controls.
 */
export const RESET_GROUPS = [
  "heySiri",
  "inEarDetection",
  "popup",
  "gestures",
  "noiseControl",
  "eq",
  "savedSounds",
  "gameMode",
  "windNoise",
  "pressFeel",
  "spatial",
  "caseChime",
  "endCall",
  "touchWhileWorn",
  "inEarSensitivity",
  "leftRightAdapt",
  "conversationAwareness",
  "headGestures",
  "multipoint",
] as const;
export type ResetGroup = (typeof RESET_GROUPS)[number];

const GROUP_OF: Record<keyof SettingsBackupSettings, ResetGroup> = {
  heySiri: "heySiri",
  inEarDetection: "inEarDetection",
  popupEnabled: "popup",
  doubleTapL: "gestures",
  doubleTapR: "gestures",
  pressL: "gestures",
  pressR: "gestures",
  tripleTapL: "gestures",
  tripleTapR: "gestures",
  fiveTapL: "gestures",
  fiveTapR: "gestures",
  ancMode: "noiseControl",
  ancFilter: "noiseControl",
  adaptiveAnc: "noiseControl",
  vividTransparency: "noiseControl",
  eqPresetIndex: "eq",
  gameMode: "gameMode",
  windNoiseReduction: "windNoise",
  windSensitivity: "windNoise",
  pressSensitivityL: "pressFeel",
  pressSensitivityR: "pressFeel",
  pressSpeed: "pressFeel",
  holdDuration: "pressFeel",
  headTracking: "spatial",
  caseChime: "caseChime",
  endCall: "endCall",
  touchWhileWorn: "touchWhileWorn",
  inEarSensitivityL: "inEarSensitivity",
  inEarSensitivityR: "inEarSensitivity",
  leftRightAdapt: "leftRightAdapt",
  conversationAwareness: "conversationAwareness",
  headGestures: "headGestures",
  headGestureAcceptShake: "headGestures",
  empEnabled: "multipoint",
  empMode: "multipoint",
};

export interface SettingsResetReport {
  /** Controls whose saved value differs from what the earbuds report now. */
  reset: ResetGroup[];
  /** Controls that were saved but the connected firmware does not offer: never written. */
  unsupported: ResetGroup[];
  /** The saved name, when the earbuds now report a different one. */
  name: string | null;
  /** Hey Siri / Voice Control was on before the update and is off now. */
  heySiriTurnedOff: boolean;
}

const byGroupOrder = (a: ResetGroup, b: ResetGroup) =>
  RESET_GROUPS.indexOf(a) - RESET_GROUPS.indexOf(b);

/** Compare a saved backup with the settings the earbuds report now. Pure. */
export function settingsResetReport(
  saved: SettingsBackupSnapshot,
  current: YfySettings,
  currentName: string | null,
): SettingsResetReport {
  const now = backupSettingsFromCurrent(current);
  const reset = new Set<ResetGroup>();
  const unsupported = new Set<ResetGroup>();
  for (const key of Object.keys(saved.settings) as Array<keyof SettingsBackupSettings>) {
    const before = saved.settings[key];
    if (before === undefined) continue;
    const group = GROUP_OF[key];
    if (!group) continue;
    const after = now[key];
    if (after === undefined) unsupported.add(group);
    else if (after !== before) reset.add(group);
  }
  // Saved sounds can be gone while the sound that is on stays the same. As long as nobody
  // asked the earbuds which ones, only their number can tell.
  const { customPeqSlots, soundCount, lostSlots } = saved;
  const fewer = customPeqSlots && soundCount !== undefined && current.eqPresetCount < soundCount;
  if (lostSlots ? lostSlots.length > 0 : fewer) reset.add("savedSounds");
  // A control counts as unsupported only when none of its values can be written.
  for (const g of reset) unsupported.delete(g);
  const savedName = saved.device.bluetoothName;
  const name =
    savedName && !isFactoryName(savedName) && savedName !== (currentName ?? "").trim()
      ? savedName
      : null;
  return {
    reset: [...reset].sort(byGroupOrder),
    unsupported: [...unsupported].sort(byGroupOrder),
    name,
    heySiriTurnedOff: saved.settings.heySiri === true && now.heySiri === false,
  };
}

/** True when the report has anything to restore. */
export function hasResetSettings(report: SettingsResetReport): boolean {
  return report.reset.length > 0 || report.name !== null;
}

type Identity = Pick<DeviceInfo, "serial" | "modelNumber" | "firmwareVersion" | "fotaCompany">;

// Session counters restart on page load. Only suppress the originating connection
// in the page which captured it, never a new page whose counter also starts at 1.
let origin: { id: string; session: number } | null = null;

/** Longest wait for all of it. The owner has pressed the button and is watching. */
const CAPTURE_BUDGET_MS = 5000;

/**
 * What an update resets: the controls as this session last read them, and the saved sounds,
 * which are read now. Call it before the update starts. It only reads, and earbuds that stay
 * silent do not stop it: sounds that do not answer in time are missing from the backup, and
 * the restore says so. It rejects only when `signal` aborts, and then at once.
 *
 * Chime volume and the other expert settings stay in manual backups. After the update Studio
 * could not tell a value that was reset from one the owner has chosen since.
 */
export async function capturePreFlashSettings(
  session: { race: RaceClient; peq: PeqController; info: DeviceInfo; settings: YfySettings },
  signal?: AbortSignal,
): Promise<SettingsBackupSnapshot> {
  const { race, peq, info, settings } = session;
  const deadline = Date.now() + CAPTURE_BUDGET_MS;
  const capture = async (): Promise<SettingsBackupSnapshot> => {
    const chipFamily = await peq.resolveChipFamily();
    return {
      format: SETTINGS_BACKUP_FORMAT,
      version: 1,
      createdAt: new Date().toISOString(),
      device: backupDevice(info, chipFamily),
      settings: backupSettingsFromCurrent(settings),
      ...(await readSavedSounds(race, chipFamily, settings, deadline, signal)),
      beforeUpdate: true,
    };
  };
  const cancelled = new Promise<never>((_, reject) => {
    const stop = () => reject(new FlashError("flash.cancelledEarly"));
    if (signal?.aborted) stop();
    else signal?.addEventListener("abort", stop, { once: true });
  });
  return Promise.race([cancelled, capture()]);
}

function write(record: PreFlashSettings): void {
  localStorage.setItem(SETTINGS_KEY, JSON.stringify(record));
}

/** Stores what `capturePreFlashSettings` read, right before the install command. */
export function savePreFlashSettings(
  snapshot: SettingsBackupSnapshot,
  info: Identity,
  now = Date.now(),
  sessionId?: number,
): boolean {
  const project = projectOf(info);
  if (!project || !usableSerial(info.serial)) return false;
  try {
    const id = crypto.randomUUID();
    write({
      id, savedAt: now, serial: info.serial, project,
      modelNumber: info.modelNumber,
      snapshot: parseSettingsBackup(JSON.stringify(snapshot)),
    });
    origin = sessionId === undefined ? null : { id, session: sessionId };
    return true;
  } catch {
    return false;
  }
}

export function loadPreFlashSettings(now = Date.now()): PreFlashSettings | null {
  try {
    const raw = localStorage.getItem(SETTINGS_KEY);
    if (!raw) return null;
    const v = JSON.parse(raw) as Partial<PreFlashSettings>;
    if (typeof v.savedAt !== "number" || !Number.isSafeInteger(v.savedAt) ||
        now - v.savedAt > MAX_AGE_MS || now < v.savedAt) {
      if (localStorage.getItem(SETTINGS_KEY) === raw) localStorage.removeItem(SETTINGS_KEY);
      return null;
    }
    if (!usableSerial(v.serial) || typeof v.id !== "string" || !v.id ||
        typeof v.project !== "string" || !v.project) return null;
    const snapshot = parseSettingsBackup(JSON.stringify(v.snapshot));
    if (snapshot.dsp || snapshot.device.modelNumber !== v.modelNumber) return null;
    const versionProject = projectOf(snapshot.device);
    if (versionProject && versionProject !== v.project) return null;
    return {
      id: v.id, savedAt: v.savedAt, serial: v.serial, project: v.project,
      modelNumber: snapshot.device.modelNumber, snapshot,
    };
  } catch {
    return null;
  }
}

export function clearPreFlashSettings(saved: PreFlashSettings): void {
  try {
    const raw = localStorage.getItem(SETTINGS_KEY);
    if (raw && JSON.parse(raw)?.id === saved.id) localStorage.removeItem(SETTINGS_KEY);
  } catch {
    // Browser storage may be unavailable.
  }
}

/** A model alone cannot identify a pair. When identifiers change or cannot
 * be confirmed, leave the manual backup workflow available instead. */
export function preFlashSettingsMatch(
  saved: PreFlashSettings,
  info: Identity,
  sessionId?: number,
): boolean {
  if (origin?.id === saved.id && origin.session === sessionId) return false;
  return usableSerial(info.serial) && saved.serial === info.serial &&
    saved.project === projectOf(info) && saved.modelNumber === info.modelNumber;
}

/** Same-window signal that the stored backup changed: storage events only reach other tabs. */
export const SETTINGS_OFFER_CHANGED = "studio:pre-flash-settings-changed";
export const announceSettingsOffer = (): void => {
  // Not there in unit tests.
  globalThis.dispatchEvent?.(new Event(SETTINGS_OFFER_CHANGED));
};

/** Which sounds of the backup are missing. Dropped when the backup was replaced meanwhile. */
function noteLostSlots(saved: PreFlashSettings, lostSlots: PreFlashSettings["snapshot"]["lostSlots"]): void {
  if (loadPreFlashSettings()?.id !== saved.id) return;
  try {
    write({ ...saved, snapshot: { ...saved.snapshot, lostSlots } });
  } catch {
    // Browser storage may be full or unavailable.
  }
  announceSettingsOffer();
}

/**
 * Asks the earbuds once, on a connection after the update, which of the saved sounds it
 * removed. Their number does not tell: the new firmware can bring more sounds of its own.
 */
export async function findLostSounds(session: { id: number; race: RaceClient; info: Identity }): Promise<void> {
  const saved = loadPreFlashSettings();
  if (!saved || !preFlashSettingsMatch(saved, session.info, session.id)) return;
  const { customPeqSlots, lostSlots, device } = saved.snapshot;
  if (!customPeqSlots || lostSlots) return;
  const used = await readUsedSlots(session.race, device.chipFamily);
  if (used) noteLostSlots(saved, customPeqSlots.flatMap(({ slot }) => (used.includes(slot) ? [] : [slot])));
}

/**
 * After a restore: drops the backup when all of it is back. A sound that could not be put
 * back exists nowhere else, so then the backup stays until the owner declines it.
 */
export function settlePreFlashSettings(saved: PreFlashSettings, result: RestoreBackupResult): void {
  if (result.failed.length > 0 || result.missingSlots.length > 0) {
    noteLostSlots(saved, result.missingSlots);
  } else {
    clearPreFlashSettings(saved);
    announceSettingsOffer();
  }
}
