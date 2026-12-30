import type { MessageKey } from "../i18n/en";
import { CUSTOM_FIRMWARE_ENTRIES } from "../lib/customFirmware";
import {
  COMMUNITY_FIRMWARES,
  OFFERED_FIRMWARES,
  SUPPORTED_MODELS,
  readBaseVersion,
  replacementFor,
  runsStartVersion,
  shownVersionAfterUpdate,
  startVersions,
  type AirRepsModelSpec,
  type CommunityFirmwareEntry,
} from "../lib/models";

export const MIN_BATTERY = 20;

/** Steps, ways back and results for the builds under "testers wanted". */
export const TESTER_ISSUE_URL = "https://github.com/airpodsreplicas/airreps-studio/issues/65";

export function modelOf(id: string): AirRepsModelSpec | null {
  return SUPPORTED_MODELS.find((m) => m.id === id) ?? null;
}

export function modelName(id: string): string {
  return modelOf(id)?.name ?? id;
}

/** "V310.1.865.10.ULTRA (Popup + Hi-Fi Chimes)" → code + friendly subtitle. */
export function splitVersion(version: string): {
  code: string;
  subtitle: string | null;
} {
  const m = /^(.*?)\s*\((.+)\)\s*$/.exec(version);
  return m ? { code: m[1], subtitle: m[2] } : { code: version, subtitle: null };
}

/**
 * The name people use for a version: "V310.1.865.8" → "865.8",
 * "V310.1.865.10.ULTRA.v1.7.0 (…)" → "ULTRA 1.7.0". Works on catalog entries, on files and
 * on what the earbuds report. A version in another format stays as it is.
 */
export function shortVersion(version: string): string {
  const { code } = splitVersion(version.trim());
  const hr = /V(\d+)\.iOS27$/i.exec(code);
  if (hr) return `V${hr[1]} iOS 27`;
  if (/^\d{8,}\.ULTRA$/i.test(code)) return code.replace(/\.ULTRA$/i, " ULTRA");
  const m = /^V?\d+\.\d+\.(\d+\.\d+)(?:[._]+(.+))?$/i.exec(code);
  if (!m) return code;
  const [, number, tag = ""] = m;
  if (!tag || /^CC$/i.test(tag)) return number;
  const release = /^ULTRA\.v([\d.]+)(?:T(\d+))?$/i.exec(tag);
  if (release) return `ULTRA ${release[1]}${release[2] ? ` Test ${release[2]}` : ""}`;
  const test = /TST(\d+)$/i.exec(tag);
  if (test) return `${number} Test ${test[1]}`;
  if (/ICLOUD/i.test(tag)) return `${number} iCloud`;
  if (/^ULTRA(_|$)/i.test(tag)) return `${number} ULTRA`;
  return `${number} ${tag}`;
}

/** The version a package names. Official AB156x and HR packages only have a placeholder there. */
export const namedVersion = (version: string | null | undefined): string | null =>
  version && version !== "version_string" ? version : null;

/** What a build is called on screen. Two builds of one model never share a name. */
export const buildLabel = ({ label, version }: Pick<CommunityFirmwareEntry, "label" | "version">): string =>
  label ?? shortVersion(version);

/** Older chips write the same version with 310.6 in the file and 31.6 on the earbuds. */
const sameStyle = (base: string) => base.replace(/^310\.6\./, "31.6.");

/** Two version texts that mean the same thing, whatever their spelling. */
export function sameVersion(a: string | null | undefined, b: string | null | undefined): boolean {
  // Files from the maker end in ".CC"; the earbuds leave that out.
  const norm = (v: string) =>
    sameStyle(splitVersion(v.trim()).code.replace(/^V(?=\d)/i, "").replace(/\.CC$/i, "")).toUpperCase();
  return Boolean(a && b && norm(a) === norm(b));
}

/**
 * Whether a build is made from older firmware than the earbuds run. Only an answer when both
 * belong to the same model line; anything else is "unknown", never a guess.
 */
export function compareBaseVersion(
  device: string | null | undefined,
  build: string | null | undefined,
): "older" | "same" | "newer" | "unknown" {
  const parts = (v: string | null | undefined) => {
    const base = readBaseVersion(v);
    const at = base ? base.lastIndexOf(".") : -1;
    return base ? { line: sameStyle(base).slice(0, sameStyle(base).lastIndexOf(".")), n: Number(base.slice(at + 1)) } : null;
  };
  const from = parts(device);
  const to = parts(build);
  if (!from || !to || from.line !== to.line) return "unknown";
  return to.n === from.n ? "same" : to.n < from.n ? "older" : "newer";
}

/** The numbers to name in the warning about an older base, or null when there is nothing to warn about. */
export function olderBase(
  device: string | null | undefined,
  build: string | null | undefined,
): { from: string; to: string } | null {
  if (compareBaseVersion(device, build) !== "older") return null;
  const number = (v: string) => (readBaseVersion(v) ?? "").split(".").slice(2).join(".");
  return { from: number(device!), to: number(build!) };
}

export interface BuildGroup {
  key: "recommended" | "official" | "community" | "tester";
  label: MessageKey;
  items: CommunityFirmwareEntry[];
}

/**
 * The catalog as people read it: our pick, the way back to the maker's firmware, the rest.
 * Without `pick` nothing is recommended, for a list with builds for several models.
 */
