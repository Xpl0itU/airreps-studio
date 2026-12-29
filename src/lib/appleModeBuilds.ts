/**
 * Which TB earbuds can have their Apple mode switched off, and on which firmware Studio can
 * switch it on. Apart from the check itself (`iphoneIdentity.ts`), because Studio asks this as
 * soon as earbuds connect and the check only runs on the iPhone page.
 */

/**
 * AB157x projects the finding is verified for. Here a switched-off Apple mode can hide features
 * such as Live Translation, so Studio looks at it on every connection and says so unasked.
 */
const HIDES_FEATURES: ReadonlySet<string> = new Set(["S865", "S705"]);

export const appleModeHidesFeatures = (project: string | null | undefined): boolean =>
  project != null && HIDES_FEATURES.has(project);

/**
 * The one version of the Pro 2 V5.2 TB (S505) this is known for, in both spellings. The official
 * build, ours with chimes and the one with iCloud Connect share the code behind the switch. On a
 * real pair two iPhones showed the model and serial number once it was on (#65, comment 8201932513).
 * The number also keeps out the S52, another board that is listed under the same model.
 */
const isS505WithSwitch = (firmwareVersion: string | null | undefined): boolean =>
  /^V?(31|310)\.6\.505\.190(?!\d)/i.test((firmwareVersion ?? "").trim());

/** Whether the check applies to a device, by its FlyCC project and what it runs. */
export function iphoneIdentityCheckApplies(
  project: string | null | undefined,
  firmwareVersion?: string | null,
): boolean {
  return appleModeHidesFeatures(project) || (project === "S505" && isS505WithSwitch(firmwareVersion));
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

/**
 * Whether Studio can switch Apple mode on with this firmware. On the S505 nobody can ask for the
 * version of the second earbud: it keeps none in `0xFC06`.
 */
export function repairFirmwareOk(input: {
  project: string | null | undefined;
  firmwareVersion: string | null | undefined;
  partnerFirmwareVersion?: string | null;
}): boolean {
  if (input.project === "S505") return isS505WithSwitch(input.firmwareVersion);
  const check = input.project === "S705" ? isS705RepairableUltra : isS865UltraFirmware;
  return check(input.firmwareVersion, input.partnerFirmwareVersion);
}

/** Whether to say unasked that Apple mode is off: it hides features here, and Studio can switch it on. */
export function appleModeWorthAHint(
  project: string | null | undefined,
  firmwareVersion: string | null | undefined,
): boolean {
  return appleModeHidesFeatures(project) && repairFirmwareOk({ project, firmwareVersion });
}
