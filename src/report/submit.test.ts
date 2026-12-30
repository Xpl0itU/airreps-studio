import { describe, expect, it, vi } from "vitest";
import { Redactor } from "./redact";
import { REPORT_LIMITS, validateReportPayload } from "./schema";
import {
  buildReportForm,
  buildReportPayload,
  fallbackFileName,
  serializeReportForFallback,
  submitReport,
  type ReportAttachment,
} from "./submit";
import { sampleConnectedReport, sampleReport } from "./testFixtures";

const NOW = Date.parse("2026-12-14T10:00:00.000Z");
const ENDPOINT = "https://reports.example.test";

function draft(overrides: Partial<Parameters<typeof buildReportPayload>[0]> = {}) {
  return {
    category: "connect" as const,
    description: "It will not connect.",
    contact: "",
    locale: "en" as const,
    diagnostics: sampleReport().diagnostics,
    redactor: new Redactor(),
    now: NOW,
    ...overrides,
  };
}

function jsonResponse(status: number, body: unknown): Response {
  return new Response(JSON.stringify(body), { status, headers: { "content-type": "application/json" } });
}

describe("buildReportPayload", () => {
  it("produces a report the Worker accepts", () => {
    const payload = buildReportPayload(draft());
    expect(validateReportPayload(payload)).toEqual({ ok: true, value: payload });
    expect(payload.createdAt).toBe("2026-12-14T10:00:00.000Z");
    expect(payload).not.toHaveProperty("contact");
    expect(payload).not.toHaveProperty("context");
  });

  it("masks identifiers the user typed into the description and the error context", () => {
    const redactor = new Redactor({ addresses: ["AA:BB:CC:DD:EE:4F"], serials: ["H3KJX2ABCDK7"], names: [] });
    const payload = buildReportPayload(
      draft({
        redactor,
        description: "  My buds aa-bb-cc-dd-ee-4f (serial H3KJX2ABCDK7) will not pair, also tried 11:22:33:44:55:66  ",
        context: { source: "connect-error", message: "Failed to open AABBCCDDEE4F" },
      }),
    );
    expect(payload.description).toBe(
      "My buds xx:xx:xx:xx:xx:4F (serial [serial ..K7]) will not pair, also tried xx:xx:xx:xx:xx:66",
    );
    expect(payload.context).toEqual({ source: "connect-error", message: "Failed to open xx:xx:xx:xx:xx:4F" });
    expect(payload.diagnostics.redaction.masked).toBe(4);
  });

  it("does not inflate the masked count when the live preview rebuilds it on every keystroke", () => {
    const redactor = new Redactor();
    const input = draft({ redactor, description: "address AA:BB:CC:DD:EE:4F" });
    const first = buildReportPayload(input);
    for (let i = 0; i < 20; i++) buildReportPayload(input);
    expect(buildReportPayload(input).diagnostics.redaction.masked).toBe(first.diagnostics.redaction.masked);
    expect(redactor.masked).toBe(0);
    expect(input.diagnostics.redaction.masked).toBe(0);
  });

  it("keeps the contact on one line, trimmed and capped, and drops it when blank", () => {
    expect(buildReportPayload(draft({ contact: "  discord:\n  someone  " })).contact).toBe("discord: someone");
    expect(buildReportPayload(draft({ contact: "x".repeat(500) })).contact).toHaveLength(REPORT_LIMITS.contactMax);
    expect(buildReportPayload(draft({ contact: "   " }))).not.toHaveProperty("contact");
  });

  it("sends the shop's name for the earbuds masked and on one line, and leaves an empty one out", () => {
    const { diagnostics } = buildReportPayload(draft({ shopName: "  Air\u0007 Pro 3\n AA:BB:CC:DD:EE:4F " }));
    expect(diagnostics.saidName).toBe("Air Pro 3 xx:xx:xx:xx:xx:4F");
    expect(diagnostics.redaction.masked).toBe(1);
    expect(buildReportPayload(draft({ shopName: "x".repeat(500) })).diagnostics.saidName).toHaveLength(REPORT_LIMITS.modelNameMax);
    expect(buildReportPayload(draft({ shopName: "  " })).diagnostics).not.toHaveProperty("saidName");
  });

  it("drops invisible characters from pasted text, which the server refuses", () => {
    const payload = buildReportPayload(
      draft({
        description: "It\u0000 will\u0007 not\u0085 connect.\nSecond line",
        contact: "some\u001bone",
        context: { source: "toast", message: "Failed\u0000" },
      }),
    );
    expect(payload.description).toBe("It will not connect.\nSecond line");
    expect(payload.contact).toBe("someone");
    expect(payload.context?.message).toBe("Failed");
    expect(validateReportPayload(payload).ok).toBe(true);
  });

  it("caps an over-long description and context instead of failing validation", () => {
    const payload = buildReportPayload(
      draft({ description: "word ".repeat(2000), context: { source: "toast", message: "m".repeat(5000) } }),
    );
    expect(payload.description.length).toBeLessThanOrEqual(REPORT_LIMITS.descriptionMax);
    expect(payload.context?.message).toHaveLength(REPORT_LIMITS.contextMessageMax);
    expect(validateReportPayload(payload).ok).toBe(true);
  });

  it("lists attachments by kind, type and size only", () => {
    const attachments: ReportAttachment[] = [
      { kind: "screenshot", blob: new Blob([new Uint8Array(1234)], { type: "image/jpeg" }) },
      { kind: "bootdump", blob: new Blob([new Uint8Array(0x14000)], { type: "application/octet-stream" }), note: "0x0-0x14000" },
    ];
    const payload = buildReportPayload(draft({ attachments }));
    expect(payload.attachments).toEqual([
      { kind: "screenshot", contentType: "image/jpeg", size: 1234 },
      { kind: "bootdump", contentType: "application/octet-stream", size: 0x14000, note: "0x0-0x14000" },
    ]);
    expect(validateReportPayload(payload).ok).toBe(true);
  });
});

