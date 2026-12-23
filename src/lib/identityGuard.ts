/**
 * Keeps the earbuds' identity across firmware updates.
 *
 * Official 865.10 ships NVDM defaults that overwrite the Bluetooth name
 * (NVKEY 0xF203 / 0xF202 / 0x3901 → "cc ultimate") when the update installs,
 * and older builds are known to wipe the serial too. Studio stores what the
 * buds were called right before an update and offers a one-click restore the
 * next time they connect.
 */

const KEY = "studio.identityBeforeUpdate";

/** Names that firmware installs write as defaults. Never worth "restoring". */
const FACTORY_NAMES = ["cc ultimate", "cc pro max", "cc ultra max"];

export interface SavedIdentity {
  name: string | null;
  serial: string | null;
  savedAt: number;
}

export function isFactoryName(name: string | null | undefined): boolean {
  if (typeof name !== "string" || !name) return true;
  return FACTORY_NAMES.includes(name.trim().toLowerCase());
}

export function rememberIdentity(name: string | null, serial: string | null): void {
  const keepName = isFactoryName(name) ? null : name;
  if (!keepName && !serial) {
    // Otherwise the restore offer may still point to a previous device.
    clearIdentity();
    return;
  }
  try {
    const value: SavedIdentity = { name: keepName, serial, savedAt: Date.now() };
    localStorage.setItem(KEY, JSON.stringify(value));
  } catch {
    // storage unavailable (private mode) — restore offer just won't appear
  }
}

export function loadIdentity(): SavedIdentity | null {
  try {
    const raw = localStorage.getItem(KEY);
    if (!raw) return null;
    const v = JSON.parse(raw) as SavedIdentity;
    // Offers older than 30 days are stale (different buds, long-forgotten update).
    if (!v.savedAt || Date.now() - v.savedAt > 30 * 24 * 3600 * 1000) return null;
    return v;
  } catch {
    return null;
  }
}

export function clearIdentity(): void {
  try {
    localStorage.removeItem(KEY);
  } catch {
    /* ignore */
  }
}

/** What differs between the saved identity and what the buds report now. */
export function identityDrift(
  saved: SavedIdentity | null,
  currentName: string | null,
  currentSerial: string | null,
): { name: string | null; serial: string | null } | null {
  if (!saved) return null;
  // Older snapshots can contain factory names recognized by newer Studio versions.
  const name = !isFactoryName(saved.name) && saved.name !== currentName ? saved.name : null;
  const serial = saved.serial && saved.serial !== currentSerial ? saved.serial : null;
  return name || serial ? { name, serial } : null;
}
