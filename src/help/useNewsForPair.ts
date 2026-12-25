/**
 * The notice about news for the connected pair. What counts as news is worked out in news.ts,
 * which needs the flash engines' catalog rules and therefore arrives after the first screen.
 */
import { useEffect, useMemo, useState, useSyncExternalStore } from "react";
import { useI18n } from "../i18n";
import { fetchPart } from "../platform/fetchPart";
import { useSession } from "../session";
import { readStore, writeStore } from "../util";

const loadLogic = async () => {
  const [news, subject] = await fetchPart(() => Promise.all([import("./news"), import("./subject")]));
  return { ...news, subjectOfSession: subject.subjectOfSession };
};
type Logic = Awaited<ReturnType<typeof loadLogic>>;
let loaded: Logic | null = null;

/** Without it there is just no notice, so a failed download needs no message of its own. */
function useLogic(wanted: boolean): Logic | null {
  const [logic, setLogic] = useState(loaded);
  useEffect(() => {
    if (!wanted || logic) return;
    let gone = false;
    loadLogic().then(
      (l) => {
        loaded = l;
        if (!gone) setLogic(l);
      },
      () => {},
    );
    return () => {
      gone = true;
    };
  }, [wanted, logic]);
  return logic;
}

const KEY = "airreps.seenBuilds";
const listeners = new Set<() => void>();

function readSeen(raw: string | null): Record<string, string[]> {
  try {
    const parsed: unknown = JSON.parse(raw ?? "{}");
    if (!parsed || typeof parsed !== "object" || Array.isArray(parsed)) return {};
    return Object.fromEntries(Object.entries(parsed).filter(([, marks]) => Array.isArray(marks)));
  } catch {
    return {};
  }
}

function remember(board: string, marks: string[]): void {
  writeStore(KEY, JSON.stringify({ ...readSeen(readStore(KEY)), [board]: marks }));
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
  /** Label of the button that calls `open`. */
  action: string;
  /** Goes where this can be acted on, and counts as seen. */
  open(): void;
  dismiss(): void;
}

/** The line for the connected pair, or null when there is nothing to say. News comes before the hint. */
export function useNewsForPair(): PairNews | null {
  const { session, setTab } = useSession();
  const { t } = useI18n();
  const logic = useLogic(session !== null);
  const stored = useSyncExternalStore(subscribe, () => readStore(KEY), () => null);
  const subject = useMemo(() => (session && logic ? logic.subjectOfSession(session) : null), [session, logic]);
  const board = subject && (subject.board ?? subject.hrProfile ?? subject.huilianMode);
  // Demo visits must not use up the news of a real pair.
  const key = board && (session?.kind === "demo" ? `demo-${board}` : board);
  const seen = key ? (readSeen(stored)[key] ?? null) : null;

  useEffect(() => {
    if (logic && key && subject && !seen) remember(key, logic.knownMarks(subject));
  }, [logic, key, subject, seen]);

  if (!logic || !key || !subject || !session) return null;
  const line = logic.lineFor(subject, session.info.firmwareVersion, seen);
  if (!line) return null;
  const dismiss = () => remember(key, logic.marksAfter(line, subject, seen));
  const open = (go: () => void) => () => {
    dismiss();
    go();
  };
  if ("hint" in line) {
    return {
      title: t("help.hint.title"),
      body: t(line.hint),
      action: t("help.hint.open"),
      open: open(() => setTab("help", "iphone")),
      dismiss,
    };
  }
  const { name, kind } = line.build;
  return {
    title: t("help.news.title"),
    body: name === null ? t("help.news.pairingFix") : t(`help.news.${kind}`, { build: logic.buildLabel(t, name) }),
    action: t("common.openFirmware"),
    open: open(() => setTab("firmware")),
    dismiss,
  };
}
