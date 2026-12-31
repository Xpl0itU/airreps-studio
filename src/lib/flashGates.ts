/**
 * Routing and refusal rules for the TigerBuilder (FlyCC) flash card.
 *
 * The card can reach four different flashers. Which one runs used to be decided inline by
 * a chain of fallbacks, and two of those fallbacks wrote the wrong image:
 *
 *   - a single side-specific file on dual AB156x buds was written to both buds;
 *   - a single image on the dual-cup H25 took the single-unit path and updated one cup.
 *
 * `planYfyFlash` makes the decision explicit and refuses instead of falling through.
 * It is pure so every refusal can be tested without a device. A refusal is a code, not a
 * sentence: the screen owns the wording, because it also knows what the owner can do about it.
 *
 * It also refuses the one transport that has failed in the field: a firmware write over
 * Web Bluetooth from an iPhone or iPad (Bluefy). See `"ble-ios"` below.
 */

import type { BatterySnapshot } from "./battery";
import type { HostOs } from "./connectGuidance";
import { FlashError } from "./flashText";
import type { FlyccOtaCheckResult } from "./otaClient";
import {
  detectFotaSideHint,
  updateWipesSounds,
  type AirohaChipFamily,
  type FotaPackageInfo,
  type FotaProjectMatch,
} from "./fota";
import { isDualCupProject } from "./airohaProject";

export { isDualCupProject } from "./airohaProject";

export type YfyFlashRoute =
  /** Left and right images, each written to its own bud or cup (`flashHr1562TwsFota`). */
  | "left-right-pair"
  /** One image on a single-chip headset (`flashSingleFota`). */
  | "single-unit"
  /** One side-neutral image written to both AB156x buds (`flashHr1562TwsFota`). */
  | "same-image-both-buds"
  /** One unified AB157x image mirrored by the agent (`flashTwsFota`). */
  | "tws";

export type YfyFlashRefusal =
  /**
   * Firmware write over Web Bluetooth LE from iOS or iPadOS (Bluefy). A real report shows the
   * earbuds stop answering about 30% into the page writes, the cancel goes unanswered, and
   * the earbuds then no longer connect to Studio. Settings and EQ over BLE
   * are unaffected; only the 1.6 MB write is blocked.
   */
  | "ble-ios"
  | "dual-cup-needs-pair"
  | "dual-cup-needs-partner"
  | "pair-needs-partner"
  | "side-specific-file"
  /** A build that is deliberately not offered until it is confirmed on hardware. */
  | "withheld-build"
  /** A tester build, or another one with `startVersions`, on a device that runs none of those. */
  | "tester-other-version"
  /** Readiness preflight: the package does not advance past the version the buds already run. */
  | "offer-not-newer"
  /** Readiness preflight: a resumable pending session holds a different version than the package. */
  | "pending-version-conflict"
  /** Readiness preflight: a bud's charge is below the configured floor. */
  | "charge-too-low"
  /** Readiness preflight: a battery snapshot was supplied but no bud level could be read from it. */
  | "charge-unknown";

export interface YfyFlashPlanInput {
  /** Project the connected device reports, or null when it could not be read. */
  deviceProject: string | null;
  /** Project the loaded package is for (version TLV, else filename hint). */
  packageProject: string | null;
  isMaxHeadset: boolean;
  isDeviceAb1562: boolean;
  partnerLinked: boolean;
  /** True when a verified left + right pair is loaded. */
  hasLeftRightPair: boolean;
  /** Name of the single loaded file (ignored when a pair is loaded). */
  fileName: string | null;
  pkg: Pick<FotaPackageInfo, "version" | "targetBoard"> | null;
  /** True when the loaded image is on the catalog's withheld list (`isWithheldFirmwareSha`). */
  packageWithheld?: boolean;
  /** For a build with `startVersions` (`limitedBuildForSha`): does the device run one of them? */
  testerBaseOk?: boolean;
  /** How Studio is connected to the earbuds. Left out in tests that do not care. */
  transport?: "webserial" | "webbluetooth" | "bridge" | "demo" | "emulator" | null;
  /** The host the page runs on (`detectHostOs()`). Left out when unknown. */
  hostOs?: HostOs | null;
  /** Readiness preflight: version the connected buds report running. Left out = leg skipped. */
  deviceVersion?: string | null;
  /**
   * Readiness preflight: version of a resumable pending session (the staged package a
   * `fotaResume` continuation would finish), or null when none is pending. Left out = leg skipped.
   */
  pendingVersion?: string | null;
  /**
   * Readiness preflight: latest battery snapshot. Left out = charge leg skipped; supplied
   * with no readable bud level = `charge-unknown`.
   */
  battery?: Pick<
    BatterySnapshot,
    "batteryLeft" | "batteryRight" | "batteryAgent" | "batteryPartner"
  > | null;
  /** Readiness preflight: charge floor in percent. Defaults to `DEFAULT_MIN_FLASH_CHARGE_PERCENT`. */
  minChargePercent?: number;
}

