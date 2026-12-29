/**
 * One-click pre-flash settings backup & post-flash restore for TigerBuilder / Airoha (YFY) earbuds.
 *
 * Captures user-configurable YFY settings, Pro DSP NVKEYs (A2DP latency `0xE440`,
 * chime volume `0xE084`, ANC/Transparency gain trim `0xE1E0`), Bluetooth name (`0xF203`),
 * and saved custom PEQ coefficient NVKEYs (`0xE42C..0xE42F` on AB157x / `0xF27C..0xF27F` on AB1562)
 * into a versioned JSON snapshot.
 *
 * Intentionally excludes serial numbers (`0xFB01`) so restoring a preferences snapshot
 * never overwrites another unit's hardware identity.
 */

import type { MessageKey } from "../i18n/en";
import type { TextParams } from "../i18n/format";
import {
  A2DP_LATENCY_BOUNDS,
  ANC_GAIN_BOUNDS,
  CHIME_VOLUME_MAX_LEVEL,
  NVKEY_ANC_STATUS,
  parseAncRuntimeGain,
  readA2dpLatency,
  readAncRuntimeGain,
  readChimeVolume,
  setAncRuntimeGain,
  setChimeVolume,
  snapA2dpLatencyMs,
  writeA2dpLatency,
} from "./dspControls";
import { FlashError, sayWith, whyOf } from "./flashText";
import { isFactoryName } from "./identityGuard";
import {
  findPeqGroupIndex,
  getPeqNvkeyMap,
  groupToPresetIndex,
  parsePeqAudioPathSubsetKey,
  preparePeqGroupUpdate,
  presetIndexToGroup,
  readPeqGroupCount,
  type PeqChipFamily,
  type PeqController,
} from "./peq";
import { RACE_CMD, buildWriteNvkeyFrame, type RaceClient } from "./race";
import { type Said, StudioError, say } from "./say";
import {
  YFY_SETTING_ID,
  type AncMode,
  type DeviceInfo,
  type EmpSwitchMode,
  type EndCallMode,
  type HeadTrackingMode,
  type YfyDevice,
  type YfySettings,
} from "./yfy";

export const SETTINGS_BACKUP_FORMAT = "airreps-studio-backup-v1" as const;

export type PeqSlot = 1 | 2 | 3 | 4;
const PEQ_SLOTS: readonly PeqSlot[] = [1, 2, 3, 4];

export interface CustomPeqSlotBackup {
  slot: PeqSlot;
  /** Exact raw Airoha PEQ NVKEY coefficient payload in lowercase hex. */
  coefHex: string;
}

export interface SettingsBackupSettings {
  popupEnabled?: boolean;
  inEarDetection?: boolean;
  heySiri?: boolean;
  doubleTapL?: number;
  doubleTapR?: number;
  pressL?: number;
  pressR?: number;
  tripleTapL?: number;
  tripleTapR?: number;
  fiveTapL?: number;
  fiveTapR?: number;
  ancMode?: AncMode;
  ancFilter?: 1 | 2 | 3;
  eqPresetIndex?: number;
  gameMode?: boolean;
  windNoiseReduction?: boolean;
  windSensitivity?: number;
  pressSensitivityL?: number;
  pressSensitivityR?: number;
  pressSpeed?: number;
  holdDuration?: number;
  headTracking?: HeadTrackingMode;
  caseChime?: boolean;
  endCall?: EndCallMode;
  adaptiveAnc?: boolean;
  vividTransparency?: boolean;
  touchWhileWorn?: boolean;
  inEarSensitivityL?: number;
  inEarSensitivityR?: number;
  leftRightAdapt?: boolean;
  conversationAwareness?: boolean;
  headGestures?: boolean;
  headGestureAcceptShake?: boolean;
  empEnabled?: boolean;
  empMode?: EmpSwitchMode;
}

export interface SettingsBackupDsp {
  a2dpLatency?: { normalMs: number; gameMs: number };
  chimeVolumeLevel?: number;
  ancRuntimeGain?: { ancGainDb: number; passthruGainDb: number };
}

export interface SettingsBackupSnapshot {
  format: typeof SETTINGS_BACKUP_FORMAT;
  version: 1;
  createdAt: string;
  device: {
    chipset: "yfy";
    chipFamily: PeqChipFamily;
    firmwareVersion: string | null;
    sdkVersion: string | null;
    modelNumber: string | null;
    bluetoothName: string | null;
    /** The name was not the same everywhere on the earbuds: they keep it in several places. */
    namesDiffer?: true;
  };
  settings: SettingsBackupSettings;
  dsp?: SettingsBackupDsp;
  customPeqSlots?: CustomPeqSlotBackup[];
  /**
   * The slot whose sound was on. `settings.eqPresetIndex` alone cannot say that: the same
   * slot gets another number when the new firmware brings more or fewer sounds of its own.
   */
  activeSlot?: PeqSlot;
  /** How many sounds the earbuds listed. Fewer after an update: saved ones are gone. */
  soundCount?: number;
  /** Saved sounds existed, or may have, that could not be read. */
  soundsNotRead?: true;
  /**
   * Taken by Studio right before an update, and offered days later: a sound the owner has
   * saved since then must not be replaced by the old one.
   */
  beforeUpdate?: true;
  /** The saved sounds the update removed, once the earbuds were asked, see `findLostSounds`. */
  lostSlots?: PeqSlot[];
}

export interface RestoreBackupOptions {
  /** Also restore the saved Bluetooth name when non-factory and different (default: true). */
  restoreBluetoothName?: boolean;
  /** Also restore custom PEQ NVKEY slots when chip families match (default: true). */
  restoreCustomPeq?: boolean;
}

/** One setting of a restore, named for the screen (`textOf`) and for the log (`message`). */
export interface RestoreItem extends Said {
  /** `skipped` will not work on a second try either, `failed` may. */
  outcome: "restored" | "unchanged" | "skipped" | "failed";
  /** Why the owner did not get it back. Null when the earbuds have it. */
  why: Said | null;
}

export interface RestoreBackupResult {
  settings: YfySettings;
  bluetoothNameRestored: string | null;
  /** Everything the backup holds. "restored" means: written, and read back from the earbuds. */
  items: RestoreItem[];
  /** Sounds of the backup that are not on the earbuds. Without the backup they are gone. */
  missingSlots: PeqSlot[];
  /** The same, as English lists for logs. */
  restored: string[];
  unchanged: string[];
  skipped: string[];
  failed: Array<{ item: string; error: string }>;
}

