/**
 * Keeps the earbuds' identity across firmware updates.
 *
 * Official 865.10 ships NVDM defaults that overwrite the Bluetooth name
 * (NVKEY 0xF203 / 0xF202 / 0x3901 → "cc ultimate") when the update installs,
 * and older builds are known to wipe the serial too. Studio stores what the
 * earbuds were called right before an update and offers to put it back.
 *
 * The offer must never blame an update for what the owner did, nor give one pair the name of
 * another. So the record belongs to one pair, and the first connection after the update
 * settles what was reset: a value the owner changes later is theirs. The serial number tells
 * pairs apart. Where the earbuds have none, or the update wiped it, the owner is asked.
 */

import { extractProjectCode } from "./airohaProject";
import { fnv1a } from "./deviceKey";
import { IDENTITY_KEY } from "./updateRecords";
import { SERIAL_MAX_LEN, type DeviceInfo } from "./yfy";

/** Older offers belong to a long-forgotten update. */
const MAX_AGE_MS = 30 * 24 * 3600 * 1000;

/** Names that firmware installs write as defaults. Never worth "restoring". */
const FACTORY_NAMES = ["cc ultimate", "cc pro max", "cc ultra max"];

export function isFactoryName(name: string | null | undefined): boolean {
  if (typeof name !== "string" || !name) return true;
  return FACTORY_NAMES.includes(name.trim().toLowerCase());
}

/** A serial that tells pairs apart: not blank, not one character repeated. */
export function usableSerial(value: unknown): value is string {
  return typeof value === "string" && /^[a-z0-9]{6,24}$/i.test(value) && !/^(.)\1+$/.test(value);
}

/**
 * Serial numbers that packages of the maker bring along, as `fnv1a` of each. The settings in
 * such a package replace the serial and model number of the pair. Both look real and say nothing
 * about whose earbuds these are. Read out of every AB156x package that was on the maker's server
 * in November and December 2026; `packageSerials.test.ts` does it again for those in Studio.
 */
const PACKAGE_SERIALS = new Set([
  "ab2a2591", // H20, H21 and H22
  "b0b1e183", // S235 before 235.138, S305, and S23, S25, S32 and S230
  "1499ae75", // S505 before 505.152, and S52
  "1fb6c225", // S45 before 45.153, and S40, S41 and S400
  "f256b3e6", // S30
]);

const isFromPackage = (serial: string | null): boolean => serial !== null && PACKAGE_SERIALS.has(fnv1a(serial));

/** A serial number that says which pair this is: it reads like one, and no update wrote it. */
const tellsApart = (serial: string | null): serial is string => usableSerial(serial) && !isFromPackage(serial);

/** Studio 1 also stored what its demo earbuds reported. Nobody owns those. */
const DEMO_SERIALS = ["D499MQFGQ1", "TH54W71MW1"];
export const isDemoSerial = (serial: unknown): boolean => DEMO_SERIALS.includes(serial as string);

/** The FlyCC project of the earbuds. Null when they name none, or two different ones. */
export function projectOf(info: Pick<DeviceInfo, "firmwareVersion" | "fotaCompany">): string | null {
  const company = extractProjectCode(info.fotaCompany);
  const version = extractProjectCode(info.firmwareVersion);
  if (company && version && company !== version) return null;
  return company ?? version;
}

/**
 * The values an update reset: different on the first connection after it (`after`), and
 * still like that now. An empty value before the update says nothing.
 */
export function resetValues<V extends object>(before: V, after: V, now: V): Partial<V> {
  const reset: Partial<V> = {};
  for (const key of Object.keys(before) as Array<keyof V>) {
    const value = before[key];
    if (value === null || value === "") continue;
    if (value !== after[key] && now[key] === after[key]) reset[key] = value;
  }
  return reset;
}

interface Identity {
  name: string | null;
  serial: string | null;
}

/** `serial` is null when the earbuds had none that tells them apart. */
export interface SavedIdentity extends Identity {
  savedAt: number;
  /** Missing in a record of Studio 1, which named no model: only its serial number tells whose it is. */
  project?: string;
  modelNumber?: string | null;
  /** What the earbuds reported on the first connection after the update. */
  after?: Identity & { samePair: boolean };
  /** Names of the pairs the owner said this record is not about. */
  notThese?: string[];
}

export interface IdentityOffer extends SavedIdentity {
  finish(result: "restored" | "kept"): void;
  /**
   * False when no serial number says that this is the pair. Ask the owner, with the saved
   * name in the question, before anything is put back.
   */
  samePair: boolean;
}

/** The parts of a TigerBuilder session this needs. */
export interface IdentitySession {
  id: number;
  kind: string;
  info: Pick<DeviceInfo, "bluetoothName" | "serial" | "modelNumber" | "firmwareVersion" | "fotaCompany">;
}

const identityOf = ({ info }: IdentitySession): Identity => ({
  name: info.bluetoothName,
  serial: info.serial,
});

/**
 * The connection the update ran on. It still reports the old values. Session ids start
 * again with every page load, so a stored one would say nothing.
 */
let savedOn: number | null = null;