/**
 * Charge floor for the readiness preflight, in percent. A chosen Studio default:
 * update readiness is charge-dependent (the case firmware gates its own update offers
 * on charging state), but no TB number is evidenced, so this is Studio's own
 * conservative pick, configurable per plan via `minChargePercent`.
 */
export const DEFAULT_MIN_FLASH_CHARGE_PERCENT = 50;

/** Leading dotted-numeric part plus the suffix after it (`.ULTRA`, `.CUSTOM.v5`, …). */
function splitVersion(version: string | null | undefined): { parts: number[]; suffix: string } | null {
  const m = /^\s*V?(\d+(?:\.\d+)*)(.*)$/i.exec(version ?? "");
  if (!m) return null;
  return { parts: m[1].split(".").map(Number), suffix: m[2].trim().toLowerCase() };
}

/**
 * -1/0/1 by dotted-numeric parts (missing parts count as 0), or null when either side
 * has no readable number. Equal numbers with different suffixes are different builds
 * of the same base (a `.CUSTOM` package over the stock build of the same number):
 * `sameBuild` is what tells them apart.
 */
function compareVersions(
  a: string | null | undefined,
  b: string | null | undefined,
): { order: number; sameBuild: boolean } | null {
  const va = splitVersion(a);
  const vb = splitVersion(b);
  if (!va || !vb) return null;
  const len = Math.max(va.parts.length, vb.parts.length);
  for (let i = 0; i < len; i++) {
    const d = (va.parts[i] ?? 0) - (vb.parts[i] ?? 0);
    if (d !== 0) return { order: Math.sign(d), sameBuild: false };
  }
  return { order: 0, sameBuild: va.suffix === vb.suffix };
}

/** Lowest readable bud level in a snapshot: left/right when known, else agent/partner. */
function lowestBudCharge(
  battery: YfyFlashPlanInput["battery"],
): number | null {
  if (!battery) return null;
  const levels = [battery.batteryLeft, battery.batteryRight].filter(
    (n): n is number => n !== null && n !== undefined,
  );
  const fallback = levels.length
    ? levels
    : [battery.batteryAgent, battery.batteryPartner].filter(
        (n): n is number => n !== null && n !== undefined,
      );
  return fallback.length ? Math.min(...fallback) : null;
}

export type YfyFlashPlan =
  | { ok: true; route: YfyFlashRoute; dualCup: boolean }
  | {
      ok: false;
      refusal: YfyFlashRefusal;
      dualCup: boolean;
      /** Side the single file is for, when `refusal` is `side-specific-file`. */
      side?: "left" | "right";
    };

/** True for a firmware write that would go over Web Bluetooth from iOS or iPadOS. */
export function isBleFlashOnIos(
  input: Pick<YfyFlashPlanInput, "transport" | "hostOs">,
): boolean {
  return input.transport === "webbluetooth" && input.hostOs === "ios";
}

export function planYfyFlash(input: YfyFlashPlanInput): YfyFlashPlan {
  // Either side naming a dual-cup project is enough: during a recovery the device may not
  // report a project at all, and then the package is the only thing that says "H25".
  const dualCup =
    isDualCupProject(input.deviceProject) ||
    isDualCupProject(input.packageProject);

  if (isBleFlashOnIos(input)) {
    return {
      ok: false,
      refusal: "ble-ios",
      dualCup,
    };
  }
  if (input.packageWithheld) {
    return {
      ok: false,
      refusal: "withheld-build",
      dualCup,
    };
  }
  if (input.testerBaseOk === false) {
    return {
      ok: false,
      refusal: "tester-other-version",
      dualCup,
    };
  }
  // Readiness preflight (PF-3): refusal-only, in front of the routes below. Each leg
  // runs only when its input was supplied, so existing callers keep their behaviour.
  // A pending session for a different version blocks a new offer; a pending session
  // for this package is the resume case and passes.
  if (input.pendingVersion !== undefined && input.pkg?.version) {
    const vsPending = compareVersions(input.pkg.version, input.pendingVersion);
    if (vsPending && !vsPending.sameBuild) {
      return { ok: false, refusal: "pending-version-conflict", dualCup };
    }
  }
  // An offer that does not advance past what the buds already run is denied, not
  // written again. Unreadable versions skip the leg: some buds report none, and the
  // tester eligibility refusal above already covers the builds that name a base.
  if (input.deviceVersion !== undefined && input.pkg?.version) {
    const vsCurrent = compareVersions(input.pkg.version, input.deviceVersion);
    if (vsCurrent && (vsCurrent.order < 0 || vsCurrent.sameBuild)) {
      return { ok: false, refusal: "offer-not-newer", dualCup };
    }
  }
  if (input.battery !== undefined) {
    const lowest = lowestBudCharge(input.battery);
    if (lowest === null) {
      return { ok: false, refusal: "charge-unknown", dualCup };
    }
    if (lowest < (input.minChargePercent ?? DEFAULT_MIN_FLASH_CHARGE_PERCENT)) {
      return { ok: false, refusal: "charge-too-low", dualCup };
    }
  }
  if (dualCup && !input.hasLeftRightPair) {
    return {
      ok: false,
      refusal: "dual-cup-needs-pair",
      dualCup,
    };
  }
  if (dualCup && !input.partnerLinked) {
    return {
      ok: false,
      refusal: "dual-cup-needs-partner",
      dualCup,
    };
  }
  if (input.hasLeftRightPair) {
    if (!input.partnerLinked) {
      return {
        ok: false,
        refusal: "pair-needs-partner",
        dualCup,
      };
    }
    return { ok: true, route: "left-right-pair", dualCup };
  }
  if (input.isMaxHeadset) {
    return { ok: true, route: "single-unit", dualCup };
  }
  if (input.isDeviceAb1562) {
    // Checked whether or not the partner answers: a one-sided file is never a
    // candidate for a single-file flash of a two-bud AB156x set.
    const side = detectFotaSideHint(input.fileName, input.pkg);
    if (side) {
      return {
        ok: false,
        refusal: "side-specific-file",
        dualCup,
        side,
      };
    }
    if (input.partnerLinked) {
      return { ok: true, route: "same-image-both-buds", dualCup };
    }
  }
  // The unified image is mirrored to both buds, so an unlinked partner here would
  // leave one bud behind — the same refusal the pair and AB156x routes already give.
  if (!input.partnerLinked) {
    return { ok: false, refusal: "pair-needs-partner", dualCup };
  }
  return { ok: true, route: "tws", dualCup };
}