const VALID_ANC_MODES = new Set<AncMode>([
  "off",
  "anc",
  "transparency",
  "adaptive",
]);
const VALID_HEAD_TRACKING = new Set<HeadTrackingMode>([
  "off",
  "head-tracked",
  "fixed",
]);
const VALID_EMP_MODES = new Set<EmpSwitchMode>(["smart", "normal"]);

/** The owner cannot repair a file, so the screen says what to do; the log says what is wrong. */
const damaged = (detail: string) => new FlashError("flash.backup.damaged", {}, detail);

function bytesToHex(bytes: Uint8Array): string {
  return Array.from(bytes, (b) => b.toString(16).padStart(2, "0")).join("");
}

function hexToBytes(hex: string): Uint8Array {
  if (!/^[0-9a-fA-F]+$/.test(hex) || hex.length % 2 !== 0) {
    throw damaged("Invalid hex payload in backup");
  }
  const out = new Uint8Array(hex.length / 2);
  for (let i = 0; i < out.length; i++) {
    out[i] = parseInt(hex.slice(i * 2, i * 2 + 2), 16);
  }
  return out;
}

/**
 * Structurally validate an Airoha PEQ coefficient NVKEY payload before storing or
 * writing to flash (`0xE42C..0xE42F` / `0xF27C..0xF27F`):
 *   `[numRates: u16 LE][reserved=0: u16 LE]` followed by `numRates` blocks of
 *   `[rateId: u16 LE][shortCount: u16 LE][numBands: i16 LE][coef shorts...]`
 *   where `shortCount === numBands * 10 + 3` and total consumed bytes match exactly.
 */
export function isValidAirohaPeqBlob(bytes: Uint8Array | null): bytes is Uint8Array {
  if (!bytes || bytes.length < 14 || bytes.length > 1024) return false;
  const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  const numRates = dv.getUint16(0, true);
  const reserved = dv.getUint16(2, true);
  if (numRates < 1 || numRates > 4 || reserved !== 0) return false;

  let offset = 4;
  for (let r = 0; r < numRates; r++) {
    if (offset + 6 > bytes.length) return false;
    const rateId = dv.getUint16(offset, true);
    const shortCount = dv.getUint16(offset + 2, true);
    offset += 4;
    const blockBytes = shortCount * 2;
    if (rateId === 0 || rateId > 16 || shortCount < 3 || offset + blockBytes > bytes.length) {
      return false;
    }
    const numBands = dv.getInt16(offset, true);
    if (numBands < 0 || numBands > 12 || shortCount !== numBands * 10 + 3) {
      return false;
    }
    offset += blockBytes;
  }
  return offset === bytes.length;
}

function bytesEqual(a: Uint8Array | null, b: Uint8Array): boolean {
  if (!a || a.length !== b.length) return false;
  for (let i = 0; i < a.length; i++) {
    if (a[i] !== b[i]) return false;
  }
  return true;
}

function isPlainObject(v: unknown): v is Record<string, unknown> {
  return typeof v === "object" && v !== null && !Array.isArray(v);
}

function assertOptionalBool(
  obj: Record<string, unknown>,
  key: string,
): boolean | undefined {
  const v = obj[key];
  if (v === undefined) return undefined;
  if (typeof v !== "boolean") {
    throw damaged(`Invalid boolean field "${key}" in settings backup`);
  }
  return v;
}

function assertOptionalInt(
  obj: Record<string, unknown>,
  key: string,
  min: number,
  max: number,
): number | undefined {
  const v = obj[key];
  if (v === undefined) return undefined;
  if (typeof v !== "number" || !Number.isInteger(v) || v < min || v > max) {
    throw damaged(
      `Invalid integer field "${key}" in settings backup (expected ${min}..${max})`,
    );
  }
  return v;
}

/**
 * The settings part of a backup, from settings read off the earbuds. Only settings the
 * firmware reports as supported are included, so the same function tells what a newer
 * firmware no longer offers.
 */
export function backupSettingsFromCurrent(current: YfySettings): SettingsBackupSettings {
  const s: SettingsBackupSettings = {
    popupEnabled: current.popupEnabled,
    doubleTapL: current.doubleTapL,
    doubleTapR: current.doubleTapR,
    pressL: current.pressL,
    pressR: current.pressR,
    tripleTapL: current.tripleTapL,
    tripleTapR: current.tripleTapR,
    ancMode: current.ancMode,
    ancFilter: (current.ancFilter === 2 || current.ancFilter === 3
      ? current.ancFilter
      : 1) as 1 | 2 | 3,
    eqPresetIndex: current.eqPresetIndex,
  };

  if (current.inEarDetectionSupported) s.inEarDetection = current.inEarDetection;
  if (current.heySiriSupported) s.heySiri = current.heySiri;
  if (current.fiveTapSupported) {
    s.fiveTapL = current.fiveTapL;
    s.fiveTapR = current.fiveTapR;
  }
  if (current.gameModeSupported) s.gameMode = current.gameMode;
  if (current.windNoiseSupported) {
    s.windNoiseReduction = current.windNoiseReduction;
  }
  if (current.windSensitivitySupported) {
    s.windSensitivity = current.windSensitivity;
  }
  if (current.pressSensitivitySupported) {
    s.pressSensitivityL = current.pressSensitivityL;
    s.pressSensitivityR = current.pressSensitivityR;
  }
  if (current.pressTimingSupported) {
    s.pressSpeed = current.pressSpeed;
    s.holdDuration = current.holdDuration;
  }
  if (current.headTrackingSupported) s.headTracking = current.headTracking;
  if (current.caseChimeSupported) s.caseChime = current.caseChime;
  if (current.endCallSupported) s.endCall = current.endCall;
  if (current.adaptiveAncSupported) s.adaptiveAnc = current.adaptiveAnc;
  if (current.vividTransparencySupported) {
    s.vividTransparency = current.vividTransparency;
  }
  if (current.touchWhileWornSupported) s.touchWhileWorn = current.touchWhileWorn;
  if (current.inEarSensitivitySupported) {
    s.inEarSensitivityL = current.inEarSensitivityL;
    s.inEarSensitivityR = current.inEarSensitivityR;
  }
  if (current.leftRightAdaptSupported) s.leftRightAdapt = current.leftRightAdapt;
  if (current.conversationAwarenessSupported) {
    s.conversationAwareness = current.conversationAwareness;
  }
  if (current.headGesturesSupported) {
    s.headGestures = current.headGestures;
    s.headGestureAcceptShake = current.headGestureAcceptShake;
  }
  if (current.empSwitchSupported && current.empEnabled !== null) {
    s.empEnabled = current.empEnabled;
  }
  if (current.empModeSupported) s.empMode = current.empMode;
  return s;
}

