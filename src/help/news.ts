/**
 * "Something for exactly your pair has arrived." The browser remembers which builds the catalog
 * listed for a board at the last visit; what is there now and was not then is news. Stored are the
 * board code and catalog ids, nothing about the pair itself.
 */
import { useEffect, useMemo, useSyncExternalStore } from "react";
import { useI18n } from "../i18n";
import { H23_IOS27_CANDIDATE } from "../lib/maxLayout";
import { readBaseVersion, shownVersionAfterUpdate, type CommunityFirmwareEntry } from "../lib/models";
import { useSession } from "../session";
import { readStore, writeStore } from "../util";
import { buildName, buildsFor, isFallback, listedFor } from "./builds";
import { iosVerdict } from "./iosPairing";
import { subjectOfSession, type Subject } from "./subject";

export interface NewBuild {
  id: string;
  name: string;
  kind: "finished" | "experimental" | "test";
}

const kindOf = (f: CommunityFirmwareEntry): NewBuild["kind"] =>
  f.tester ? "test" : f.experimental ? "experimental" : "finished";

const RANK = { finished: 0, experimental: 1, test: 2 };

/** What a build is made from, compared with what the earbuds run: older is no news. */
function isOlderBase(f: CommunityFirmwareEntry, installed: string | null): boolean {
  const last = (v: string | null | undefined) => Number(/\.(\d+)$/.exec(shownVersionAfterUpdate(v) ?? readBaseVersion(v) ?? "")?.[1]);
  return last(f.version) < last(installed);
}

/** Only some models report the whole name, `.ULTRA.v1.7.0` included. */
const isInstalled = (f: CommunityFirmwareEntry, reported: string | null) =>
  f.version.split(" ")[0].replace(/^V/, "") === reported?.trim().replace(/^V/i, "");

/** Every id the catalog has for this board, also what this pair can't take right now. */
export function knownIds(s: Subject): string[] {
  const ids = listedFor(s).map((f) => f.id);
  return s.board === H23_IOS27_CANDIDATE.project ? [...ids, H23_IOS27_CANDIDATE.id] : ids;
}

/**
 * Builds this pair can take that were not in the catalog last time, best first.
 * `seen` is null on the first visit: then nothing is news.
 */
export function newBuilds(s: Subject, reported: string | null, seen: readonly string[] | null): NewBuild[] {
  if (!seen) return [];
  const offered: NewBuild[] = buildsFor(s)
    .filter((f) => !isFallback(f) && !isInstalled(f, reported) && !isOlderBase(f, s.version))
    .sort((a, b) => Number(Boolean(b.recommended)) - Number(Boolean(a.recommended)))
    .map((f) => ({ id: f.id, name: buildName(f), kind: kindOf(f) }));
  const verdict = iosVerdict(s);
  if (verdict.kind === "fix" && !verdict.entry) {
    offered.unshift({ id: H23_IOS27_CANDIDATE.id, name: "iOS 27 pairing", kind: "finished" });
  }
  return offered.filter((b) => !seen.includes(b.id)).sort((a, b) => RANK[a.kind] - RANK[b.kind]);
}

const KEY = "airreps.seenBuilds";
const listeners = new Set<() => void>();

function readSeen(raw: string | null): Record<string, string[]> {
  try {
    const parsed: unknown = JSON.parse(raw ?? "{}");
    if (!parsed || typeof parsed !== "object" || Array.isArray(parsed)) return {};
    return Object.fromEntries(Object.entries(parsed).filter(([, ids]) => Array.isArray(ids)));
  } catch {
    return {};
  }
}

function remember(board: string, ids: string[]): void {
  writeStore(KEY, JSON.stringify({ ...readSeen(readStore(KEY)), [board]: ids }));
  listeners.forEach((l) => l());
}

function subscribe(l: () => void): () => void {
  listeners.add(l);
  window.addEventListener("storage", l);
  return () => {
    listeners.delete(l);
    window.removeEventListener("storage", l);
  };
}

export interface PairNews {
  title: string;
  body: string;
  /** Opens the Firmware section and counts as seen. */
  open(): void;
  dismiss(): void;
}

/** The line for the connected pair, or null when nothing new fits it. */
export function useNewsForPair(): PairNews | null {
  const { session, setTab } = useSession();
  const { t } = useI18n();
  const stored = useSyncExternalStore(subscribe, () => readStore(KEY), () => null);
  const subject = useMemo(() => (session ? subjectOfSession(session) : null), [session]);
  const board = subject && (subject.board ?? subject.hrProfile ?? subject.huilianMode);
  // Demo visits must not use up the news of a real pair.
  const key = board && (session?.kind === "demo" ? `demo-${board}` : board);
  const seen = key ? (readSeen(stored)[key] ?? null) : null;

  useEffect(() => {
    if (key && subject && !seen) remember(key, knownIds(subject));
  }, [key, subject, seen]);

  if (!key || !subject || !session) return null;
  const [build] = newBuilds(subject, session.info.firmwareVersion, seen);
  if (!build) return null;
  const dismiss = () => remember(key, knownIds(subject));
  return {
    title: t("help.news.title"),
    body: t(`help.news.${build.kind}`, { build: build.name }),
    open: () => {
      dismiss();
      setTab("firmware");
    },
    dismiss,
  };
}
