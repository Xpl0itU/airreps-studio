/**
 * The reports sent from this browser, so their owner can see what became of them.
 *
 * Holds the report ID, the key that opens its state on the server, and the last state known here.
 * Never what the report said. The server gives a state and nothing else, and only for this key.
 */

import { useMemo, useSyncExternalStore } from "react";
import { readStore, writeStore } from "../util";
import {
  FIXED_IN_PATTERN,
  REPORT_CATEGORIES,
  REPORT_ID_PATTERN,
  REPORT_RETENTION_DAYS,
  SENDER_STATES,
  STATUS_KEY_PATTERN,
  STATUS_MAX_REPORTS,
  knownQuestions,
  type ReportCategory,
  type ReportStatusAnswer,
  type ReportStatusQuery,
  type SenderQuestion,
} from "./schema";

export type MyReportState = ReportStatusAnswer["state"];

export interface MyReport {
  id: string;
  key: string;
  sentAt: number;
  category: ReportCategory;
  state: MyReportState;
  /** The Studio version that fixes it. Only with `fixed`. */
  fixedIn?: string;
  /** What we would like to know. Only with `needs-answer`. */
  questions?: SenderQuestion[];
  /** Its owner has answered in a second report. Only known here, and only until the state changes. */
  answered?: boolean;
  /** Something happened that its owner has not looked at yet. */
  news: boolean;
}

interface Stored {
  /** When the server was last asked, or 0. */
  checkedAt: number;
  /** Newest first. */
  reports: MyReport[];
}

const KEY = "airreps.myReports";
const KEEP_MS = REPORT_RETENTION_DAYS * 24 * 60 * 60 * 1000;
/** Opening Studio asks the server at most this often. */
export const CHECK_EVERY_MS = 6 * 60 * 60 * 1000;
const STATES: readonly unknown[] = [...SENDER_STATES, "gone"];
/** Worth a dot on the button. "Being looked at" is nice to know, not news. */
const NEWS: readonly MyReportState[] = ["needs-answer", "fixed", "closed"];

const listeners = new Set<() => void>();

function readReport(v: unknown): MyReport | null {
  const r = v as Partial<Record<keyof MyReport, unknown>> | null;
  if (typeof r?.id !== "string" || !REPORT_ID_PATTERN.test(r.id)) return null;
  if (typeof r.key !== "string" || !STATUS_KEY_PATTERN.test(r.key)) return null;
  if (typeof r.sentAt !== "number") return null;
  if (!(REPORT_CATEGORIES as readonly unknown[]).includes(r.category)) return null;
  return {
    id: r.id,
    key: r.key,
    sentAt: r.sentAt,
    category: r.category as ReportCategory,
    state: STATES.includes(r.state) ? (r.state as MyReportState) : "received",
    ...(typeof r.fixedIn === "string" && FIXED_IN_PATTERN.test(r.fixedIn) ? { fixedIn: r.fixedIn } : {}),
    ...(r.questions ? { questions: knownQuestions(r.questions) } : {}),
    ...(r.answered === true ? { answered: true } : {}),
    news: r.news === true,
  };
}

/** Anything unreadable is dropped, and so is a report the server has deleted by now. */
export function parseMyReports(raw: string | null, now = Date.now()): Stored {
  try {
    const v = JSON.parse(raw || "null") as { checkedAt?: unknown; reports?: unknown } | null;
    const reports = Array.isArray(v?.reports) ? v.reports.map(readReport) : [];
    return {
      checkedAt: typeof v?.checkedAt === "number" ? v.checkedAt : 0,
      reports: reports
        .filter((r): r is MyReport => r !== null && now - r.sentAt < KEEP_MS)
        .slice(0, STATUS_MAX_REPORTS),
    };
  } catch {
    return { checkedAt: 0, reports: [] };
  }
}

const read = () => parseMyReports(readStore(KEY));

function save(next: Stored): void {
  writeStore(KEY, JSON.stringify(next));
  for (const cb of listeners) cb();
}

/** Keeps a report that was just sent. False when this browser stores nothing. */
export function rememberReport(report: ReportStatusQuery & { category: ReportCategory }, now = Date.now()): boolean {
  const { checkedAt, reports } = read();
  const mine: MyReport = { ...report, sentAt: now, state: "received", news: false };
  save({ checkedAt, reports: [mine, ...reports].slice(0, STATUS_MAX_REPORTS) });
  return read().reports.some((r) => r.id === report.id);
}