describe("buildReportForm", () => {
  it("sends the JSON, each file under its kind, an empty honeypot and the optional token", async () => {
    const payload = sampleReport();
    const shot = new File([new Uint8Array(10)], "IMG_0042 at home.png", { type: "image/png" });
    const form = buildReportForm(payload, [{ kind: "screenshot", blob: shot }], "token-123");

    const report = form.get("report") as File;
    expect(report.type).toBe("application/json");
    expect(JSON.parse(await report.text())).toEqual(payload);

    const file = form.get("attachment.screenshot") as File;
    // The user's own file name never travels.
    expect(file.name).toBe("screenshot.png");
    expect(file.size).toBe(10);
    expect(form.get("website")).toBe("");
    expect(form.get("cf-turnstile-response")).toBe("token-123");
    expect([...form.keys()].sort()).toEqual(["attachment.screenshot", "cf-turnstile-response", "report", "website"]);
  });

  it("leaves the token out when there is none", () => {
    expect(buildReportForm(sampleReport()).has("cf-turnstile-response")).toBe(false);
  });
});

describe("submitReport", () => {
  it("posts to /reports without credentials or referrer and returns the report ID", async () => {
    const fetchImpl = vi.fn(async (_url: string | URL | Request, _init?: RequestInit) =>
      jsonResponse(201, { ok: true, id: "AR-7F3K2Q", statusKey: "a".repeat(32), dropped: ["screenshot"], retentionDays: 90 }),
    );
    const result = await submitReport(sampleReport(), [], { endpoint: `${ENDPOINT}//`, fetchImpl: fetchImpl as typeof fetch });
    expect(result).toEqual({ ok: true, id: "AR-7F3K2Q", statusKey: "a".repeat(32), dropped: ["screenshot"] });
    const [url, init] = fetchImpl.mock.calls[0];
    expect(url).toBe(`${ENDPOINT}/reports`);
    expect(init?.method).toBe("POST");
    expect(init?.credentials).toBe("omit");
    expect(init?.referrerPolicy).toBe("no-referrer");
    expect(init?.body).toBeInstanceOf(FormData);
  });

  it("works with an intake that has no status key yet, and trusts no odd one", async () => {
    for (const extra of [{}, { statusKey: "<b>", dropped: "screenshot" }, { statusKey: 5, dropped: ["passwords"] }]) {
      const fetchImpl = async () => jsonResponse(201, { ok: true, id: "AR-7F3K2Q", ...extra });
      const result = await submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as typeof fetch });
      expect(result).toEqual({ ok: true, id: "AR-7F3K2Q", statusKey: null, dropped: [] });
    }
  });

  it("does not try the network when the browser says it is offline", async () => {
    const fetchImpl = vi.fn();
    const result = await submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as unknown as typeof fetch, online: false });
    expect(result).toEqual({ ok: false, reason: "offline" });
    expect(fetchImpl).not.toHaveBeenCalled();
  });

  it.each([
    [429, { ok: false, error: "rate_limited", message: "Too many requests." }, "rate-limited", "Too many requests."],
    [429, { ok: false, error: "daily_limit", message: "Daily report limit reached" }, "daily-limit", "Daily report limit reached"],
    [429, { ok: false, error: "inbox_full", message: "The inbox is full for today." }, "inbox-full", "The inbox is full for today."],
    [413, { ok: false, message: "Report is too large." }, "too-large", "Report is too large."],
    [400, { ok: false, errors: ["report.description: too short", "second"] }, "rejected", "report.description: too short"],
    [403, { ok: false, message: "Origin not allowed." }, "rejected", "Origin not allowed."],
    [500, { ok: false }, "server", undefined],
    [503, "<html>Service unavailable</html>", "server", undefined],
  ])("maps HTTP %i to a reason the form can explain", async (status, body, reason, detail) => {
    const fetchImpl = async () =>
      typeof body === "string" ? new Response(body, { status }) : jsonResponse(status, body);
    const result = await submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as typeof fetch });
    expect(result).toEqual({ ok: false, reason, status, detail });
  });

  it("treats a 2xx without a well-formed report ID as a server fault, never as sent", async () => {
    for (const body of [{ ok: true }, { ok: true, id: "<script>" }, { ok: false, id: "AR-7F3K2Q" }, "not json"]) {
      const fetchImpl = async () => (typeof body === "string" ? new Response(body, { status: 200 }) : jsonResponse(200, body));
      const result = await submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as typeof fetch });
      expect(result).toMatchObject({ ok: false, reason: "server", status: 200 });
    }
  });

  it("resolves with a network failure instead of throwing", async () => {
    const fetchImpl = async () => {
      throw new TypeError("Failed to fetch");
    };
    const result = await submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as typeof fetch });
    expect(result).toEqual({ ok: false, reason: "network", detail: "Failed to fetch" });
  });

  it("gives up after the timeout", async () => {
    const fetchImpl = (_url: string | URL | Request, init?: RequestInit) =>
      new Promise<Response>((_resolve, reject) => {
        init?.signal?.addEventListener("abort", () => reject(new DOMException("Aborted", "AbortError")));
      });
    const result = await submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as typeof fetch, timeoutMs: 10 });
    expect(result).toMatchObject({ ok: false, reason: "network" });
  });

  it("stops when the caller aborts, for example when the dialog is closed", async () => {
    const outer = new AbortController();
    const fetchImpl = (_url: string | URL | Request, init?: RequestInit) =>
      new Promise<Response>((_resolve, reject) => {
        init?.signal?.addEventListener("abort", () => reject(new DOMException("Aborted", "AbortError")));
      });
    const pending = submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as typeof fetch, signal: outer.signal });
    outer.abort();
    expect(await pending).toMatchObject({ ok: false, reason: "network" });
  });

  it("sends nothing when the caller had already aborted", async () => {
    const outer = new AbortController();
    outer.abort();
    const fetchImpl = vi.fn(async () => jsonResponse(201, { ok: true, id: "AR-7F3K2Q" }));
    const result = await submitReport(sampleReport(), [], {
      endpoint: ENDPOINT,
      fetchImpl: fetchImpl as unknown as typeof fetch,
      signal: outer.signal,
    });
    expect(result).toMatchObject({ ok: false, reason: "network" });
    expect(fetchImpl).not.toHaveBeenCalled();
  });

  it("forwards a filled-in honeypot so the Worker can drop the submission", async () => {
    let sent: FormData | null = null;
    const fetchImpl = async (_url: string | URL | Request, init?: RequestInit) => {
      sent = init?.body as FormData;
      return jsonResponse(201, { ok: true, id: "AR-7F3K2Q" });
    };
    await submitReport(sampleReport(), [], { endpoint: ENDPOINT, fetchImpl: fetchImpl as typeof fetch, honeypot: "https://spam.example" });
    expect(sent!.get("website")).toBe("https://spam.example");
  });
});