/**
 * One slow answer must not cost the user the backup: in AR-M9V9CK it arrived 0.1 s after
 * the timeout. Reading is harmless, so ask a second time before giving up.
 */
async function readCurrentSettings(yfy: YfyDevice): Promise<YfySettings> {
  const current = (await yfy.readSettings()) ?? (await yfy.readSettings());
  if (!current) {
    throw new FlashError("flash.backup.notRead", {}, "Could not read current settings from earbuds");
  }
  return current;
}

/** The device part of a backup: what it was taken from, never who owns it. */
export function backupDevice(info: DeviceInfo, chipFamily: PeqChipFamily): SettingsBackupSnapshot["device"] {
  return {
    chipset: "yfy",
    chipFamily,
    firmwareVersion: info.firmwareVersion ?? null,
    sdkVersion: info.sdkVersion ?? null,
    modelNumber: info.modelNumber ?? null,
    bluetoothName:
      info.bluetoothName && !isFactoryName(info.bluetoothName) ? info.bluetoothName.trim() : null,
    ...(info.nameMismatch ? { namesDiffer: true as const } : {}),
  };
}

type ReadNvkey = (nvkey: number) => Promise<Uint8Array | null>;

/**
 * Where each slot is on the list of sounds the earbuds can play. A slot that is not on it
 * was never saved by the owner, whatever its record holds. Null when the list did not come.
 */
async function readSlotList(read: ReadNvkey, chipFamily: PeqChipFamily): Promise<Array<number | undefined> | null> {
  const map = getPeqNvkeyMap(chipFamily);
  try {
    const list = await read(parsePeqAudioPathSubsetKey(await read(map.audioPath), map.groupBase));
    return (
      list &&
      PEQ_SLOTS.map((slot) => (list.length ? findPeqGroupIndex(list, map.customCoefBase + slot - 1) : undefined))
    );
  } catch {
    return null;
  }
}

/** Which slots hold a sound. Null when the earbuds did not say. */
export async function readUsedSlots(race: RaceClient, chipFamily: PeqChipFamily): Promise<PeqSlot[] | null> {
  const listed = await readSlotList((nvkey) => race.readNvkey(nvkey, 1200).catch(() => null), chipFamily);
  return listed && PEQ_SLOTS.filter((slot) => listed[slot - 1] !== undefined);
}

/**
 * The sounds saved in the four slots, and which of them was on. Only reads, and never
 * fails: what does not answer before `deadline` is reported as `soundsNotRead`. Without a
 * readable list, every slot with a curve in it is kept.
 */
export async function readSavedSounds(
  race: RaceClient,
  chipFamily: PeqChipFamily,
  current: Pick<YfySettings, "eqPresetIndex" | "eqPresetCount">,
  deadline = Infinity,
  signal?: AbortSignal,
): Promise<Pick<SettingsBackupSnapshot, "customPeqSlots" | "activeSlot" | "soundCount" | "soundsNotRead">> {
  const read: ReadNvkey = async (nvkey) => {
    const left = signal?.aborted ? 0 : deadline - Date.now();
    if (left <= 0) return null;
    return await race.readNvkey(nvkey, Math.min(1200, left), { giveUpAt: deadline }).catch(() => null);
  };
  const listed = await readSlotList(read, chipFamily);

  let soundsNotRead = listed === null;
  const customPeqSlots: CustomPeqSlotBackup[] = [];
  for (const slot of PEQ_SLOTS) {
    if (listed && listed[slot - 1] === undefined) continue;
    const raw = await read(getPeqNvkeyMap(chipFamily).customCoefBase + slot - 1);
    // An empty record is an answer: the slot is on the list, but holds no sound.
    if (raw?.length === 0) continue;
    if (isValidAirohaPeqBlob(raw)) customPeqSlots.push({ slot, coefHex: bytesToHex(raw) });
    else if (listed) soundsNotRead = true;
  }
  const activeSlot = PEQ_SLOTS.find((slot) => listed?.[slot - 1] === presetIndexToGroup(current.eqPresetIndex));
  return {
    ...(customPeqSlots.length > 0 ? { customPeqSlots } : {}),
    ...(activeSlot ? { activeSlot } : {}),
    soundCount: current.eqPresetCount,
    ...(soundsNotRead ? { soundsNotRead: true as const } : {}),
  };
}

/**
 * Capture a portable JSON snapshot of all user-configurable TigerBuilder / Airoha settings,
 * Pro DSP NVKEYs, Bluetooth name, and saved custom PEQ slots.
 */
export async function captureYfySettingsBackup(
  yfy: YfyDevice,
  race: RaceClient,
  peq: PeqController,
  info: DeviceInfo,
): Promise<SettingsBackupSnapshot> {
  const current = await readCurrentSettings(yfy);

  const chipFamily = await peq.resolveChipFamily();
  const s = backupSettingsFromCurrent(current);

  const dsp: SettingsBackupDsp = {};
  if (chipFamily === "ab157x") {
    try {
      const latency = await readA2dpLatency(race);
      dsp.a2dpLatency = { normalMs: latency.normalMs, gameMs: latency.gameMs };
    } catch {
      // Optional on older chipsets
    }
    try {
      const chime = await readChimeVolume(race);
      dsp.chimeVolumeLevel = chime.level;
    } catch {
      // Optional on older chipsets
    }
    try {
      const rawAnc = await race.readNvkey(NVKEY_ANC_STATUS, 1500);
      if (rawAnc && rawAnc.length >= 8) {
        const gain = parseAncRuntimeGain(rawAnc);
        dsp.ancRuntimeGain = {
          ancGainDb: gain.ancGainDb,
          passthruGainDb: gain.passthruGainDb,
        };
      }
    } catch {
      // Optional on older chipsets
    }
  }

  return {
    format: SETTINGS_BACKUP_FORMAT,
    version: 1,
    createdAt: new Date().toISOString(),
    device: backupDevice(info, chipFamily),
    settings: s,
    ...(Object.keys(dsp).length > 0 ? { dsp } : {}),
    ...(await readSavedSounds(race, chipFamily, current)),
  };
}

/**
 * What the owner has to hear about after a restore: every item that is not back and can be
 * missed. A setting the firmware does not have is named before the restore already.
 */
export const notRestored = (items: RestoreItem[]): RestoreItem[] =>
  items.filter((item) => item.why && item.why.text.key !== "flash.restore.notOffered");

/** Serialize a settings backup snapshot to formatted JSON. */
export function serializeSettingsBackup(
  snapshot: SettingsBackupSnapshot,
): string {
  return JSON.stringify(snapshot, null, 2);
}

