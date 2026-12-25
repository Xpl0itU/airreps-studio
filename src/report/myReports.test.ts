import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import {
  CHECK_EVERY_MS,
  applyAnswers,
  checkMyReports,
  forgetReport,
  hasVersion,
  isCheckDue,
  markAnswered,
  markNewsSeen,
  parseMyReports,
  rememberReport,
  restoreReport,
  type MyReport,
} from "./myReports";

const KEY = "airreps.myReports";
const DAY = 24 * 60 * 60 * 1000;
const NOW = Date.parse("2026-12-24T12:00:00Z");
const ENDPOINT = "https://reports.example.test";
const A = { id: "AR-7F3K2Q", key: "a".repeat(32) };
const B = { id: "AR-9HJ4MN", key: "b".repeat(32) };

const store = new Map<string, string>();
const stored = () => parseMyReports(store.get(KEY) ?? null);

beforeEach(() => {
  store.clear();
  vi.useFakeTimers({ now: NOW, toFake: ["Date"] });
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => store.get(k) ?? null,
      setItem: (k: string, v: string) => void store.set(k, v),
    },
  });
});
afterEach(() => {
  vi.useRealTimers();
  vi.unstubAllGlobals();
});

const report = (overrides: Partial<MyReport> = {}): MyReport => ({
  ...A,
  sentAt: NOW,
  category: "connect",
  state: "received",
  news: false,
  ...overrides,
});

const answering = (reports: unknown, status = 200) =>
  vi.fn(async (_url: string | URL | Request, _init?: RequestInit) => new Response(JSON.stringify({ ok: true, reports }), { status }));

describe("the list in this browser", () => {
  it("keeps the newest report first, and nothing of what it said", () => {
    expect(rememberReport({ ...A, category: "connect" })).toBe(true);
    expect(rememberReport({ ...B, category: "sound" })).toBe(true);
    expect(stored().reports.map((r) => r.id)).toEqual([B.id, A.id]);
    expect(Object.keys(stored().reports[0]).sort()).toEqual(["category", "id", "key", "news", "sentAt", "state"]);
  });

  it("says so when the browser stores nothing", () => {
    vi.stubGlobal("window", {
      localStorage: {
        getItem: () => null,
        setItem: () => {
          throw new Error("blocked");
        },
      },
    });
    expect(rememberReport({ ...A, category: "connect" })).toBe(false);
  });

  it("holds 20 reports and drops the oldest", () => {
    const letters = "23456789ABCDEFGHJKMNPQRST";
    for (const c of letters) rememberReport({ id: `AR-${c.repeat(6)}`, key: A.key, category: "app" });
    expect(stored().reports).toHaveLength(20);
    expect(stored().reports[0].id).toBe("AR-TTTTTT");
  });

  it("drops reports the server has deleted by now, and entries it can't read", () => {
    const raw = JSON.stringify({
      reports: [
        report({ sentAt: NOW - 91 * DAY }),
        report({ ...B, sentAt: NOW - 89 * DAY }),
        { ...report(), id: "<script>" },
        { ...report(), key: "short" },
        { ...report(), category: "hacking" },
        null,
      ],
    });
    expect(parseMyReports(raw, NOW).reports.map((r) => r.id)).toEqual([B.id]);
    for (const bad of [null, "", "{", "[]", '{"reports":5}']) expect(parseMyReports(bad).reports).toEqual([]);
  });

  it("forgets a report when asked", () => {
    rememberReport({ ...A, category: "connect" });
    vi.setSystemTime(NOW + 1000);
    rememberReport({ ...B, category: "sound" });
    const [, removed] = stored().reports;
    forgetReport(A.id);
    expect(stored().reports.map((r) => r.id)).toEqual([B.id]);
    // Undo puts it back where it was.
    restoreReport(removed);
    expect(stored().reports.map((r) => r.id)).toEqual([B.id, A.id]);
    expect(stored().reports[1]).toEqual(removed);
  });
});

describe("applyAnswers", () => {
  it("calls an answer news, but not that someone is looking", () => {
    const after = (state: MyReport["state"], fixedIn?: string) =>
      applyAnswers([report()], [{ id: A.id, state, ...(fixedIn ? { fixedIn } : {}) }])[0];
    expect(after("looking")).toMatchObject({ state: "looking", news: false });
    expect(after("needs-answer")).toMatchObject({ state: "needs-answer", news: true });
    expect(after("fixed", "2.0.1")).toMatchObject({ state: "fixed", fixedIn: "2.0.1", news: true });
    expect(after("closed")).toMatchObject({ news: true });
    expect(after("gone")).toMatchObject({ state: "gone", news: false });
  });

  it("is news once, until something changes again", () => {
    const seen = report({ state: "fixed", fixedIn: "2.0.1", news: false });
    expect(applyAnswers([seen], [{ id: A.id, state: "fixed", fixedIn: "2.0.1" }])[0].news).toBe(false);
    expect(applyAnswers([seen], [{ id: A.id, state: "fixed", fixedIn: "2.0.2" }])[0]).toMatchObject({ fixedIn: "2.0.2", news: true });
    const reopened = applyAnswers([seen], [{ id: A.id, state: "looking" }])[0];
    expect(reopened).not.toHaveProperty("fixedIn");
  });

  it("keeps our questions, and that they were answered, until something changes", () => {
    const asked = applyAnswers([report()], [{ id: A.id, state: "needs-answer", questions: ["model"] }]);
    expect(asked[0]).toMatchObject({ state: "needs-answer", questions: ["model"], news: true });
    store.set(KEY, JSON.stringify({ reports: asked.map((r) => ({ ...r, news: false })) }));
    markAnswered(A.id);
    const answered = stored().reports;
    expect(answered[0]).toMatchObject({ answered: true });
    expect(applyAnswers(answered, [{ id: A.id, state: "needs-answer", questions: ["model"] }])).toEqual(answered);

    const more = applyAnswers(answered, [{ id: A.id, state: "needs-answer", questions: ["phone"] }])[0];
    expect(more).toMatchObject({ questions: ["phone"], news: true });
    expect(more).not.toHaveProperty("answered");
    const looking = applyAnswers(answered, [{ id: A.id, state: "looking" }])[0];
    expect(looking).toEqual(report({ state: "looking" }));
  });

  it("leaves a report alone that the server did not mention", () => {
    expect(applyAnswers([report()], [])).toEqual([report()]);
  });
});

