/**
 * What HR earbuds were called and set to before an update, and how it is put back (BullSuper:
 * `RecoverBean`). Saves `AT+CA` (BT name), `AT+SN`, `AT+SNL`, `AT+SNR`, `AT+ICON` (`CM`) and
 * `AT+EQE` (`CN`) before the install and restores them on reconnect if the update reset them.
 * Not in `hrFota.ts`: Home asks for it too, and must not load the flash engines.
 */
import { getBullSuperOtaLookup } from "./bullSuper";
import { FlashError } from "./flashText";
import type { HrClient, HrDeviceInfo, HrSettings } from "./hr";
import { isDemoSerial, resetValues, usableSerial } from "./identityGuard";
import { HR_KEY, HR_KEY_V1 } from "./updateRecords";

/** What an update can reset on HR earbuds. An empty value was not read, or not reset. */
interface HrIdentity {
  btName: string;
  serial: string;
  serialLeft: string;
  serialRight: string;
  iconId: number | null;
  eqEnable: number | null;
}

export interface HrOtaRecoverySnapshot extends HrIdentity {
  savedAt: number;
}

const HR_RECOVERY_MAX_AGE_MS = 14 * 24 * 3600 * 1000;
/** Pairs whose values are kept, newest first. */
const HR_RECOVERY_MAX = 3;

interface HrRecoveryRecord {
  savedAt: number;
  /** The board, which an update does not change. */
  deviceType: string | null;
  /** From Studio 1, which stored no board. Whether the update reset any of it is not known either. */
  fromV1?: boolean;
  before: HrIdentity;
  /** What this pair reported on the first connection after the update. */
  after?: HrIdentity;
  /** The pairs the owner said this record is not about, see `hrPairMark`. */
  notThese?: string[];
}

/** The parts of an HR session the recovery needs. */
export interface HrRecoverySession {
  id: number;
  kind: string;
  info: Pick<HrDeviceInfo, "otaVersion" | "bluetoothName" | "serial" | "serialLeft" | "serialRight">;
  settings: Pick<HrSettings, "iconId" | "eqEnable">;
}

export interface HrOtaRecovery {
  /** Only what the update reset. */
  snapshot: HrOtaRecoverySnapshot;
  /**
   * False when the serial numbers differ: the update may have reset them, or this is another
   * pair of the same model. HR earbuds report nothing else to tell. Ask the owner, with
   * `was` in the question, before anything is restored.
   */
  samePair: boolean;
  /** What the pair reported before the update. */
  was: Pick<HrIdentity, "btName" | "serial">;
  /** Saved by Studio 1: a value that differs may also be the owner's own change. */
  fromV1: boolean;
}

const hrIdentityOf = ({ info, settings }: HrRecoverySession): HrIdentity => ({
  btName: info.bluetoothName,
  serial: info.serial,
  serialLeft: info.serialLeft,
  serialRight: info.serialRight,
  iconId: settings.iconId,
  eqEnable: settings.eqEnable,
});

const boardOf = ({ info }: HrRecoverySession) => getBullSuperOtaLookup(info.otaVersion)?.deviceType ?? null;

/** The copy of Studio 1. It had no end date there, so the two weeks start when it is found. */
function hrRecordOfV1(): HrRecoveryRecord[] {
  const old = JSON.parse(localStorage.getItem(HR_KEY_V1) ?? "null") as HrOtaRecoverySnapshot | null;
  if (!old?.savedAt || isDemoSerial(old.serial)) return [];
  const { savedAt: _, ...before } = old;
  return [{ savedAt: Date.now(), deviceType: null, fromV1: true, before }];
}

function readHrRecords(): HrRecoveryRecord[] {
  try {
    const stored = JSON.parse(localStorage.getItem(HR_KEY) ?? "[]") as HrRecoveryRecord[];
    const oldest = Date.now() - HR_RECOVERY_MAX_AGE_MS;
    const records = stored.filter((r) => r.savedAt >= oldest && r.before);
    if (localStorage.getItem(HR_KEY_V1) === null) return records;
    const all = [...records, ...hrRecordOfV1()];
    writeHrRecords(all);
    return all;
  } catch {
    return [];
  }
}

function writeHrRecords(records: HrRecoveryRecord[]): void {
  try {
    localStorage.setItem(HR_KEY, JSON.stringify(records.slice(0, HR_RECOVERY_MAX)));
    localStorage.removeItem(HR_KEY_V1);
  } catch {
    // Storage unavailable: the offer just won't appear.
  }
}

/** Whose record it is: this pair's, maybe this pair's, or (null) that of other earbuds. */
function hrRecordOwner(record: HrRecoveryRecord, session: HrRecoverySession): "same" | "maybe" | null {
  const { before } = record;
  const now = hrIdentityOf(session);
  const sameSerial = (["serial", "serialLeft", "serialRight"] as const).some(
    (key) => usableSerial(before[key]) && before[key] === now[key],
  );
  if (record.fromV1) return sameSerial ? "same" : "maybe";
  if (record.deviceType !== boardOf(session)) return null;
  if (sameSerial) return "same";
  return record.deviceType === null ? null : "maybe";
}

