/**
 * Builds a problem report and sends it to the private intake Worker.
 *
 * Nothing here throws on a failed send: {@link submitReport} resolves with a
 * reason the form can explain, and {@link serializeReportForFallback} turns the
 * same report into text the user can copy or download instead.
 */

import { stripControls } from "./plainText";
import type { Redactor } from "./redact";
import {
  ATTACHMENT_FIELD_PREFIX,
  ATTACHMENT_KINDS,
  ATTACHMENT_KIND_IDS,
  HONEYPOT_FIELD,
  REPORT_ID_PATTERN,
  REPORT_LIMITS,
  REPORT_SCHEMA,
  STATUS_KEY_PATTERN,
  TURNSTILE_FIELD,
  type AttachmentKind,
  type ReportCategory,
  type ReportDiagnostics,
  type ReportPayload,
} from "./schema";
import { publicText } from "./summary";

export interface ReportAttachment {
  kind: AttachmentKind;
  blob: Blob;
  note?: string;
}

export interface ReportDraftInput {
  category: ReportCategory;
  description: string;
  contact: string;
  /** What the shop called the earbuds. */
  shopName?: string;
  /** Language tag Studio is shown in. */
  locale: string;
  context?: { source: string; message?: string } | null;
  diagnostics: ReportDiagnostics;
  /** The redactor that built `diagnostics`, so known identifiers are masked in typed text too. */
  redactor: Redactor;
  attachments?: ReportAttachment[];
  now?: number;
}

/**
 * Assemble the JSON part. What the user typed is masked like everything else, and loses the
 * invisible characters that come along when text is pasted: the server refuses those.
 */
export function buildReportPayload(input: ReportDraftInput): ReportPayload {
  const { redactor } = input;
  // The form rebuilds the payload on every keystroke for the live preview, so the
  // shared counter is restored afterwards instead of growing with each rebuild.
  const maskedBefore = redactor.masked;
  const description = redactor
    .text(stripControls(input.description).trim())
    .slice(0, REPORT_LIMITS.descriptionMax);
  const contact = stripControls(input.contact)
    .replace(/\s+/g, " ")
    .trim()
    .slice(0, REPORT_LIMITS.contactMax);
  const saidName = redactor
    .text(stripControls(input.shopName ?? "").replace(/\s+/g, " ").trim())
    .slice(0, REPORT_LIMITS.modelNameMax);
  const context = input.context
    ? {
        source: input.context.source,
        ...(input.context.message
          ? {
              message: redactor
                .text(stripControls(input.context.message))
                .slice(0, REPORT_LIMITS.contextMessageMax),
            }
          : {}),
      }
    : undefined;
  const maskedInTypedText = redactor.masked - maskedBefore;
  redactor.masked = maskedBefore;
  const diagnostics: ReportDiagnostics = {
    ...input.diagnostics,
    ...(saidName ? { saidName } : {}),
    redaction: {
      ...input.diagnostics.redaction,
      masked: input.diagnostics.redaction.masked + maskedInTypedText,
    },
  };
  return {
    schema: REPORT_SCHEMA,
    createdAt: new Date(input.now ?? Date.now()).toISOString(),
    locale: input.locale,
    category: input.category,
    description,
    ...(contact ? { contact } : {}),
    ...(context ? { context } : {}),
    diagnostics,
    attachments: (input.attachments ?? []).map((a) => ({
      kind: a.kind,
      contentType: a.blob.type,
      size: a.blob.size,
      ...(a.note ? { note: a.note.slice(0, 200) } : {}),
    })),
  };
}

export function buildReportForm(
  payload: ReportPayload,
  attachments: ReportAttachment[] = [],
  turnstileToken?: string | null,
): FormData {
  const form = new FormData();
  form.set(
    "report",
    new Blob([JSON.stringify(payload)], { type: "application/json" }),
    "report.json",
  );
  for (const a of attachments) {
    form.set(
      `${ATTACHMENT_FIELD_PREFIX}${a.kind}`,
      a.blob,
      ATTACHMENT_KINDS[a.kind].storedName(a.blob.type),
    );
  }
  // Real browsers always send the honeypot empty.
  form.set(HONEYPOT_FIELD, "");
  if (turnstileToken) form.set(TURNSTILE_FIELD, turnstileToken);
  return form;
}