export function groupBuilds(builds: CommunityFirmwareEntry[], pick = true): BuildGroup[] {
  const picked = (b: CommunityFirmwareEntry) => pick && b.recommended;
  const groups: BuildGroup[] = [
    { key: "recommended", label: "firmware.recommended", items: builds.filter(picked) },
    {
      key: "official",
      label: "firmware.officialStockRevert",
      items: builds.filter((b) => !picked(b) && b.channel === "official"),
    },
    {
      key: "community",
      label: pick ? "firmware.otherCommunityMods" : "fw.build.community",
      items: builds.filter((b) => !picked(b) && b.channel !== "official" && !b.tester),
    },
    { key: "tester", label: "firmware.testerBuilds", items: builds.filter((b) => b.tester) },
  ];
  return groups.filter((g) => g.items.length > 0);
}

export type Recommendation =
  /** `installed` only when the earbuds themselves say so. */
  | { state: "update" | "installed"; build: CommunityFirmwareEntry }
  /** They run a test build that is no older than our pick. `test` is null when the list has lost it. */
  | { state: "testing"; build: CommunityFirmwareEntry; test: CommunityFirmwareEntry | null }
  /** They run a finished build with iCloud Connect, and our pick would take that away. */
  | { state: "chosen"; build: CommunityFirmwareEntry; own: CommunityFirmwareEntry }
  /** The catalog's pick is made from older firmware than these earbuds run. */
  | { state: "newer-base"; build: CommunityFirmwareEntry }
  /** There are builds, but none the catalog recommends. */
  | { state: "choose"; build: null }
  /** Nobody knows which model these earbuds are, so nothing can be recommended. */
  | { state: "unread"; build: null }
  | { state: "none"; build: null };

/** The release a version names, "V310.1.865.10.ULTRA.v1.8T2": 1.8, and a test of it. */
function releaseOf(version: string | null | undefined): { number: number[]; test: boolean } | null {
  const m = /\.ULTRA\.v(\d+(?:\.\d+)*)(T\d+)?$/i.exec(splitVersion((version ?? "").trim()).code);
  return m && { number: m[1].split(".").map(Number), test: Boolean(m[2]) };
}

function isLower(a: number[], b: number[]): boolean {
  const at = b.findIndex((n, i) => n !== (a[i] ?? 0));
  return at !== -1 && (a[at] ?? 0) < b[at];
}

/**
 * The test build these earbuds run, while it or its successor is in the list or our pick is no newer: `null`
 * for one Studio doesn't know. `undefined`: they run none, or there is something newer by now.
 */
function testRunning(
  pick: CommunityFirmwareEntry,
  compatible: CommunityFirmwareEntry[],
  reported: string | null,
  verifiedId: string | null,
  noted: CommunityFirmwareEntry | null,
): CommunityFirmwareEntry | null | undefined {
  const test = verifiedId
    ? COMMUNITY_FIRMWARES.find((b) => b.tester && b.id === verifiedId)
    : (COMMUNITY_FIRMWARES.find((b) => b.tester && sameVersion(reported, b.version)) ?? (noted?.tester ? noted : undefined));
  if (verifiedId && !test) return undefined;
  const runs = releaseOf(test?.version ?? reported);
  const picked = releaseOf(pick.version);
  // A test build that is still in the list has something our pick lacks, also when that one is out.
  // The same goes for one whose place another test build took.
  const next = replacementFor(test);
  if (test && (compatible.includes(test) || (next?.tester && compatible.includes(next)))) return test;
  return runs?.test && picked && isLower(picked.number, runs.number) ? (test ?? null) : undefined;
}

/**
 * What the catalog already recommends for this pair. The choice is the entry's `recommended`
 * mark and nothing else; here it is only compared with what the earbuds report.
 */
export function recommendFor(
  compatible: CommunityFirmwareEntry[],
  reported: string | null,
  /** The catalog build a check of the earbuds' memory found. */
  verifiedId: string | null = null,
  /** The build Studio installed or found here before, where the earbuds say nothing against it. */
  noted: CommunityFirmwareEntry | null = null,
): Recommendation {
  const build = compatible.find((b) => b.recommended && !b.tester);
  if (!build) return { state: compatible.length > 0 ? "choose" : "none", build: null };
  if (verifiedId === build.id || (verifiedId === null && sameVersion(reported, build.version))) {
    return { state: "installed", build };
  }
  const test = testRunning(build, compatible, reported, verifiedId, noted);
  if (test !== undefined) return { state: "testing", build, test };
  const own = compatible.find((b) => b.id === (verifiedId ?? noted?.id));
  if (own?.benefits?.includes("icloud") && !build.benefits?.includes("icloud")) return { state: "chosen", build, own };
  if (compareBaseVersion(reported, build.version) === "older") return { state: "newer-base", build };
  return { state: "update", build };
}

/** The version to install before a build that only goes on top of it. Our own pick first. */
export function testerBase(
  build: CommunityFirmwareEntry,
  compatible: CommunityFirmwareEntry[],
): CommunityFirmwareEntry | undefined {
  const fits = compatible.filter(
    (b) => !startVersions(b) && runsStartVersion(build, shownVersionAfterUpdate(b.version) ?? b.version),
  );
  return fits.find((b) => b.recommended) ?? fits.find((b) => b.channel === "official") ?? fits[0];
}

/** Start of the page of one model in this section, as in `?section=m-pro3-v7-tb`. */
export const MODEL_PAGE = "m-";

/** Builds for one model of the "Which earbuds do you have?" list. */
export function buildsForModel(modelId: string): CommunityFirmwareEntry[] {
  // Fork union (carried over from the v1.21.1 FirmwareTab): the offered
  // catalog (community minus superseded builds) plus our manifest-driven
  // custom source-built entries for the model.
  return [
    ...OFFERED_FIRMWARES.filter((b) => b.modelId === modelId),
    ...CUSTOM_FIRMWARE_ENTRIES.filter((b) => b.modelId === modelId),
  ];
}