/** Strictly parse and validate an AirReps Studio settings backup JSON string. */
export function parseSettingsBackup(rawText: string): SettingsBackupSnapshot {
  let parsed: unknown;
  try {
    parsed = JSON.parse(rawText);
  } catch {
    // Every backup starts like this. One that breaks off later was not saved completely.
    const begun = rawText.trimStart().startsWith("{");
    throw new FlashError(begun ? "flash.backup.incomplete" : "flash.backup.otherFile", {}, "not valid JSON");
  }

  if (!isPlainObject(parsed)) {
    throw new FlashError("flash.backup.otherFile", {}, "not a JSON object");
  }
  if (parsed.format !== SETTINGS_BACKUP_FORMAT || parsed.version !== 1) {
    throw new FlashError(
      "flash.backup.otherFile",
      {},
      `Unsupported backup format, expected "${SETTINGS_BACKUP_FORMAT}" v1`,
    );
  }
  if (typeof parsed.createdAt !== "string" || !parsed.createdAt.trim()) {
    throw damaged("Backup file is missing a valid createdAt timestamp");
  }
  if (!isPlainObject(parsed.device)) {
    throw damaged("Backup file is missing device metadata");
  }
  if (parsed.device.chipset !== "yfy") {
    throw new FlashError("flash.backup.otherFamily", {}, "Only TigerBuilder / Airoha (YFY) backups are supported");
  }
  const chipFamily = parsed.device.chipFamily;
  if (chipFamily !== "ab157x" && chipFamily !== "ab1562") {
    throw damaged("Backup file has an unrecognized chipFamily");
  }

  const btNameRaw = parsed.device.bluetoothName;
  if (btNameRaw !== null && btNameRaw !== undefined && typeof btNameRaw !== "string") {
    throw damaged("Invalid device.bluetoothName in backup");
  }
  const bluetoothName =
    typeof btNameRaw === "string" && btNameRaw.trim().length > 0
      ? btNameRaw.trim()
      : null;
  if (
    bluetoothName !== null &&
    (new TextEncoder().encode(bluetoothName).length > 32 ||
      bluetoothName.includes("\0"))
  ) {
    throw damaged("Backup Bluetooth name exceeds 32 UTF-8 bytes or contains NUL");
  }

  if (!isPlainObject(parsed.settings)) {
    throw damaged("Backup file is missing the settings section");
  }
  const rawS = parsed.settings;
  const settings: SettingsBackupSettings = {};

  const assign = <K extends keyof SettingsBackupSettings>(
    key: K,
    val: SettingsBackupSettings[K] | undefined,
  ) => {
    if (val !== undefined) settings[key] = val;
  };

  assign("popupEnabled", assertOptionalBool(rawS, "popupEnabled"));
  assign("inEarDetection", assertOptionalBool(rawS, "inEarDetection"));
  assign("heySiri", assertOptionalBool(rawS, "heySiri"));
  assign("doubleTapL", assertOptionalInt(rawS, "doubleTapL", 0, 255));
  assign("doubleTapR", assertOptionalInt(rawS, "doubleTapR", 0, 255));
  assign("pressL", assertOptionalInt(rawS, "pressL", 0, 255));
  assign("pressR", assertOptionalInt(rawS, "pressR", 0, 255));
  assign("tripleTapL", assertOptionalInt(rawS, "tripleTapL", 0, 255));
  assign("tripleTapR", assertOptionalInt(rawS, "tripleTapR", 0, 255));
  assign("fiveTapL", assertOptionalInt(rawS, "fiveTapL", 0, 255));
  assign("fiveTapR", assertOptionalInt(rawS, "fiveTapR", 0, 255));
  assign("eqPresetIndex", assertOptionalInt(rawS, "eqPresetIndex", 0, 15));
  assign("gameMode", assertOptionalBool(rawS, "gameMode"));
  assign("windNoiseReduction", assertOptionalBool(rawS, "windNoiseReduction"));
  assign("windSensitivity", assertOptionalInt(rawS, "windSensitivity", 0, 2));
  assign("pressSensitivityL", assertOptionalInt(rawS, "pressSensitivityL", 1, 100));
  assign("pressSensitivityR", assertOptionalInt(rawS, "pressSensitivityR", 1, 100));
  assign("pressSpeed", assertOptionalInt(rawS, "pressSpeed", 0, 2));
  assign("holdDuration", assertOptionalInt(rawS, "holdDuration", 0, 2));
  assign("caseChime", assertOptionalBool(rawS, "caseChime"));
  assign("adaptiveAnc", assertOptionalBool(rawS, "adaptiveAnc"));
  assign("vividTransparency", assertOptionalBool(rawS, "vividTransparency"));
  assign("touchWhileWorn", assertOptionalBool(rawS, "touchWhileWorn"));
  assign("inEarSensitivityL", assertOptionalInt(rawS, "inEarSensitivityL", 0, 100));
  assign("inEarSensitivityR", assertOptionalInt(rawS, "inEarSensitivityR", 0, 100));
  assign("leftRightAdapt", assertOptionalBool(rawS, "leftRightAdapt"));
  assign(
    "conversationAwareness",
    assertOptionalBool(rawS, "conversationAwareness"),
  );
  assign("headGestures", assertOptionalBool(rawS, "headGestures"));
  assign(
    "headGestureAcceptShake",
    assertOptionalBool(rawS, "headGestureAcceptShake"),
  );
  assign("empEnabled", assertOptionalBool(rawS, "empEnabled"));

  if (rawS.ancMode !== undefined) {
    if (typeof rawS.ancMode !== "string" || !VALID_ANC_MODES.has(rawS.ancMode as AncMode)) {
      throw damaged("Invalid ancMode in settings backup");
    }
    settings.ancMode = rawS.ancMode as AncMode;
  }
  if (rawS.ancFilter !== undefined) {
    const f = assertOptionalInt(rawS, "ancFilter", 1, 3);
    if (f !== undefined) settings.ancFilter = f as 1 | 2 | 3;
  }
  if (rawS.headTracking !== undefined) {
    if (
      typeof rawS.headTracking !== "string" ||
      !VALID_HEAD_TRACKING.has(rawS.headTracking as HeadTrackingMode)
    ) {
      throw damaged("Invalid headTracking mode in settings backup");
    }
    settings.headTracking = rawS.headTracking as HeadTrackingMode;
  }
  if (rawS.endCall !== undefined) {
    const ec = assertOptionalInt(rawS, "endCall", 0, 1);
    if (ec !== undefined) settings.endCall = ec as EndCallMode;
  }
  if (rawS.empMode !== undefined) {
    if (
      typeof rawS.empMode !== "string" ||
      !VALID_EMP_MODES.has(rawS.empMode as EmpSwitchMode)
    ) {
      throw damaged("Invalid empMode in settings backup");
    }
    settings.empMode = rawS.empMode as EmpSwitchMode;
  }

  let dsp: SettingsBackupDsp | undefined;
  if (parsed.dsp !== undefined) {
    if (!isPlainObject(parsed.dsp)) {
      throw damaged("Invalid dsp section in settings backup");
    }
    const nextDsp: SettingsBackupDsp = {};
    if (parsed.dsp.a2dpLatency !== undefined) {
      if (!isPlainObject(parsed.dsp.a2dpLatency)) {
        throw damaged("Invalid dsp.a2dpLatency in settings backup");
      }
      const normalMs = parsed.dsp.a2dpLatency.normalMs;
      const gameMs = parsed.dsp.a2dpLatency.gameMs;
      if (
        typeof normalMs !== "number" ||
        !Number.isFinite(normalMs) ||
        normalMs < A2DP_LATENCY_BOUNDS.normalMinMs ||
        normalMs > A2DP_LATENCY_BOUNDS.normalMaxMs ||
        typeof gameMs !== "number" ||
        !Number.isFinite(gameMs) ||
        gameMs < A2DP_LATENCY_BOUNDS.gameMinMs ||
        gameMs > A2DP_LATENCY_BOUNDS.gameMaxMs
      ) {
        throw damaged("dsp.a2dpLatency values are out of safe bounds");
      }
      nextDsp.a2dpLatency = {
        normalMs: snapA2dpLatencyMs(
          normalMs,
          A2DP_LATENCY_BOUNDS.normalMinMs,
          A2DP_LATENCY_BOUNDS.normalMaxMs,
        ),
        gameMs: snapA2dpLatencyMs(
          gameMs,
          A2DP_LATENCY_BOUNDS.gameMinMs,
          A2DP_LATENCY_BOUNDS.gameMaxMs,
        ),
      };
    }
    if (parsed.dsp.chimeVolumeLevel !== undefined) {
      const level = assertOptionalInt(
        parsed.dsp,
        "chimeVolumeLevel",
        0,
        CHIME_VOLUME_MAX_LEVEL,
      );
      if (level !== undefined) nextDsp.chimeVolumeLevel = level;
    }
    if (parsed.dsp.ancRuntimeGain !== undefined) {
      if (!isPlainObject(parsed.dsp.ancRuntimeGain)) {
        throw damaged("Invalid dsp.ancRuntimeGain in settings backup");
      }
      const ancGainDb = parsed.dsp.ancRuntimeGain.ancGainDb;
      const passthruGainDb = parsed.dsp.ancRuntimeGain.passthruGainDb;
      if (
        typeof ancGainDb !== "number" ||
        !Number.isFinite(ancGainDb) ||
        ancGainDb < ANC_GAIN_BOUNDS.ancMinDb ||
        ancGainDb > ANC_GAIN_BOUNDS.ancMaxDb ||
        typeof passthruGainDb !== "number" ||
        !Number.isFinite(passthruGainDb) ||
        passthruGainDb < ANC_GAIN_BOUNDS.passthruMinDb ||
        passthruGainDb > ANC_GAIN_BOUNDS.passthruMaxDb
      ) {
        throw damaged("dsp.ancRuntimeGain values are out of safe bounds");
      }
      nextDsp.ancRuntimeGain = { ancGainDb, passthruGainDb };
    }
    if (Object.keys(nextDsp).length > 0) dsp = nextDsp;
  }

  let customPeqSlots: CustomPeqSlotBackup[] | undefined;
  if (parsed.customPeqSlots !== undefined) {
    if (!Array.isArray(parsed.customPeqSlots)) {
      throw damaged("Invalid customPeqSlots array in settings backup");
    }
    const seen = new Set<number>();
    customPeqSlots = [];
    for (const item of parsed.customPeqSlots) {
      if (!isPlainObject(item)) {
        throw damaged("Invalid entry in customPeqSlots");
      }
      const slot = item.slot;
      const coefHex = item.coefHex;
      if (
        typeof slot !== "number" ||
        !Number.isInteger(slot) ||
        slot < 1 ||
        slot > 4 ||
        seen.has(slot)
      ) {
        throw damaged("customPeqSlots entries must have unique slots 1..4");
      }
      if (typeof coefHex !== "string" || coefHex.length < 28 || coefHex.length > 2048) {
        throw damaged(`Invalid PEQ coefficient blob for Slot ${slot}`);
      }
      const decoded = hexToBytes(coefHex);
      if (!isValidAirohaPeqBlob(decoded)) {
        throw damaged(
          `Slot ${slot} PEQ payload failed Airoha binary header validation`,
        );
      }
      seen.add(slot);
      customPeqSlots.push({
        slot: slot as PeqSlot,
        coefHex: coefHex.toLowerCase(),
      });
    }
  }

  const activeSlot = assertOptionalInt(parsed, "activeSlot", 1, 4) as PeqSlot | undefined;
  const soundCount = assertOptionalInt(parsed, "soundCount", 0, 15);
  const { lostSlots } = parsed;
  if (lostSlots !== undefined && !(Array.isArray(lostSlots) && lostSlots.every((slot) => PEQ_SLOTS.includes(slot)))) {
    throw damaged("Invalid lostSlots in settings backup");
  }

  return {
    format: SETTINGS_BACKUP_FORMAT,
    version: 1,
    createdAt: parsed.createdAt,
    device: {
      chipset: "yfy",
      chipFamily,
      firmwareVersion:
        typeof parsed.device.firmwareVersion === "string"
          ? parsed.device.firmwareVersion
          : null,
      sdkVersion:
        typeof parsed.device.sdkVersion === "string"
          ? parsed.device.sdkVersion
          : null,
      modelNumber:
        typeof parsed.device.modelNumber === "string"
          ? parsed.device.modelNumber
          : null,
      bluetoothName,
      ...(assertOptionalBool(parsed.device, "namesDiffer") ? { namesDiffer: true as const } : {}),
    },
    settings,
    ...(dsp ? { dsp } : {}),
    ...(customPeqSlots && customPeqSlots.length > 0 ? { customPeqSlots } : {}),
    ...(activeSlot !== undefined ? { activeSlot } : {}),
    ...(soundCount !== undefined ? { soundCount } : {}),
    ...(assertOptionalBool(parsed, "soundsNotRead") ? { soundsNotRead: true as const } : {}),
    ...(assertOptionalBool(parsed, "beforeUpdate") ? { beforeUpdate: true as const } : {}),
    ...(lostSlots ? { lostSlots } : {}),
  };
}