export type SubmitFailureReason =
  | "offline"
  | "network"
  /** A few reports within a minute. */
  | "rate-limited"
  /** This sender has sent as many as one day allows. */
  | "daily-limit"
  /** The day's space is used up, by whoever. Not the sender's doing. */
  | "inbox-full"
  | "too-large"
  | "rejected"
  | "server";

export type SubmitResult =
  | {
      ok: true;
      id: string;
      /** Lets this browser ask what became of the report. Null from an intake without that. */
      statusKey: string | null;
      /** Files that arrived but could not be stored; the report itself was. */
      dropped: AttachmentKind[];
    }
  | { ok: false; reason: SubmitFailureReason; status?: number; detail?: string };

export interface SubmitOptions {
  endpoint: string;
  turnstileToken?: string | null;
  /** Filled-in honeypot value, only ever set by the hidden form field. */
  honeypot?: string;
  fetchImpl?: typeof fetch;
  signal?: AbortSignal;
  timeoutMs?: number;
  online?: boolean;
}

export async function submitReport(
  payload: ReportPayload,
  attachments: ReportAttachment[],
  options: SubmitOptions,
): Promise<SubmitResult> {
  if (options.online === false) return { ok: false, reason: "offline" };
  // Cancelled before it started (the dialog was closed while a file was being read).
  if (options.signal?.aborted) return { ok: false, reason: "network", detail: "cancelled" };
  const form = buildReportForm(payload, attachments, options.turnstileToken);
  if (options.honeypot) form.set(HONEYPOT_FIELD, options.honeypot);
  const doFetch = options.fetchImpl ?? fetch;
  const timeout = new AbortController();
  const timer = setTimeout(() => timeout.abort(), options.timeoutMs ?? 45_000);
  const onOuterAbort = () => timeout.abort();
  options.signal?.addEventListener("abort", onOuterAbort, { once: true });
  try {
    const res = await doFetch(`${options.endpoint.replace(/\/+$/, "")}/reports`, {
      method: "POST",
      body: form,
      signal: timeout.signal,
      credentials: "omit",
      referrerPolicy: "no-referrer",
    });
    let body: Record<string, unknown> = {};
    try {
      body = (await res.json()) as typeof body;
    } catch {
      // not JSON: handled by the status checks below
    }
    if (res.ok && body.ok === true && typeof body.id === "string" && REPORT_ID_PATTERN.test(body.id)) {
      const { statusKey, dropped } = body;
      return {
        ok: true,
        id: body.id,
        statusKey: typeof statusKey === "string" && STATUS_KEY_PATTERN.test(statusKey) ? statusKey : null,
        dropped: ATTACHMENT_KIND_IDS.filter((kind) => Array.isArray(dropped) && dropped.includes(kind)),
      };
    }
    const detail =
      Array.isArray(body.errors) && body.errors.length > 0
        ? String(body.errors[0]).slice(0, 200)
        : typeof body.message === "string"
          ? body.message.slice(0, 200)
          : undefined;
    const reason: SubmitFailureReason =
      res.status === 429
        ? body.error === "inbox_full"
          ? "inbox-full"
          : body.error === "daily_limit"
            ? "daily-limit"
            : "rate-limited"
        : res.status === 413
          ? "too-large"
          : res.status >= 500 || res.ok
            ? "server"
            : "rejected";
    return { ok: false, reason, status: res.status, detail };
  } catch (e) {
    return {
      ok: false,
      reason: "network",
      detail: e instanceof Error ? e.message.slice(0, 200) : undefined,
    };
  } finally {
    clearTimeout(timer);
    options.signal?.removeEventListener("abort", onOuterAbort);
  }
}

/**
 * The same report as text, for when it cannot be sent and its owner posts it in Discord or on
 * Reddit instead. Everyone can read it there, so the contact is left out and the description
 * goes through the filter for public text. Files are listed but not embedded.
 */
export function serializeReportForFallback(payload: ReportPayload): string {
  const { contact: _private, ...rest } = payload;
  return JSON.stringify(
    {
      note:
        "AirReps Studio problem report (not sent). Share this with the maintainers. " +
        "Bluetooth addresses, serial numbers and contact details are left out, and so are attached files.",
      ...rest,
      description: publicText(payload.description),
    },
    null,
    2,
  );
}

export function fallbackFileName(payload: ReportPayload): string {
  const stamp = payload.createdAt.replace(/[-:]/g, "").replace(/\.\d+/, "").replace("T", "-").slice(0, 13);
  return `airreps-studio-report-${stamp}.json`;
}
