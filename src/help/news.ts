/**
 * One line for the connected pair: something for exactly these earbuds has arrived, or there is
 * help for the trouble they are known to have with newer iPhones. The browser remembers which
 * builds the catalog listed for a board at the last visit; what is there now and was not then is
 * news. Stored are the board code and file hashes, nothing about the pair itself.
 *
 * This needs the catalog rules of the flash engines, so it is only loaded for connected earbuds:
 * see useNewsForPair.ts.
 */
import type { MessageKey } from "../i18n";
import { H23_IOS27_CANDIDATE } from "../lib/maxLayout";
import { readBaseVersion, shownVersionAfterUpdate, type CommunityFirmwareEntry } from "../lib/models";
import { buildName, buildsFor, isFallback, listedFor } from "./builds";
import { iosVerdict, type IosVerdict } from "./iosPairing";
import type { Subject } from "./subject";

export { buildLabel } from "./builds";

type Kind = "finished" | "experimental" | "test";

export interface NewBuild {
  /** Null for the H23 pairing fix, which is no catalog entry and has no name of its own. */
  name: string | null;
  kind: Kind;
  /** It repairs pairing with newer iPhones. */
  pairing: boolean;
}

const kindOf = (f: CommunityFirmwareEntry): Kind =>
  f.tester ? "test" : f.experimental ? "experimental" : "finished";

const RANK: Record<string, number> = { finished: 0, experimental: 1, test: 2 };

/**
 * What the browser remembers of a build: the file and how far along it was. Catalog ids are no
 * use for that, they move to another file when a test build becomes the normal one.
 */
const markOf = (file: string, kind: Kind) => `${file.slice(0, 12)}:${kind}`;
const buildMark = (f: CommunityFirmwareEntry) => markOf(f.sha256 ?? f.id, kindOf(f));
const H23_FIX_MARK = markOf(H23_IOS27_CANDIDATE.headerSha256, "finished");

/** Seen before, as the same or as a more finished build. A test build that is done now is news. */
function wasSeen(mark: string, seen: readonly string[]): boolean {
  const [file, kind] = mark.split(":");
  return seen.some((s) => {
    const [seenFile, seenKind] = s.split(":");
    return seenFile === file && RANK[seenKind] <= RANK[kind];
  });
}

/** What a build is made from, compared with what the earbuds run: older is no news. */
function isOlderBase(f: CommunityFirmwareEntry, installed: string | null): boolean {
  const last = (v: string | null | undefined) => Number(/\.(\d+)$/.exec(shownVersionAfterUpdate(v) ?? readBaseVersion(v) ?? "")?.[1]);
  return last(f.version) < last(installed);
}

/** Only some models report the whole name, `.ULTRA.v1.7.0` included. */
const isInstalled = (f: CommunityFirmwareEntry, reported: string | null) =>
  f.version.split(" ")[0].replace(/^V/, "") === reported?.trim().replace(/^V/i, "");

/** Marks of everything the catalog has for this board, also what this pair can't take right now. */
export function knownMarks(s: Subject): string[] {
  const marks = listedFor(s).map(buildMark);
  return s.board === H23_IOS27_CANDIDATE.project ? [...marks, H23_FIX_MARK] : marks;
}

/**
 * Builds this pair can take that were not in the catalog last time, best first.
 * `seen` is null on the first visit: then nothing is news.
 */
export function newBuilds(s: Subject, reported: string | null, seen: readonly string[] | null): NewBuild[] {
  if (!seen) return [];
  const verdict = iosVerdict(s);
  const repair = "entry" in verdict ? verdict.entry : null;
  const builds: NewBuild[] = buildsFor(s)
    .filter((f) => !isFallback(f) && !isInstalled(f, reported) && !isOlderBase(f, s.version))
    .filter((f) => !wasSeen(buildMark(f), seen))
    .sort((a, b) => Number(Boolean(b.recommended)) - Number(Boolean(a.recommended)))
    .map((f) => ({ name: buildName(f), kind: kindOf(f), pairing: f === repair }));
  if (verdict.kind === "fix" && !verdict.entry && !wasSeen(H23_FIX_MARK, seen)) {
    builds.unshift({ name: null, kind: "finished", pairing: true });
  }
  return builds.sort((a, b) => RANK[a.kind] - RANK[b.kind]);
}

/** What to say to owners who connect without knowing that newer iPhones can refuse their pair. */
const HINT: Partial<Record<IosVerdict["kind"], MessageKey>> = {
  fix: "help.hint.fix",
  test: "help.hint.test",
  maker: "help.hint.maker",
};
const HINT_MARK = "ios-hint";

export type Line = { build: NewBuild } | { hint: MessageKey };

/** What to say about this pair: news first, else the hint until it was opened or put away once. */
export function lineFor(s: Subject, reported: string | null, seen: readonly string[] | null): Line | null {
  const [build] = newBuilds(s, reported, seen);
  if (build) return { build };
  const hint = HINT[iosVerdict(s).kind];
  return hint && !seen?.includes(HINT_MARK) ? { hint } : null;
}

/** What to remember once the owner has seen this line. News about a pairing build says all the hint would. */
export function marksAfter(line: Line, s: Subject, seen: readonly string[] | null): string[] {
  const hintDone = "hint" in line || line.build.pairing || seen?.includes(HINT_MARK);
  return hintDone ? [...knownMarks(s), HINT_MARK] : knownMarks(s);
}