type SettingName = Exclude<keyof SettingsBackupSettings, "eqPresetIndex" | "holdDuration">;
type SupportFlag = Extract<keyof YfySettings, `${string}Supported`>;

/** A setting of the earbuds, in the order it is written. */
interface Control {
  /** For the log. The screen uses `flash.setting.<name>`. */
  label: string;
  name: SettingName;
  offered: (now: YfySettings) => boolean;
  matches: (now: YfySettings) => boolean;
  /** Resolves with the settings as the earbuds report them after the write. */
  write: (now: YfySettings) => Promise<YfySettings>;
}

/** The controls a backup holds. `flag` tells whether the connected firmware has them, null: all do. */
function controlsOf(saved: SettingsBackupSettings, current: YfySettings, yfy: YfyDevice): Control[] {
  const controls: Control[] = [];
  const add = <K extends SettingName>(
    label: string,
    name: K,
    flag: SupportFlag | null,
    write: (value: NonNullable<SettingsBackupSettings[K]>, now: YfySettings) => Promise<YfySettings>,
  ) => {
    const value = saved[name];
    if (value === undefined) return;
    controls.push({
      label,
      name,
      offered: (now) => flag === null || now[flag],
      matches: (now) => now[name] === (value as unknown),
      write: (now) => write(value, now),
    });
  };
  const id = YFY_SETTING_ID;
  add("iOS Connect Popup", "popupEnabled", null, async (v) => (await yfy.setPopup(v)).settings);
  add("Case Chime", "caseChime", "caseChimeSupported", (v) => yfy.setCaseChime(v));
  add("In-Ear Detection", "inEarDetection", "inEarDetectionSupported", (v) => yfy.setInEarDetection(v));
  add("Hey Siri", "heySiri", "heySiriSupported", (v) => yfy.setHeySiri(v));
  add("Game Mode", "gameMode", "gameModeSupported", (v) => yfy.setGameMode(v));
  add("Wind Noise Reduction", "windNoiseReduction", "windNoiseSupported", (v) => yfy.setWindNoiseReduction(v));
  add("Wind Sensitivity", "windSensitivity", "windSensitivitySupported", (v) => yfy.setWindSensitivity(v));
  add("Conversation Awareness", "conversationAwareness", "conversationAwarenessSupported", (v) =>
    yfy.setConversationAwareness(v),
  );
  add("Touch Only When Worn", "touchWhileWorn", "touchWhileWornSupported", (v) => yfy.setTouchWhileWorn(v));
  add("Left In-Ear Sensitivity", "inEarSensitivityL", "inEarSensitivitySupported", (v) =>
    yfy.setInEarSensitivity("L", v),
  );
  add("Right In-Ear Sensitivity", "inEarSensitivityR", "inEarSensitivitySupported", (v) =>
    yfy.setInEarSensitivity("R", v),
  );
  add("Auto-Switch L/R", "leftRightAdapt", "leftRightAdaptSupported", (v) => yfy.setLeftRightAdapt(v));
  add("Adaptive ANC", "adaptiveAnc", "adaptiveAncSupported", (v) => yfy.setAdaptiveAnc(v));
  add("Vivid Transparency", "vividTransparency", "vividTransparencySupported", (v) =>
    yfy.setVividTransparency(v),
  );
  add("Spatial Audio", "headTracking", "headTrackingSupported", (v) => yfy.setHeadTracking(v));
  add("Head Gestures", "headGestures", "headGesturesSupported", (v, now) =>
    yfy.setHeadGestures(v, now.headGesturesRaw),
  );
  add("Head Gesture Motion", "headGestureAcceptShake", "headGesturesSupported", (v, now) =>
    yfy.setHeadGestureAccept(v, now.headGesturesRaw),
  );
  add("Left Press Sensitivity", "pressSensitivityL", "pressSensitivitySupported", (v) =>
    yfy.setPressSensitivity("L", v),
  );
  add("Right Press Sensitivity", "pressSensitivityR", "pressSensitivitySupported", (v) =>
    yfy.setPressSensitivity("R", v),
  );
  if (saved.pressSpeed !== undefined || saved.holdDuration !== undefined) {
    // One setting on the earbuds holds both.
    const speed = saved.pressSpeed ?? current.pressSpeed;
    const hold = saved.holdDuration ?? current.holdDuration;
    controls.push({
      label: "Press Timing",
      name: "pressSpeed",
      offered: (now) => now.pressTimingSupported,
      matches: (now) => now.pressSpeed === speed && now.holdDuration === hold,
      write: () => yfy.setPressTiming(speed, hold),
    });
  }
  add("End Call Gesture", "endCall", "endCallSupported", (v) => yfy.setEndCall(v));
  add("Double-tap Left", "doubleTapL", null, (v) => yfy.setSetting(id.DOUBLE_TAP_L, v));
  add("Double-tap Right", "doubleTapR", null, (v) => yfy.setSetting(id.DOUBLE_TAP_R, v));
  add("Press & hold Left", "pressL", null, (v) => yfy.setSetting(id.PRESS_SENSOR_L, v));
  add("Press & hold Right", "pressR", null, (v) => yfy.setSetting(id.PRESS_SENSOR_R, v));
  add("Triple-tap Left", "tripleTapL", null, (v) => yfy.setSetting(id.TRIPLE_TAP_L, v));
  add("Triple-tap Right", "tripleTapR", null, (v) => yfy.setSetting(id.TRIPLE_TAP_R, v));
  add("5-tap Left", "fiveTapL", "fiveTapSupported", (v) => yfy.setSetting(id.FIVE_TAP_L, v));
  add("5-tap Right", "fiveTapR", "fiveTapSupported", (v) => yfy.setSetting(id.FIVE_TAP_R, v));
  add("ANC Scene", "ancFilter", null, (v) => yfy.setAncFilter(v));
  add("Noise Control", "ancMode", null, (v) => yfy.setAncMode(v));
  add("Multipoint", "empEnabled", "empSwitchSupported", (v) => yfy.setEmpMultipoint(v));
  add("Multipoint Mode", "empMode", "empModeSupported", (v) => yfy.setEmpMode(v));
  return controls;
}