describe("fallback when a report cannot be sent", () => {
  it("serialises the whole report as readable JSON with a note on top", () => {
    const payload = sampleConnectedReport();
    const text = serializeReportForFallback(payload);
    const parsed = JSON.parse(text) as Record<string, unknown>;
    expect(Object.keys(parsed)[0]).toBe("note");
    expect(parsed.note).toMatch(/not sent/);
    expect(parsed.description).toBe(payload.description);
    expect(parsed.diagnostics).toEqual(payload.diagnostics);
    expect(text).toContain("\n  ");
  });

  it("leaves out the contact, and everything in the description that points to a person", () => {
    const payload = sampleConnectedReport({
      contact: "someone@example.com",
      description: "The left one is silent.\nWrite to someone@example.com or discord: someone_01, see https://example.com/me",
    });
    const text = serializeReportForFallback(payload);
    expect(text).not.toMatch(/someone|example\.com/);
    const parsed = JSON.parse(text) as { description: string; note: string };
    expect(parsed).not.toHaveProperty("contact");
    expect(parsed.note).toMatch(/contact details are left out/);
    expect(parsed.description).toMatch(/^The left one is silent\.\n/);
  });

  it("names the download after the time of the report", () => {
    expect(fallbackFileName(sampleReport())).toBe("airreps-studio-report-20261214-1000.json");
  });
});
