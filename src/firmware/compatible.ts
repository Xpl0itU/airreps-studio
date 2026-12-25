import { describeSession } from "../deviceView";
import type { MessageKey } from "../i18n";
import { getFlyccFotaUrls } from "../lib/airohaProject";
import { isCatalogEntryCompatible, updateWipesSounds } from "../lib/fota";
import { getBullSuperOtaLookup } from "../lib/hrFota";
import { projectOf, usableSerial } from "../lib/identityGuard";
import { OFFERED_FIRMWARES, type CommunityFirmwareEntry } from "../lib/models";
import type { Session } from "../session";
import { modelOf } from "./builds";

/** What the connected earbuds say they are, in the terms the catalog is locked to. */
export interface PairFacts {
  /** TigerBuilder: project code, such as S865. */
  project: string | null;
  /** HR: board profile. */
  hrDeviceType: string | null;
  /** Huilian: product mode. */
  huilianProductMode: string | null;
}

export function pairFacts(session: Session | null): PairFacts {
  const facts: PairFacts = { project: null, hrDeviceType: null, huilianProductMode: null };
  if (session?.chipset === "yfy") {
    const { firmwareVersion, fotaCompany } = session.info;
    facts.project = firmwareVersion ? (getFlyccFotaUrls(firmwareVersion, fotaCompany)?.project ?? null) : null;
  } else if (session?.chipset === "hr") {
    facts.hrDeviceType = getBullSuperOtaLookup(session.info.otaVersion)?.deviceType ?? null;
  } else if (session?.chipset === "huilian") {
    facts.huilianProductMode = session.info.productModel?.trim() || null;
  }
  return facts;
}

/**
 * The firmware version the earbuds report. Bluetrum earbuds only say it when asked for it on
 * the "get ready" page; until then `firmwareVersion` names their equalizer, not their firmware.
 */
export function reportedVersion(session: Session): string | null {
  if (session.chipset === "bluetrum") return session.info.fot?.versionLabel ?? null;
  return describeSession(session).firmware;
}

/** Whether a catalog build is made for the connected earbuds. The rule itself is in `lib/fota`. */
export function fitsPair(session: Session | null, entry: CommunityFirmwareEntry): boolean {
  const facts = pairFacts(session);
  const model = modelOf(entry.modelId);
  return isCatalogEntryCompatible({
    sessionChipset: session?.chipset ?? null,
    connectedProject: facts.project,
    connectedHrDeviceType: facts.hrDeviceType,
    connectedHuilianProductMode: facts.huilianProductMode,
    entryChipset: model?.chipset,
    entryProject: entry.targetProject ?? model?.yfyProject,
    entryHrDeviceType: entry.hrDeviceType,
    entryHuilianProductMode: entry.huilianProductMode,
  });
}

/** An update would erase the sounds of these earbuds for good, so Studio installs none. */
export const updatesEraseSounds = (session: Session | null): boolean => updateWipesSounds(pairFacts(session).project);

/**
 * What an update does with name and settings. The copy Studio keeps of them belongs to a serial
 * number: without one nothing tells this pair from another.
 */
export function resetsText(session: Session): MessageKey | null {
  if (session.chipset !== "yfy") return null;
  const keepsCopy = session.kind === "demo" || (projectOf(session.info) !== null && usableSerial(session.info.serial));
  return keepsCopy ? "fw.status.resets" : "fw.status.resetsNoCopy";
}

export function buildsForPair(session: Session | null): CommunityFirmwareEntry[] {
  return session && !updatesEraseSounds(session) ? OFFERED_FIRMWARES.filter((b) => fitsPair(session, b)) : [];
}