/**
 * Which project stands for the connected device when its chip family has to come from the
 * project table. In order: the project its version string names; the project the model
 * check resolved (it also reads the company tag, which is all some devices report); and,
 * only during a typed recovery, the project the owner confirmed.
 */
export function deviceProjectForChipCheck(input: {
  connectedProject: string | null;
  projectMatch: Pick<
    FotaProjectMatch,
    "deviceProject" | "pkgProject" | "viaRecoveryOverride"
  > | null;
}): string | null {
  const { connectedProject, projectMatch } = input;
  return (
    connectedProject ??
    projectMatch?.deviceProject ??
    (projectMatch?.viaRecoveryOverride ? projectMatch.pkgProject : null)
  );
}

/**
 * The "Target chip matches" check. The device family comes from `resolveDeviceChipFamily`,
 * so it reflects what the device reported or the project it reported, never a display label.
 *
 *   - AB156x device: the package must be tagged AB156x, or carry no chip tag at all but be a
 *     valid Airoha image (older AB1562 packages omit the tag);
 *   - single-chip headset whose family is not known: any valid Airoha image;
 *   - everything else: the package must be tagged AB1571.
 */
export function isPackageChipAccepted(input: {
  deviceFamily: AirohaChipFamily;
  isMaxHeadset: boolean;
  pkg: Pick<
    FotaPackageInfo,
    "chipFamily" | "isAirohaFotaCompatible" | "isAB1571Compatible"
  > | null;
}): boolean {
  const { deviceFamily, isMaxHeadset, pkg } = input;
  if (!pkg) return false;
  if (deviceFamily === "AB1562") {
    return (
      pkg.chipFamily === "AB1562" ||
      (pkg.chipFamily === "unknown" && pkg.isAirohaFotaCompatible)
    );
  }
  if (isMaxHeadset) return pkg.isAirohaFotaCompatible;
  return pkg.isAB1571Compatible;
}

export interface LeftRightImages<T> {
  left: T;
  right: T;
}

/**
 * Map a left/right pair onto agent and partner. An unknown side is a refusal: guessing
 * writes one side's image to the other bud.
 */
export function assignLeftRightImages<T>(
  agentSide: "left" | "right" | null,
  pair: LeftRightImages<T>,
  /** The two are the cups of one headset. */
  headset = false,
): {
  agent: T;
  partner: T;
  agentSide: "left" | "right";
  partnerSide: "left" | "right";
} {
  if (!agentSide) {
    throw new FlashError(headset ? "flash.sideUnknown.headset" : "flash.sideUnknown");
  }
  return agentSide === "right"
    ? { agent: pair.right, partner: pair.left, agentSide, partnerSide: "left" }
    : { agent: pair.left, partner: pair.right, agentSide, partnerSide: "right" };
}

/**
 * What a confirmation was given for: one connection and the exact files. A new connection may
 * be another device, so a box ticked before it counts for nothing.
 */
export function confirmationKey(
  sessionId: number | string | null,
  headerSha256: string | null | undefined,
  sides: { left: Uint8Array; right: Uint8Array } | null,
): string {
  const hash = (d: Uint8Array) => Array.from(d.subarray(0, 32), (b) => b.toString(16)).join(".");
  return [sessionId, headerSha256, sides && hash(sides.left), sides && hash(sides.right)].join("|");
}

/**
 * Whether an official update would erase the earbuds' sounds (see `updateWipesSounds`).
 * The maker's server lists a separate sound file next to a left and right pair only for such
 * earbuds, so a project Studio has no record of is caught too.
 */
export function officialUpdateWipesSounds(
  update: Pick<FlyccOtaCheckResult, "project" | "mode" | "files">,
): boolean {
  return (
    updateWipesSounds(update.project) ||
    (update.mode === "dual-lr" && update.files.some((f) => f.role === "filesystem"))
  );
}
