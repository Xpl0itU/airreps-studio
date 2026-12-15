/**
 * Our custom firmware — the independent whole-segment source build
 * (stock firmware + this repo's source; no ULTRA artifact is a
 * build input) — as catalog entries for the Firmware tab.
 *
 * Everything here is derived from the build manifest
 * (src/lib/custom-manifest.json, the byte-identical twin of
 * public/firmware/custom/manifest.json). Both files are written by
 * scripts/build_custom_firmware.py from the actual build + audit
 * outputs; nothing in this module is hand-maintained copy, so the
 * listing the UI shows cannot drift from the packages it offers.
 * The build script is the manifest's only writer.
 */
import manifestJson from "./custom-manifest.json";
import type { CommunityFirmwareEntry } from "./models";

export interface CustomSegmentFingerprint {
  addr: number;
  length: number;
  sha256: string;
}

export interface CustomBootTrace {
  instructions: number;
  cycles: number;
  stopReason: string;
  pc: string;
}

export interface CustomModelAudit {
  roundTripExact: boolean | null;
  headerSha256Valid: boolean | null;
  segmentSha256Recomputed: boolean | null;
  stockConfinementPass: boolean | null;
  changeSetRegions: number | null;
  cm4DiffVsStockRanges: number | null;
  cm4DiffVsStockBytes: number | null;
  cm4DiffRangesOutsideChangeSet: number | null;
  nvdmRecordDiffVsStock: string[] | null;
  rofsFiles: number | null;
  rofsOurFiles: number | null;
  rofsAdoptedFiles: number | null;
  rofsAdoptionSource: string | null;
  mpHarnessChecks: number | null;
  mpHarnessPass: boolean | null;
  bootTraceMatchesStock: boolean | null;
  bootTrace: CustomBootTrace | null;
  bootTraceStock: CustomBootTrace | null;
}

export interface CustomModelManifest {
  model: string;
  modelId: string;
  entryId: string;
  stockVersion: string;
  versionTag: string;
  chip: string;
  file: string;
  packageBytes: number | null;
  packageSha256: string | null;
  headerSha256: string | null;
  segments: {
    cm4: CustomSegmentFingerprint;
    rofs: CustomSegmentFingerprint;
    dsp0Sha256: string | null;
    nvdmSha256: string | null;
  };
  audit: CustomModelAudit;
}

export interface CustomManifest {
  schema: number;
  kind: string;
  name: string;
  tagSuffix: string;
  status: string;
  auditStatus: string;
  builtBy: string;
  features: string[];
  changes: { title: string; items: string[] }[];
  models: CustomModelManifest[];
  followUps: string[];
}

export const CUSTOM_MANIFEST = manifestJson as unknown as CustomManifest;

/** The full changes listing, rendered by the Firmware tab from the manifest. */
export const CUSTOM_CHANGES = CUSTOM_MANIFEST.changes;

/** The one honest status line shown wherever the custom build is offered. */
export const CUSTOM_STATUS_LINE = CUSTOM_MANIFEST.status;

/** True only when the last build's full audit (incl. boot trace) passed. */
export const CUSTOM_AUDIT_VERIFIED = CUSTOM_MANIFEST.auditStatus === "verified";

export function customModelManifest(
  entryId: string,
): CustomModelManifest | null {
  return CUSTOM_MANIFEST.models.find((m) => m.entryId === entryId) ?? null;
}

export const CUSTOM_FIRMWARE_ENTRIES: CommunityFirmwareEntry[] =
  CUSTOM_MANIFEST.models.map((m) => ({
    id: m.entryId,
    modelId: m.modelId,
    version: `${m.versionTag} (Custom source-built firmware)`,
    chip: m.chip,
    channel: "community-mod",
    notes:
      `Our own firmware for the ${m.model}, built from the stock ` +
      `firmware and this repo's decompiled source tree (whole-segment ` +
      `source build) — our own implementations of the feature set ` +
      `(no ULTRA code is a build input), MagicPairing iCloud Connect, ` +
      `our F3/F5 MagicPairing fixes, the P1–P6 any-device pairing ` +
      `work, and the ULTRA v1.7.0 chime set, adopted as data under ` +
      `the maintainer's adoption rule. ${CUSTOM_MANIFEST.status}`,
    sha256: m.headerSha256 ?? undefined,
    activePartitions: {
      cm4: m.segments.cm4,
      rofs: m.segments.rofs,
    },
    bundledUrl: `./firmware/custom/${m.file}?v=${(m.headerSha256 ?? "pending").slice(0, 8)}`,
    features: CUSTOM_MANIFEST.features,
  }));

const CUSTOM_IDS = new Set(CUSTOM_FIRMWARE_ENTRIES.map((e) => e.id));

export function isCustomFirmwareEntry(
  entry: CommunityFirmwareEntry,
): boolean {
  return CUSTOM_IDS.has(entry.id);
}
