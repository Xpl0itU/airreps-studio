import { isCatalogEntryCompatible } from "../lib/fota";
import {
  OFFERED_FIRMWARES,
  SUPPORTED_MODELS,
  WITHHELD_FIRMWARES,
  isFallback,
  runsStartVersion,
  type CommunityFirmwareEntry,
} from "../lib/models";
import type { Subject } from "./subject";

export const SESSION_CHIPSET = {
  "airoha-yfy": "yfy",
  huilian: "huilian",
  "airoha-hr": "hr",
  bluetrum: "bluetrum",
} as const;

/** The same match the Firmware section uses, which takes a TigerBuilder pair without a board for any. */
function fits(f: CommunityFirmwareEntry, s: Subject): boolean {
  if (s.maker === "airoha-yfy" && !s.board) return false;
  const model = SUPPORTED_MODELS.find((m) => m.id === f.modelId);
  return isCatalogEntryCompatible({
    sessionChipset: SESSION_CHIPSET[s.maker],
    connectedProject: s.board,
    connectedHrDeviceType: s.hrProfile,
    connectedHuilianProductMode: s.huilianMode,
    entryChipset: model?.chipset,
    entryProject: f.targetProject ?? model?.yfyProject,
    entryHrDeviceType: f.hrDeviceType,
    entryHuilianProductMode: f.huilianProductMode,
  });
}

/** Everything the catalog lists for this board or model. */
export function listedFor(s: Subject): CommunityFirmwareEntry[] {
  return OFFERED_FIRMWARES.filter((f) => fits(f, s));
}

/** The part of it these earbuds can take: some builds only go on certain versions. */
export function buildsFor(s: Subject): CommunityFirmwareEntry[] {
  return listedFor(s).filter((f) => !s.version || runsStartVersion(f, s.version));
}

/** The model has builds, but each is for one board or version, and this subject names none. */
export function dependsOnVersion(s: Subject): boolean {
  if (s.board || s.hrProfile || s.huilianMode) return false;
  return OFFERED_FIRMWARES.some((f) => !isFallback(f) && s.models.some((m) => m.id === f.modelId));
}

/** Builds that exist but are not offered until someone has confirmed them on real earbuds. */
export function heldBackFor(s: Subject): CommunityFirmwareEntry[] {
  return WITHHELD_FIRMWARES.filter((f) => fits(f, s));
}