function read(): SavedIdentity | null {
  try {
    const saved = JSON.parse(localStorage.getItem(IDENTITY_KEY) ?? "null") as SavedIdentity | null;
    if (!saved?.savedAt || Date.now() - saved.savedAt > MAX_AGE_MS) return null;
    if (saved.project) return saved;
    if (isDemoSerial(saved.serial)) return null;
    return {
      ...saved,
      name: isFactoryName(saved.name) ? null : saved.name,
      serial: tellsApart(saved.serial) ? saved.serial : null,
    };
  } catch {
    return null;
  }
}

function write(saved: SavedIdentity): boolean {
  try {
    localStorage.setItem(IDENTITY_KEY, JSON.stringify(saved));
    return true;
  } catch {
    return false;
  }
}

/** Whose record it is: this pair's, maybe this pair's, or (null) that of other earbuds. */
function ownerOf(saved: SavedIdentity, { info }: IdentitySession): "same" | "maybe" | null {
  if (saved.project && saved.project !== projectOf(info)) return null;
  // A package that brings a serial number brings a model number with it.
  if (saved.project && saved.modelNumber !== info.modelNumber && !isFromPackage(info.serial)) return null;
  if (saved.serial && saved.serial === info.serial) return "same";
  return tellsApart(info.serial) ? null : "maybe";
}

/** What of this record is still reset, judged by the values of now. */
export function identityDrift(
  saved: SavedIdentity | null,
  currentName: string | null,
  currentSerial: string | null,
): Identity | null {
  if (!saved?.after) return null;
  const { name = null, serial = null } = resetValues<Identity>(
    { name: saved.name, serial: saved.serial },
    saved.after,
    { name: currentName, serial: currentSerial },
  );
  return name || serial ? { name, serial } : null;
}

/** Stores the name and serial number a pair has, right before an update is installed. */
export function rememberIdentity(session: IdentitySession): void {
  const project = projectOf(session.info);
  if (session.kind === "demo" || !project) return;
  const now = { ...identityOf(session), samePair: true };
  const old = read();
  const owner = old && ownerOf(old, session);
  // An earlier update reset the name and the owner has not put it back: that one still counts.
  let after = owner === "same" ? (old?.after?.samePair ? old.after : now) : undefined;
  // A long serial is useful only for matching. A shared package serial alone cannot
  // tie it to a different name. Writable serials still need recovery after a rename.
  const matchingOnly = old?.serial && old.serial.length > SERIAL_MAX_LEN;
  if (owner === "maybe" && old?.after && usableSerial(now.serial) && !old.notThese?.includes(now.name ?? "")) {
    // Accept either end of an interrupted rename. A third name could be a different pair.
    if (!matchingOnly || (now.name && (now.name === old.name || now.name === old.after.name))) after = old.after;
  }
  const lost = old && after ? identityDrift({ ...old, after }, now.name, now.serial) : null;
  const name = lost?.name ?? (isFactoryName(now.name) ? null : now.name);
  const serial = tellsApart(now.serial) ? now.serial : (lost?.serial ?? null);
  savedOn = session.id;
  // Nothing here to put back. An older record may still be worth asking about.
  if (!name && !serial) return;
  write({ name, serial, savedAt: Date.now(), project, modelNumber: session.info.modelNumber });
}

/**
 * The record of this pair, on a later connection than the one that was updated. The first
 * of those settles what the update reset, and drops the record when it reset nothing.
 */
export function loadIdentity(session: IdentitySession): IdentityOffer | null {
  if (session.kind === "demo" || session.id === savedOn) return null;
  const saved = read();
  const owner = saved && ownerOf(saved, session);
  const { bluetoothName } = session.info;
  // Without a name the first look would be incomplete: leave it to the next connection.
  if (!saved || !owner || !bluetoothName) return null;
  const samePair = owner === "same";
  if (!samePair && saved.notThese?.includes(bluetoothName)) return null;
  let persisted = JSON.stringify(saved);
  // What a pair reported that may have been another one does not count for the right one.
  if (!saved.after || (samePair && !saved.after.samePair)) {
    saved.after = { ...identityOf(session), samePair };
    if (write(saved)) persisted = JSON.stringify(saved);
  }
  // Keep long serials for matching across updates, but never offer a write setSerial rejects.
  const serial = saved.serial && saved.serial.length > SERIAL_MAX_LEN ? null : saved.serial;
  const finish: IdentityOffer["finish"] = (result) => {
    // Check for a newer backup after the device write. localStorage has no atomic
    // compare-and-set, so another tab can still write between this check and the update.
    if (JSON.stringify(read()) !== persisted) return;
    // The owner confirmed this pair before restoring the name. A later connection
    // with its original serial must not reopen that decision.
    if (result === "restored" && !samePair && serial !== saved.serial && saved.after) {
      write({ ...saved, after: { ...saved.after, name: saved.name, samePair: true } });
    } else {
      clearIdentity();
    }
  };
  const offer = { ...saved, serial, samePair, finish };
  if (identityDrift(offer, saved.after.name, saved.after.serial)) return offer;
  if (samePair) clearIdentity();
  return null;
}

/** The owner said that this record is about other earbuds. It waits for those. */
export function notThisIdentity({ info }: IdentitySession): void {
  const saved = read();
  if (!saved || !info.bluetoothName) return;
  // The first look was at the wrong pair.
  write({ ...saved, after: undefined, notThese: [...(saved.notThese ?? []), info.bluetoothName] });
}

function clearIdentity(): void {
  try {
    localStorage.removeItem(IDENTITY_KEY);
  } catch {
    /* ignore */
  }
}