export function forgetReport(id: string): void {
  const { checkedAt, reports } = read();
  save({ checkedAt, reports: reports.filter((r) => r.id !== id) });
}

/** Takes {@link forgetReport} back. */
export function restoreReport(report: MyReport): void {
  const { checkedAt, reports } = read();
  save({ checkedAt, reports: [report, ...reports].sort((a, b) => b.sentAt - a.sentAt).slice(0, STATUS_MAX_REPORTS) });
}

/** A second report with the details we asked for was sent. */
export function markAnswered(id: string): void {
  const { checkedAt, reports } = read();
  save({ checkedAt, reports: reports.map((r) => (r.id === id ? { ...r, answered: true } : r)) });
}

/** The list was on screen. */
export function markNewsSeen(): void {
  const { checkedAt, reports } = read();
  if (reports.some((r) => r.news)) save({ checkedAt, reports: reports.map((r) => ({ ...r, news: false })) });
}

export function applyAnswers(reports: readonly MyReport[], answers: readonly ReportStatusAnswer[]): MyReport[] {
  return reports.map((r) => {
    const answer = answers.find((a) => a.id === r.id);
    if (!answer) return r;
    const { state, fixedIn, questions = [] } = answer;
    const { fixedIn: wasFixedIn, questions: wasAsked = [], answered, ...rest } = r;
    const same = state === r.state && fixedIn === wasFixedIn && String(questions) === String(wasAsked);
    return {
      ...rest,
      state,
      ...(fixedIn ? { fixedIn } : {}),
      ...(questions.length > 0 ? { questions } : {}),
      ...(same && answered ? { answered } : {}),
      news: same ? r.news : NEWS.includes(state),
    };
  });
}

function readAnswers(body: unknown): ReportStatusAnswer[] | null {
  const list = (body as { reports?: unknown } | null)?.reports;
  if (!Array.isArray(list)) return null;
  return (list as Partial<ReportStatusAnswer>[])
    .filter(
      (a): a is ReportStatusAnswer =>
        typeof a?.id === "string" &&
        STATES.includes(a.state) &&
        (a.fixedIn === undefined || (typeof a.fixedIn === "string" && FIXED_IN_PATTERN.test(a.fixedIn))),
    )
    .map((a) => ({ ...a, questions: knownQuestions(a.questions) }));
}

/** Asks the server about every report it may still have. False when it could not be asked. */
export async function checkMyReports(
  endpoint: string,
  { fetchImpl = fetch, now = Date.now() }: { fetchImpl?: typeof fetch; now?: number } = {},
): Promise<boolean> {
  const ask = read().reports.filter((r) => r.state !== "gone");
  if (ask.length === 0) return true;
  try {
    const res = await fetchImpl(`${endpoint}/reports/status`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ reports: ask.map(({ id, key }): ReportStatusQuery => ({ id, key })) }),
      credentials: "omit",
      referrerPolicy: "no-referrer",
      signal: AbortSignal.timeout(15_000),
    });
    const answers = res.ok ? readAnswers(await res.json()) : null;
    if (!answers) return false;
    // Read again: another tab, or a report sent meanwhile, may have changed the list.
    save({ checkedAt: now, reports: applyAnswers(read().reports, answers) });
    return true;
  } catch {
    return false;
  }
}

/** Whether `running` is `wanted` or newer. An unreleased build counts as newer. */
export function hasVersion(running: string, wanted: string): boolean {
  if (!FIXED_IN_PATTERN.test(running)) return true;
  const want = wanted.split(".").map(Number);
  const ahead = running.split(".").map((n, i) => Number(n) - want[i]);
  return (ahead.find((d) => d !== 0) ?? 0) >= 0;
}

/** True when enough time has passed to ask again without anyone opening the list. */
export function isCheckDue({ checkedAt, reports }: Stored = read(), now = Date.now()): boolean {
  return reports.some((r) => r.state !== "gone") && now - checkedAt >= CHECK_EVERY_MS;
}

function subscribe(cb: () => void): () => void {
  listeners.add(cb);
  window.addEventListener("storage", cb);
  return () => {
    listeners.delete(cb);
    window.removeEventListener("storage", cb);
  };
}

export function useMyReports(): MyReport[] {
  const raw = useSyncExternalStore(subscribe, () => readStore(KEY), () => null);
  return useMemo(() => parseMyReports(raw).reports, [raw]);
}