/** A name for the screen and one for the log. */
const named = (log: string, key: MessageKey, params: TextParams = {}): Said => ({
  message: log,
  text: { key, params },
});

type RestoreReason =
  | "notOffered"
  | "notKept"
  | "unconfirmed"
  | "oneEarbud"
  | "otherChip"
  | "slotUsed"
  | "earlierSlot"
  | "soundGone"
  | "notInBackup";

/** What came of one item, before it goes on the list. */
type Outcome = "restored" | "unchanged" | { skipped: RestoreReason } | { failed: RestoreReason };

/**
 * Writes the parts of a backup that differ from what the earbuds have, in a fixed order:
 * saved sounds first, so that the sound that was on exists again when it is chosen.
 * An item is "restored" only when the earbuds reported the new value back.
 */
export async function restoreYfySettingsBackup(
  snapshot: SettingsBackupSnapshot,
  yfy: YfyDevice,
  race: RaceClient,
  peq: PeqController,
  options: RestoreBackupOptions = {},
): Promise<RestoreBackupResult> {
  const restore = () => restoreSettings(snapshot, yfy, race, peq, options);
  const writesSlots = options.restoreCustomPeq !== false && snapshot.customPeqSlots?.length;
  return writesSlots || snapshot.settings.eqPresetIndex !== undefined
    ? peq.withPresetWrite(restore)
    : restore();
}

