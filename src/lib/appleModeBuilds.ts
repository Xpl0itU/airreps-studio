/**
 * Which TB earbuds can have their Apple mode switched off, and on which firmware Studio can
 * switch it on. Apart from the check itself (`iphoneIdentity.ts`), because Studio asks this as
 * soon as earbuds connect and the check only runs on the iPhone page.
 */

/** FlyCC projects the finding is verified for. Other AB157x models are not offered the check. */
const IPHONE_IDENTITY_PROJECTS: ReadonlySet<string> = new Set(["S865", "S705"]);

/** Whether the check applies to a device, by its resolved FlyCC project. */
export function iphoneIdentityCheckApplies(project: string | null | undefined): boolean {
  return project != null && IPHONE_IDENTITY_PROJECTS.has(project);
}

/**
 * True only for S865 ULTRA builds (where `0x08263b0c` is patched to return 1 so
 * `0xFB00 = 0x01` activates AACP `0x1D` Accessory Info cleanly). Unpatched stock
 * `865.10` returns false and is never offered the one-click repair.
 */
export function isS865UltraFirmware(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  const isUltra = (v: string | null | undefined) =>
    /^V?310\.1\.865\.10\.ULTRA\b/i.test((v ?? "").trim());
  if (!isUltra(firmwareVersion)) return false;
  if (partnerFirmwareVersion && partnerFirmwareVersion.trim() && !isUltra(partnerFirmwareVersion)) {
    return false;
  }
  return true;
}

/**
 * True for S705 ULTRA v1.7.0 and later, test builds included (`v1.7T1`, `v1.9T1`): they all load the
 * identity records with the same code. On official 705.59 the switch alone leaves the earbuds half
 * changed: `0xFB00` is on, but Bluetooth still describes a device that is not from Apple.
 */
export function isS705RepairableUltra(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  const isUltra = (v: string) => /^V?310\.1\.705\.59\.ULTRA\.v1\.[7-9](\.\d+|T\d+)\b/i.test(v.trim());
  if (!isUltra(firmwareVersion ?? "")) return false;
  return !partnerFirmwareVersion?.trim() || isUltra(partnerFirmwareVersion);
}

/** Whether the firmware on both earbuds is one of those, for the given project. */
export function repairFirmwareOk(input: {
  project: string | null | undefined;
  firmwareVersion: string | null | undefined;
  partnerFirmwareVersion?: string | null;
}): boolean {
  const check = input.project === "S705" ? isS705RepairableUltra : isS865UltraFirmware;
  return check(input.firmwareVersion, input.partnerFirmwareVersion);
}

/** Whether Studio can switch Apple mode on for this model and firmware. */
export function canRepairAppleModeOn(
  project: string | null | undefined,
  firmwareVersion: string | null | undefined,
): boolean {
  return iphoneIdentityCheckApplies(project) && repairFirmwareOk({ project, firmwareVersion });
}