/** What a pair is known by when the owner says it is another one. The name can change. */
function hrPairMark({ info }: HrRecoverySession): string {
  const serials = [info.serial, info.serialLeft, info.serialRight];
  return serials.some(usableSerial) ? serials.join("|") : info.bluetoothName;
}

/** What the update reset on this pair and the owner has not changed since. */
function stillReset(record: HrRecoveryRecord, session: HrRecoverySession): Partial<HrIdentity> {
  const now = hrIdentityOf(session);
  return resetValues(record.before, record.after ?? now, now);
}

/** The connection the update ran on still reports the old values. */
let hrSavedOn: number | null = null;

/**
 * Stores the name, serial numbers, icon and EQ switch of a pair, right before its update is
 * installed. What an earlier update reset and nobody has restored keeps its old value: the
 * earbuds only report the reset one now.
 */
export function saveHrOtaRecovery(session: HrRecoverySession): void {
  if (session.kind === "demo") return;
  const records = readHrRecords();
  const own = records.find((r) => hrRecordOwner(r, session) === "same");
  writeHrRecords([
    {
      savedAt: Date.now(),
      deviceType: boardOf(session),
      before: { ...hrIdentityOf(session), ...(own ? stillReset(own, session) : {}) },
    },
    ...records.filter((r) => r !== own),
  ]);
  hrSavedOn = session.id;
}

/** What the last update reset on the connected pair, as far as Studio can tell. */
export function loadHrOtaRecovery(session: HrRecoverySession): HrOtaRecovery | null {
  if (session.kind === "demo" || session.id === hrSavedOn) return null;
  const records = readHrRecords();
  const own = records.find((r) => hrRecordOwner(r, session) === "same");
  if (own && !own.after) {
    own.after = hrIdentityOf(session);
    writeHrRecords(records);
  }
  const mark = hrPairMark(session);
  const maybe = records.filter((r) => hrRecordOwner(r, session) === "maybe" && !r.notThese?.includes(mark));
  for (const record of own ? [own, ...maybe] : maybe) {
    const reset = stillReset(record, session);
    if (Object.keys(reset).length === 0) {
      // This pair came through its update unchanged, or the owner has set it all again.
      if (record === own) writeHrRecords(records.filter((r) => r !== own));
      continue;
    }
    const nothing: HrIdentity = {
      btName: "",
      serial: "",
      serialLeft: "",
      serialRight: "",
      iconId: null,
      eqEnable: null,
    };
    return {
      snapshot: { ...nothing, ...reset, savedAt: record.savedAt },
      samePair: record === own,
      was: record.before,
      fromV1: record.fromV1 === true,
    };
  }
  return null;
}

/** The owner said that this record is about other earbuds. It waits for those. */
export function notThisHrPair(session: HrRecoverySession, snapshot: HrOtaRecoverySnapshot): void {
  const mark = hrPairMark(session);
  writeHrRecords(
    readHrRecords().map((r) =>
      r.savedAt === snapshot.savedAt ? { ...r, notThese: [...(r.notThese ?? []), mark] } : r,
    ),
  );
}

/** Forgets one record: it was restored, or the owner does not want it. */
export function clearHrOtaRecovery(snapshot: HrOtaRecoverySnapshot): void {
  writeHrRecords(readHrRecords().filter((r) => r.savedAt !== snapshot.savedAt));
}

/**
 * Writes back what an update reset (mirrors `OtaUpgradePresenter.saveRebootValues()` and
 * its recovery after the reconnect). Rejects when the earbuds report another name or
 * serial number afterwards, or none. The icon and the EQ switch cannot be read back.
 */
export async function restoreHrOtaRecovery(hr: HrClient, saved: HrOtaRecoverySnapshot): Promise<void> {
  const notKept: string[] = [];
  const write = async (what: string, value: string, set: (value: string) => Promise<string | null>) => {
    if (value && (await set(value)) !== value.trim()) notKept.push(what);
  };
  await write("Bluetooth name", saved.btName, (v) => hr.setBluetoothName(v));
  await write("case serial", saved.serial, (v) => hr.setSerial(v));
  await write("left serial", saved.serialLeft, (v) => hr.setSerialLeft(v));
  await write("right serial", saved.serialRight, (v) => hr.setSerialRight(v));
  if (saved.iconId !== null) await hr.setIconId(saved.iconId);
  if (saved.eqEnable !== null) await hr.setEqEnable(saved.eqEnable);
  if (notKept.length > 0) throw new FlashError("flash.restore.notKept", {}, notKept.join(", "));
}