async function restoreSettings(
  snapshot: SettingsBackupSnapshot,
  yfy: YfyDevice,
  race: RaceClient,
  peq: PeqController,
  options: RestoreBackupOptions,
): Promise<RestoreBackupResult> {
  let current = await readCurrentSettings(yfy);
  const items: RestoreItem[] = [];

  const assertConnected = () => {
    if (!race.transport.connected) throw new FlashError("flash.restore.disconnected");
  };

  /** Runs one item and lists what came of it. Only a lost connection ends the whole restore. */
  const run = async (name: Said, restoreItem: () => Promise<Outcome>): Promise<boolean> => {
    assertConnected();
    let outcome: RestoreItem["outcome"] = "failed";
    let why: Said | null = null;
    try {
      const result = await restoreItem();
      if (typeof result === "string") outcome = result;
      else if ("skipped" in result) {
        outcome = "skipped";
        why = say(`flash.restore.${result.skipped}`);
      } else why = say(`flash.restore.${result.failed}`);
    } catch (e) {
      assertConnected();
      why = e instanceof StudioError ? e : sayWith(whyOf(e), "flash.restore.unconfirmed");
    }
    items.push({ ...name, outcome, why: why && { message: why.message, text: why.text } });
    return outcome === "restored" || outcome === "unchanged";
  };

  const peer = await race.getPeerDestination();
  const targetFamily = await peq.resolveChipFamily();
  const reachesAll = peer !== null || yfy.isSingleUnitHeadset;

  // 1. Saved sounds.
  /** The slots whose sound is on the earbuds for certain, with their place on the list. */
  const groupOfSlot = new Map<PeqSlot, number>();
  const wantsSlots = options.restoreCustomPeq !== false;
  const slots = wantsSlots ? (snapshot.customPeqSlots ?? []) : [];
  const missingSlots: PeqSlot[] = [];
  let slotFailed = false;
  let firstUnbackedGroup = Infinity;
  if (slots.length > 0 && targetFamily !== snapshot.device.chipFamily) {
    const log = `Custom PEQ slots (chip mismatch: backup ${snapshot.device.chipFamily} vs device ${targetFamily})`;
    await run(named(log, "flash.setting.sounds"), async () => ({ skipped: "otherChip" }));
    missingSlots.push(...slots.map((entry) => entry.slot));
  } else if (slots.length > 0) {
    const map = getPeqNvkeyMap(targetFamily);
    let missingRegistration = false;
    let groupList: Uint8Array | undefined;

    const relay = async (nvkey: number, bytes: Uint8Array) => {
      if (peer) await race.relayFrame(buildWriteNvkeyFrame(nvkey, bytes), peer, RACE_CMD.NVKEY_WRITE, 2000);
    };
    /** Null: no answer. Empty: the earbud has no such record. */
    const readPartner = async (nvkey: number) =>
      peer ? await race.readPeerNvkey(nvkey, peer, 1200).catch(() => null) : null;
    const holds = async (nvkey: number, bytes: Uint8Array) =>
      bytesEqual(await race.readNvkey(nvkey, 1200).catch(() => null), bytes) &&
      (!peer || bytesEqual(await readPartner(nvkey), bytes));

    const restoreSlot = async ({ slot, coefHex }: CustomPeqSlotBackup): Promise<Outcome> => {
      missingRegistration = true;
      const coefs = hexToBytes(coefHex);
      if (!isValidAirohaPeqBlob(coefs)) throw damaged("Invalid Airoha PEQ coefficient header");
      const nvkey = map.customCoefBase + (slot - 1);
      const readOwn = () => race.readNvkey(nvkey, 1200).catch(() => null);
      let existing = await readOwn();
      const partner = await readPartner(nvkey);
      // An earlier save or restore may have reached one earbud only.
      const partnerDiffers = partner !== null && !bytesEqual(partner, coefs);
      const { subsetNvkey, bytes: list, groupIndex, added } = await preparePeqGroupUpdate(race, map, nvkey);
      missingRegistration = added;
      groupList = list;

      // On the list after an update, so the owner may have saved another sound there since.
      const mayBeNewer = snapshot.beforeUpdate && !added;
      if (mayBeNewer && existing === null) {
        existing = await readOwn();
        if (existing === null) return { failed: "unconfirmed" };
      }
      const coefsDiffer = !bytesEqual(existing, coefs);
      if (mayBeNewer && coefsDiffer && isValidAirohaPeqBlob(existing)) return { skipped: "slotUsed" };
      if (!coefsDiffer && !added && !partnerDiffers) {
        groupOfSlot.set(slot, groupIndex);
        return "unchanged";
      }

      if (coefsDiffer && !(await race.writeNvkey(nvkey, coefs))) {
        throw new Error(`Earbuds rejected NVKEY 0x${nvkey.toString(16)}`);
      }
      if (coefsDiffer || partnerDiffers) await relay(nvkey, coefs);
      if (added) {
        if (!(await race.writeNvkey(subsetNvkey, list))) {
          throw new Error(`Earbuds rejected PEQ group NVKEY 0x${subsetNvkey.toString(16)}`);
        }
        missingRegistration = false;
      }
      const listChanges = added || partnerDiffers;
      if (listChanges) await relay(subsetNvkey, list);

      if (!(await holds(nvkey, coefs)) || (listChanges && !(await holds(subsetNvkey, list)))) {
        return { failed: "notKept" };
      }
      groupOfSlot.set(slot, groupIndex);
      return reachesAll ? "restored" : { failed: "oneEarbud" };
    };

    for (const entry of slots) {
      const name = named(`Custom EQ Slot ${entry.slot}`, "flash.setting.slot", { slot: entry.slot });
      // A later slot would take the missing one's place on the list.
      const back = missingRegistration
        ? await run(name, async () => ({ skipped: "earlierSlot" }))
        : await run(name, () => restoreSlot(entry));
      if (!back) missingSlots.push(entry.slot);
    }

    // A manual save before retry can shift every backed-up group by one.
    slotFailed = groupOfSlot.size < slots.length;
    if (groupList && !slotFailed) {
      for (const slot of PEQ_SLOTS) {
        if (slots.some((entry) => entry.slot === slot)) continue;
        const index = findPeqGroupIndex(groupList, map.customCoefBase + slot - 1);
        if (index !== undefined) firstUnbackedGroup = Math.min(firstUnbackedGroup, index);
      }
    }
  }
  if (wantsSlots && snapshot.soundsNotRead) {
    const log = "Custom EQ slots (not all were read for the backup)";
    await run(named(log, "flash.setting.sounds"), async () => ({ skipped: "notInBackup" }));
  }

  // 2. The expert sound settings, which only the AB157x chips store this way.
  const { dsp } = snapshot;
  if (dsp && targetFamily !== "ab157x") {
    const log = `Pro DSP NVKEYs (AB157x only; connected device is ${targetFamily})`;
    await run(named(log, "flash.setting.expert"), async () => ({ skipped: "otherChip" }));
  } else if (dsp) {
    /** These writers read both earbuds back themselves, and throw when a value did not stay. */
    const written = ({ partnerSynced }: { partnerSynced?: boolean }): Outcome =>
      partnerSynced || yfy.isSingleUnitHeadset ? "restored" : { failed: "oneEarbud" };
    const { a2dpLatency, chimeVolumeLevel, ancRuntimeGain } = dsp;
    if (a2dpLatency) {
      await run(named("A2DP latency", "flash.setting.latency"), async () => {
        const now = await readA2dpLatency(race);
        return now.normalMs === a2dpLatency.normalMs && now.gameMs === a2dpLatency.gameMs
          ? "unchanged"
          : written(await writeA2dpLatency(race, peer, a2dpLatency));
      });
    }
    if (chimeVolumeLevel !== undefined) {
      await run(named("Chime volume", "flash.setting.chimeVolume"), async () =>
        (await readChimeVolume(race)).level === chimeVolumeLevel
          ? "unchanged"
          : written(await setChimeVolume(race, peer, chimeVolumeLevel)),
      );
    }
    if (ancRuntimeGain) {
      await run(named("ANC / Transparency gain trim", "flash.setting.ancGain"), async () => {
        // No record: nothing has trimmed the gain on this firmware.
        const now = (await readAncRuntimeGain(race)) ?? { ancGainDb: 0, passthruGainDb: 0 };
        return Math.abs(now.ancGainDb - ancRuntimeGain.ancGainDb) < 0.05 &&
          Math.abs(now.passthruGainDb - ancRuntimeGain.passthruGainDb) < 0.05
          ? "unchanged"
          : written(await setAncRuntimeGain(race, peer, { ...ancRuntimeGain, persist: true }));
      });
    }
  }

  // 3. The controls.
  const controls = controlsOf(snapshot.settings, current, yfy);
  const putBack = async (control: Control) => {
    await run(named(control.label, `flash.setting.${control.name}`), async () => {
      if (!control.offered(current)) return { skipped: "notOffered" };
      if (control.matches(current)) return "unchanged";
      current = await control.write(current);
      return control.matches(current) ? "restored" : { failed: "notKept" };
    });
  };
  for (const control of controls) if (control.name !== "heySiri") await putBack(control);

  // 4. The sound that was on.
  const savedIndex = snapshot.settings.eqPresetIndex;
  /** A sound of the maker, or a backup without `activeSlot`: the number is all there is. */
  const sameNumber = async (index: number): Promise<number | null> => {
    if (index === 0) return 0;
    const group = presetIndexToGroup(index);
    // Backups have no source group map. Reject detected reordering on retry,
    // but allow multiple phases of one group to reference different slots.
    const groups = [...new Set(groupOfSlot.values())];
    const reordered = groups.some((g, i) => i > 0 && g < groups[i - 1]);
    if (slotFailed || group >= firstUnbackedGroup || (groups.includes(group) && reordered)) return null;
    if (index < current.eqPresetCount || groups.includes(group)) return index;
    // A settings-only restore can select a group already on the earbuds.
    const count = await readPeqGroupCount(race, getPeqNvkeyMap(targetFamily));
    return count !== null && index < count ? index : null;
  };
  if (savedIndex !== undefined) {
    await run(named("Active EQ Preset", "flash.setting.activeSound"), async () => {
      current = (await yfy.readSettings().catch(() => null)) ?? current;
      let index: number | null;
      if (snapshot.activeSlot) {
        const group = groupOfSlot.get(snapshot.activeSlot);
        index = group === undefined ? null : groupToPresetIndex(group);
      } else index = await sameNumber(savedIndex);
      if (index === null) return { skipped: "soundGone" };
      if (current.eqPresetIndex === index) return "unchanged";
      await peq.setGroupIndex(presetIndexToGroup(index)).catch(() => false);
      current = await yfy.setEqPreset(index);
      return current.eqPresetIndex === index ? "restored" : { failed: "notKept" };
    });
  }

  // 5. The Bluetooth name. `setBluetoothName` reads both earbuds back, and throws otherwise.
  const savedName = snapshot.device.bluetoothName;
  let bluetoothNameRestored: string | null = null;
  if (options.restoreBluetoothName !== false && savedName && !isFactoryName(savedName)) {
    await run(named("Bluetooth Name", "flash.setting.bluetoothName"), async () => {
      const { peer: partner, records } = await yfy.readNameRecords();
      // A single-unit AirPods Max has no partner copy to compare.
      const same = records.every((r) => r.agent === savedName && (!partner || r.partner === savedName));
      if (records.length > 0 && same) return "unchanged";
      await yfy.setBluetoothName(savedName);
      bluetoothNameRestored = savedName;
      return "restored";
    });
  }

  // 6. "Hey Siri", last: some earbuds keep it and drop the link a second later (`HEY_SIRI_DROPS`).
  // Whatever came after it would be lost.
  const heySiri = controls.find((control) => control.name === "heySiri");
  if (heySiri) await putBack(heySiri);
  else assertConnected();
  const settings = (await yfy.readSettings().catch(() => null)) ?? current;
  const logOf = (outcome: RestoreItem["outcome"]) =>
    items.filter((item) => item.outcome === outcome).map((item) => item.message);
  return {
    settings,
    bluetoothNameRestored,
    items,
    missingSlots,
    restored: logOf("restored"),
    unchanged: logOf("unchanged"),
    skipped: logOf("skipped"),
    failed: items
      .filter((item) => item.outcome === "failed")
      .map((item) => ({ item: item.message, error: item.why?.message ?? "" })),
  };
}