describe("checkMyReports", () => {
  it("sends IDs and keys only, without credentials, and stores the answers", async () => {
    rememberReport({ ...A, category: "connect" });
    const fetchImpl = answering([{ id: A.id, state: "needs-answer" }]);
    expect(await checkMyReports(ENDPOINT, { fetchImpl: fetchImpl as typeof fetch })).toBe(true);
    const [url, init] = fetchImpl.mock.calls[0];
    expect(url).toBe(`${ENDPOINT}/reports/status`);
    expect(JSON.parse(init!.body as string)).toEqual({ reports: [A] });
    expect(init).toMatchObject({ credentials: "omit", referrerPolicy: "no-referrer" });
    expect(stored()).toMatchObject({ checkedAt: NOW, reports: [{ state: "needs-answer", news: true }] });
    markNewsSeen();
    expect(stored().reports[0].news).toBe(false);
  });

  it("keeps a report that was sent while the server was thinking", async () => {
    rememberReport({ ...A, category: "connect" });
    const fetchImpl = async () => {
      rememberReport({ ...B, category: "sound" });
      return new Response(JSON.stringify({ reports: [{ id: A.id, state: "looking" }] }));
    };
    await checkMyReports(ENDPOINT, { fetchImpl: fetchImpl as typeof fetch });
    expect(stored().reports.map((r) => [r.id, r.state])).toEqual([[B.id, "received"], [A.id, "looking"]]);
  });

  it.each<[string, () => Promise<Response>]>([
    ["no network", () => Promise.reject(new TypeError("Failed to fetch"))],
    ["an error", async () => new Response("{}", { status: 500 })],
    ["an intake without this page", async () => new Response('{"ok":false}', { status: 404 })],
    ["something that is not an answer", async () => new Response("<html>")],
  ])("changes nothing on %s", async (_name, fetchImpl) => {
    rememberReport({ ...A, category: "connect" });
    const before = store.get(KEY);
    expect(await checkMyReports(ENDPOINT, { fetchImpl: fetchImpl as typeof fetch })).toBe(false);
    expect(store.get(KEY)).toBe(before);
  });

  it("ignores states it does not know", async () => {
    rememberReport({ ...A, category: "connect" });
    const fetchImpl = answering([{ id: A.id, state: "exploded" }, { id: A.id, state: "fixed", fixedIn: "<b>" }, null]);
    await checkMyReports(ENDPOINT, { fetchImpl: fetchImpl as typeof fetch });
    expect(stored().reports[0].state).toBe("received");
    // A question from a newer server is left out, the ones Studio knows stay.
    const asking = answering([{ id: A.id, state: "needs-answer", questions: ["shoe-size", "phone"] }]);
    await checkMyReports(ENDPOINT, { fetchImpl: asking as typeof fetch });
    expect(stored().reports[0]).toMatchObject({ state: "needs-answer", questions: ["phone"] });
  });

  it("does not ask about deleted reports, or when there are none", async () => {
    const fetchImpl = answering([]);
    expect(await checkMyReports(ENDPOINT, { fetchImpl: fetchImpl as typeof fetch })).toBe(true);
    store.set(KEY, JSON.stringify({ reports: [report({ state: "gone" })] }));
    expect(await checkMyReports(ENDPOINT, { fetchImpl: fetchImpl as typeof fetch })).toBe(true);
    expect(fetchImpl).not.toHaveBeenCalled();
  });
});

describe("isCheckDue", () => {
  it("asks again after six hours, and never without a report", () => {
    expect(isCheckDue({ checkedAt: 0, reports: [] }, NOW)).toBe(false);
    expect(isCheckDue({ checkedAt: 0, reports: [report()] }, NOW)).toBe(true);
    expect(isCheckDue({ checkedAt: NOW - CHECK_EVERY_MS + 1, reports: [report()] }, NOW)).toBe(false);
    expect(isCheckDue({ checkedAt: NOW - CHECK_EVERY_MS, reports: [report()] }, NOW)).toBe(true);
    expect(isCheckDue({ checkedAt: 0, reports: [report({ state: "gone" })] }, NOW)).toBe(false);
  });
});

describe("hasVersion", () => {
  it.each([
    ["2.0.1", "2.0.1", true],
    ["2.1.0", "2.0.9", true],
    ["2.0.10", "2.0.9", true],
    ["1.20.0", "2.0.0", false],
    ["2.0.0", "2.0.1", false],
    ["dev", "2.0.1", true],
  ])("%s has the fix from %s: %s", (running, wanted, expected) => {
    expect(hasVersion(running, wanted)).toBe(expected);
  });
});
