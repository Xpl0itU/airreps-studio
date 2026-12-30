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

const S865_ULTRA = /^V?310\.1\.865\.10\.ULTRA\b/i;
const S865_CUSTOM = /^V?310\.1\.865\.10\.CUSTOM\b/i;
const S705_ULTRA_17 = /^V?310\.1\.705\.59\.ULTRA\.v1\.[7-9](\.\d+|T\d+)\b/i;
const S705_CUSTOM = /^V?310\.1\.705\.59\.CUSTOM\b/i;

/** Both earbuds (the partner too, when its version is known) match `one`. */
function everySide(
  one: (v: string) => boolean,
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  if (!one((firmwareVersion ?? "").trim())) return false;
  return !partnerFirmwareVersion?.trim() || one(partnerFirmwareVersion.trim());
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
  return everySide((v) => S865_ULTRA.test(v), firmwareVersion, partnerFirmwareVersion);
}

/**
 * True for the fork's own S865 .CUSTOM builds, any generation. The gate function ULTRA
 * patches at `0x08263b0c` returns enabled unconditionally in .CUSTOM too — as a native
 * source form, one of the build's founding feature changes (docs/custom-firmware.md) —
 * so `0xFB00 = 0x01` activates AACP `0x1D` Accessory Info cleanly in the same way.
 */
export function isS865CustomFirmware(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  return everySide((v) => S865_CUSTOM.test(v), firmwareVersion, partnerFirmwareVersion);
}

/** One S865 earbud at a time: ULTRA or .CUSTOM, either carries the gate change. */
export function isS865RepairableFirmware(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  return everySide((v) => S865_ULTRA.test(v) || S865_CUSTOM.test(v), firmwareVersion, partnerFirmwareVersion);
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
  return everySide((v) => S705_ULTRA_17.test(v), firmwareVersion, partnerFirmwareVersion);
}

/**
 * True for the fork's own S705 .CUSTOM builds, any generation: the same gate change as
 * ULTRA (the `0x0825fd84` gate function returns enabled unconditionally, a native source
 * form — docs/custom-firmware.md), so the switch takes fully. What .CUSTOM does not
 * carry is ULTRA v1.7.0's identity-record loading: the records are loaded by the stock
 * code, so `identityRules` sends no defaults for missing records there and the repair
 * keeps its stock gate — every record the firmware needs must be present and fit.
 */
export function isS705CustomFirmware(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  return everySide((v) => S705_CUSTOM.test(v), firmwareVersion, partnerFirmwareVersion);
}

/** One S705 earbud at a time: ULTRA v1.7.0 or later, or .CUSTOM — a mixed pair is fine. */
export function isS705RepairableFirmware(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  return everySide((v) => S705_ULTRA_17.test(v) || S705_CUSTOM.test(v), firmwareVersion, partnerFirmwareVersion);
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
  const check = input.project === "S705" ? isS705RepairableFirmware : isS865RepairableFirmware;
  return check(input.firmwareVersion, input.partnerFirmwareVersion);
}

/** Whether to say unasked that Apple mode is off: it hides features here, and Studio can switch it on. */
export function appleModeWorthAHint(
  project: string | null | undefined,
  firmwareVersion: string | null | undefined,
): boolean {
  return appleModeHidesFeatures(project) && repairFirmwareOk({ project, firmwareVersion });
}

/** The fork's name for the same gate, kept for its tests and callers. */
export const canRepairAppleModeOn = appleModeWorthAHint;
