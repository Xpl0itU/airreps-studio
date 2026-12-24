/**
 * Keeps the earbuds' identity across firmware updates.
 *
 * Official 865.10 ships NVDM defaults that overwrite the Bluetooth name
 * (NVKEY 0xF203 / 0xF202 / 0x3901 → "cc ultimate") when the update installs,
 * and older builds are known to wipe the serial too. Studio stores what the
 * earbuds were called right before an update and offers to put it back.
 *
 * The offer must never blame an update for what the owner did, or show up for another
 * pair. So the record belongs to one pair, and the first connection after the update
 * settles what was reset: a value the owner changes later is theirs.
 */

import { extractProjectCode } from "./fota";
import type { DeviceInfo } from "./yfy";

const KEY = "studio.identityBeforeUpdate";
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

export interface SavedIdentity extends Identity {
  savedAt: number;
  project: string;
  modelNumber: string | null;
  /** What the earbuds reported on the first connection after the update. */
  after?: Identity;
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
    const saved = JSON.parse(localStorage.getItem(KEY) ?? "null") as SavedIdentity | null;
    // Records from before Studio 2 name no pair, so nobody can tell whose they are.
    if (!saved?.savedAt || !saved.project || !usableSerial(saved.serial)) return null;
    return Date.now() - saved.savedAt > MAX_AGE_MS ? null : saved;
  } catch {
    return null;
  }
}

function write(saved: SavedIdentity): void {
  try {
    localStorage.setItem(KEY, JSON.stringify(saved));
  } catch {
    // Storage unavailable (private mode): the offer just won't appear.
  }
}

/** Same model, and the same serial unless the update left none. */
function isPairOf(saved: SavedIdentity, { info }: IdentitySession): boolean {
  return (
    saved.project === projectOf(info) &&
    saved.modelNumber === info.modelNumber &&
    (!usableSerial(info.serial) || info.serial === saved.serial)
  );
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

/**
 * Stores the name and serial number a pair had before an update. Call it once the update
 * was installed: a stopped one resets nothing.
 */
export function rememberIdentity(session: IdentitySession): void {
  const project = projectOf(session.info);
  const { name, serial } = identityOf(session);
  if (session.kind === "demo" || !project || !usableSerial(serial)) return;
  const old = read();
  // An earlier update reset the name and the owner has not put it back: that one still counts.
  const lost =
    old && isPairOf(old, session)
      ? identityDrift({ ...old, after: old.after ?? { name, serial } }, name, serial)
      : null;
  write({
    name: lost?.name ?? (isFactoryName(name) ? null : name),
    serial,
    savedAt: Date.now(),
    project,
    modelNumber: session.info.modelNumber,
  });
  savedOn = session.id;
}

/**
 * The record of this pair, on a later connection than the one that was updated. The first
 * of those settles what the update reset, and drops the record when it reset nothing.
 */
export function loadIdentity(session: IdentitySession): SavedIdentity | null {
  if (session.kind === "demo" || session.id === savedOn) return null;
  const saved = read();
  // Without a name the first look would be incomplete: leave it to the next connection.
  if (!saved || !isPairOf(saved, session) || !session.info.bluetoothName) return null;
  if (!saved.after) {
    saved.after = identityOf(session);
    write(saved);
  }
  if (identityDrift(saved, saved.after.name, saved.after.serial)) return saved;
  clearIdentity();
  return null;
}

export function clearIdentity(): void {
  try {
    localStorage.removeItem(KEY);
  } catch {
    /* ignore */
  }
}
