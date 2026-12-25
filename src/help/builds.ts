import type { MessageKey } from "../i18n";
import { isCatalogEntryCompatible } from "../lib/fota";
import {
  OFFERED_FIRMWARES,
  SUPPORTED_MODELS,
  WITHHELD_FIRMWARES,
  runsTesterBase,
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

/** The part of it these earbuds can take: test builds only go on the version they are made for. */
export function buildsFor(s: Subject): CommunityFirmwareEntry[] {
  return listedFor(s).filter((f) => !f.tester || !s.version || runsTesterBase(f, s.version));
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

/** Kept to go back to, or older than what is recommended: nothing to point anybody at. */
export function isFallback(f: CommunityFirmwareEntry): boolean {
  return (
    f.channel === "official" ||
    Boolean(f.advisories?.some((a) => a === "previousRelease" || a === "patchedFallback" || a === "arcadeLoudChimes"))
  );
}

/**
 * "ULTRA v1.7.0" from `V310.1.865.10.ULTRA.v1.7.0 (...)`, or else what the brackets say the build
 * is. It is the English name; `buildLabel` says it in the reader's language.
 */
export function buildName(f: Pick<CommunityFirmwareEntry, "version">): string {
  const about = /\((.+)\)\s*$/.exec(f.version)?.[1] ?? "";
  if (/^ULTRA v\d/.test(about)) return about;
  const release = /\.ULTRA\.v(\d+(?:\.\d+)+)/.exec(f.version)?.[1];
  if (release) return `ULTRA v${release}`;
  return about.split(" · ").at(-1) || f.version;
}

/** What a build does, for every name that is not just "ULTRA" and a number. */
const BUILD_WORDS: Readonly<Record<string, MessageKey>> = {
  "Name Fix": "help.build.name",
  "Chimes Pack": "help.build.chimes",
  "48 kHz AirPods Pro Chime Pack": "help.build.chimesPro",
  "v1.7.0 chimes": "help.build.chimesUltra",
  "Longer chimes": "help.build.longChimes",
  "Chimes + Name": "help.build.chimesName",
  "Longer Chimes + Name": "help.build.longChimesName",
  "iCloud Connect + Chimes": "help.build.icloudChimes",
  "iCloud Connect + Name": "help.build.icloudName",
  "iOS 26/27 pairing": "help.which.ios",
  "iOS 27 Compatibility Patch": "help.which.pairingFix",
};

export function buildLabel(t: (key: MessageKey) => string, name: string): string {
  const words = BUILD_WORDS[name];
  return words ? t(words) : name;
}
