/**
 * AirReps Studio problem-report intake (Cloudflare Worker).
 *
 * A separate Worker from the firmware OTA proxy on purpose: the two share no
 * code path, no bindings and no deploy, so intake changes can never break
 * firmware downloads.
 *
 * Public surface
 *   POST /reports                         multipart report from the Studio web app
 *   POST /reports/status                  { reports: [{ id, key }] }, the state of the sender's
 *                                         own reports and nothing else about them
 *   GET  /health
 *
 * Maintainer surface (Bearer token = the ADMIN_TOKEN secret, no CORS)
 *   GET    /admin/reports                 list, newest first (?status=&category=&locale=&since=&before=&limit=)
 *   GET    /admin/reports/:id             index row + full report JSON
 *   GET    /admin/reports/:id/attachments/:name
 *   PATCH  /admin/reports/:id             { status?, issueUrl?, answer?, fixedIn?, questions? }
 *   DELETE /admin/reports/:id
 *
 * Storage
 *   - report JSON + attachments: private blob store (R2 when bound, otherwise KV)
 *   - index: D1 `reports` table, one row per report
 *   - everything is deleted after REPORT_RETENTION_DAYS (hourly cron + store expiry)
 *
 * Abuse controls for an unauthenticated endpoint
 *   - Origin allowlist, POST only, multipart only
 *   - hard caps per part and for the whole body (enforced while reading, not
 *     trusting Content-Length), strict schema validation, image magic bytes, plain text
 *   - honeypot field
 *   - per-sender burst limit (Workers rate limiting binding) and per-sender + global
 *     daily caps in D1; the address is only ever used as a salted, day-scoped hash,
 *     and an IPv6 sender is a whole /64
 *   - optional Turnstile check (TURNSTILE_SECRET_KEY). Reports without it get only a
 *     part of the day's room and of the file space, so they can't shut out the others
 *   - a report whose files can't be kept is still kept, without them
 */

import {
  ATTACHMENT_FIELD_PREFIX,
  ATTACHMENT_KINDS,
  FIXED_IN_PATTERN,
  HONEYPOT_FIELD,
  LANGUAGE_TAG_PATTERN,
  PUBLIC_ANSWERS,
  REPORT_CATEGORIES,
  REPORT_ID_PATTERN,
  REPORT_LIMITS,
  REPORT_RETENTION_DAYS,
  REPORT_STATUSES,
  SENDER_QUESTIONS,
  STATUS_KEY_PATTERN,
  STATUS_MAX_REPORTS,
  TURNSTILE_FIELD,
  isPlainText,
  knownQuestions,
  reportIdFromBytes,
  sniffImageType,
  validateReportPayload,
  type AttachmentKind,
  type AttachmentKindSpec,
  type PublicAnswer,
  type ReportPayload,
  type ReportStatus,
  type ReportStatusAnswer,
  type ReportStatusQuery,
} from "../../../src/report/schema";
import { buildWebhookBody, summarizeReport } from "../../../src/report/summary";
import { senderKey } from "../../shared/sender";
import { createBlobStore, type BlobStore } from "./storage";

export interface ReportsEnv {
  REPORTS_DB: D1Database;
  /** Blob store used until R2 is enabled on the account. */
  REPORTS_KV?: KVNamespace;
  /** Preferred blob store. Bind it and new reports go here; old ones stay readable. */
  REPORTS_BUCKET?: R2Bucket;
  SUBMIT_LIMITER?: RateLimit;
  STATUS_LIMITER?: RateLimit;
  ADMIN_TOKEN?: string;
  IP_HASH_SALT?: string;
  TURNSTILE_SECRET_KEY?: string;
  /** "off" | "soft" | "required". Defaults to "soft" when a secret key is set. */
  TURNSTILE_MODE?: string;
  REPORT_WEBHOOK_URL?: string;
  /** Daily caps, overridable per deploy. */
  DAILY_LIMIT_PER_IP?: string;
  DAILY_LIMIT_PER_IP_UNVERIFIED?: string;
  DAILY_LIMIT_GLOBAL?: string;
  DAILY_LIMIT_GLOBAL_UNVERIFIED?: string;
  /** Room for attached files in MB, all of it and the part reports without the human check get. */
  FILE_BUDGET_MB?: string;
  FILE_BUDGET_MB_UNVERIFIED?: string;
}

export const ALLOWED_ORIGINS = new Set<string>([
  "https://studio.airpodsreplicas.com",
  "http://localhost:5173",
  "http://127.0.0.1:5173",
  "http://localhost:4173",
  "http://127.0.0.1:4173",
]);

const DAY_MS = 24 * 60 * 60 * 1000;
const RETENTION_MS = REPORT_RETENTION_DAYS * DAY_MS;
/**
 * One sweep deletes at most this many reports, in batches, so a single run stays
 * well inside the per-invocation limit on storage calls (a report is up to five
 * of them). The sweep runs hourly, which clears far more than a day's intake cap.
 */
const RETENTION_BATCH = 50;
const RETENTION_MAX_PER_RUN = 150;
const DEFAULT_DAILY_PER_IP = 10;
const DEFAULT_DAILY_PER_IP_UNVERIFIED = 4;
const DEFAULT_DAILY_GLOBAL = 250;
/** The rest of the day's room is only for senders who passed the human check. */
const DEFAULT_DAILY_GLOBAL_UNVERIFIED = 60;
/** Files stop being kept here, long before the store (1 GB) is too full for the text of a report. */
const DEFAULT_FILE_BUDGET_MB = 700;
const DEFAULT_FILE_BUDGET_MB_UNVERIFIED = 200;
const STATUS_BODY_MAX_BYTES = 4 * 1024;
const TURNSTILE_VERIFY_URL = "https://challenges.cloudflare.com/turnstile/v0/siteverify";
const ALLOWED_FIELDS = new Set<string>([
  "report",
  HONEYPOT_FIELD,
  TURNSTILE_FIELD,
  ...Object.keys(ATTACHMENT_KINDS).map((k) => `${ATTACHMENT_FIELD_PREFIX}${k}`),
]);

class HttpError extends Error {
  constructor(
    readonly status: number,
    readonly code: string,
    message: string,
    readonly extra: Record<string, unknown> = {},
    readonly headers: Record<string, string> = {},
  ) {
    super(message);
  }
}

function corsHeaders(origin: string | null): Headers {
  const headers = new Headers();
  headers.set("Vary", "Origin");
  if (origin && ALLOWED_ORIGINS.has(origin)) {
    headers.set("Access-Control-Allow-Origin", origin);
    headers.set("Access-Control-Allow-Methods", "POST, OPTIONS");
    headers.set("Access-Control-Allow-Headers", "Content-Type");
    headers.set("Access-Control-Expose-Headers", "Retry-After");
    headers.set("Access-Control-Max-Age", "86400");
  }
  return headers;
}

function json(
  body: unknown,
  status: number,
  origin: string | null,
  extraHeaders: Record<string, string> = {},
): Response {
  const headers = corsHeaders(origin);
  headers.set("Content-Type", "application/json; charset=utf-8");
  headers.set("Cache-Control", "no-store");
  headers.set("X-Content-Type-Options", "nosniff");
  for (const [k, v] of Object.entries(extraHeaders)) headers.set(k, v);
  return new Response(JSON.stringify(body), { status, headers });
}

function toHex(bytes: Uint8Array): string {
  let out = "";
  for (const b of bytes) out += b.toString(16).padStart(2, "0");
  return out;
}

async function sha256(text: string): Promise<Uint8Array> {
  return new Uint8Array(await crypto.subtle.digest("SHA-256", new TextEncoder().encode(text)));
}

/** Constant-time comparison of two secrets (compares fixed-length digests). */
export async function secretsMatch(a: string, b: string): Promise<boolean> {
  const [da, db] = await Promise.all([sha256(a), sha256(b)]);
  let diff = 0;
  for (let i = 0; i < da.length; i++) diff |= da[i] ^ db[i];
  return diff === 0;
}

/** Read the request body, refusing to buffer more than `maxBytes`. */
async function readBodyCapped(request: Request, maxBytes: number): Promise<Uint8Array> {
  const declared = request.headers.get("Content-Length");
  if (declared !== null) {
    const n = Number(declared);
    if (!Number.isFinite(n) || n < 0) throw new HttpError(400, "bad_request", "Bad Content-Length");
    if (n > maxBytes) throw new HttpError(413, "too_large", "Report is too large");
  }
  if (!request.body) throw new HttpError(400, "bad_request", "Empty body");
  const reader = request.body.getReader();
  const chunks: Uint8Array[] = [];
  let total = 0;
  for (;;) {
    const { done, value } = await reader.read();
    if (done) break;
    total += value.byteLength;
    if (total > maxBytes) {
      await reader.cancel().catch(() => {});
      throw new HttpError(413, "too_large", "Report is too large");
    }
    chunks.push(value);
  }
  const out = new Uint8Array(total);
  let offset = 0;
  for (const chunk of chunks) {
    out.set(chunk, offset);
    offset += chunk.byteLength;
  }
  return out;
}

interface ParsedSubmission {
  payload: ReportPayload;
  reportJson: string;
  attachments: Array<{
    kind: AttachmentKind;
    name: string;
    contentType: string;
    bytes: ArrayBuffer;
  }>;
  turnstileToken: string | null;
  totalBytes: number;
}

function isFile(value: unknown): value is File {
  return typeof value === "object" && value !== null && typeof (value as File).arrayBuffer === "function";
}

/** Parse and validate the multipart body. Throws HttpError for anything off-spec. */
export async function parseSubmission(request: Request): Promise<ParsedSubmission> {
  const contentType = request.headers.get("Content-Type") ?? "";
  if (!/^multipart\/form-data\s*;\s*boundary=/i.test(contentType)) {
    throw new HttpError(415, "unsupported_media_type", "Expected multipart/form-data");
  }
  const body = await readBodyCapped(request, REPORT_LIMITS.totalMaxBytes);
  let form: FormData;
  try {
    form = await new Response(body, { headers: { "Content-Type": contentType } }).formData();
  } catch {
    throw new HttpError(400, "bad_request", "Malformed multipart body");
  }

  const seen = new Set<string>();
  for (const [name] of form.entries()) {
    if (!ALLOWED_FIELDS.has(name)) {
      throw new HttpError(422, "invalid", "Unknown form field", { errors: [`form.${name.slice(0, 40)}: unknown field`] });
    }
    if (seen.has(name)) {
      throw new HttpError(422, "invalid", "Duplicate form field", { errors: [`form.${name}: sent twice`] });
    }
    seen.add(name);
  }

  // Bots fill every input they find; people never see this one.
  const honeypot = form.get(HONEYPOT_FIELD);
  if (honeypot !== null && (typeof honeypot !== "string" || honeypot.trim() !== "")) {
    throw new HttpError(422, "rejected", "Report rejected");
  }

  const reportPart = form.get("report");
  if (!isFile(reportPart)) {
    throw new HttpError(422, "invalid", "Missing report", { errors: ["form.report: expected a JSON file part"] });
  }
  if (!/^application\/json\b/i.test(reportPart.type)) {
    throw new HttpError(415, "unsupported_media_type", "Report part must be application/json");
  }
  if (reportPart.size > REPORT_LIMITS.jsonMaxBytes) {
    throw new HttpError(413, "too_large", "Report details are too large");
  }
  const reportJson = await reportPart.text();
  let parsed: unknown;
  try {
    parsed = JSON.parse(reportJson);
  } catch {
    throw new HttpError(422, "invalid", "Report is not valid JSON", { errors: ["form.report: not valid JSON"] });
  }
  const validation = validateReportPayload(parsed);
  if (!validation.ok) {
    throw new HttpError(422, "invalid", "Report failed validation", { errors: validation.errors });
  }
  const payload = validation.value;

  const attachments: ParsedSubmission["attachments"] = [];
  const kinds = Object.keys(ATTACHMENT_KINDS) as AttachmentKind[];
  for (const kind of kinds) {
    const part = form.get(`${ATTACHMENT_FIELD_PREFIX}${kind}`);
    const listed = payload.attachments.find((a) => a.kind === kind);
    if (part === null) {
      if (listed) {
        throw new HttpError(422, "invalid", "Attachment missing", { errors: [`attachment.${kind}: listed but not sent`] });
      }
      continue;
    }
    const spec: AttachmentKindSpec = ATTACHMENT_KINDS[kind];
    if (!isFile(part)) {
      throw new HttpError(422, "invalid", "Attachment malformed", { errors: [`attachment.${kind}: expected a file part`] });
    }
    if (!listed) {
      throw new HttpError(422, "invalid", "Attachment not listed", { errors: [`attachment.${kind}: sent but not listed`] });
    }
    if (part.size === 0 || part.size > spec.maxBytes) {
      throw new HttpError(413, "too_large", `Attachment "${kind}" is too large`);
    }
    if (!spec.contentTypes.includes(part.type) || part.type !== listed.contentType) {
      throw new HttpError(415, "unsupported_media_type", `Attachment "${kind}" has an unsupported type`);
    }
    if (part.size !== listed.size) {
      throw new HttpError(422, "invalid", "Attachment size mismatch", { errors: [`attachment.${kind}: size differs from the manifest`] });
    }
    const bytes = await part.arrayBuffer();
    if (part.type.startsWith("image/")) {
      const sniffed = sniffImageType(new Uint8Array(bytes, 0, Math.min(16, bytes.byteLength)));
      if (sniffed !== part.type) {
        throw new HttpError(415, "unsupported_media_type", `Attachment "${kind}" is not a valid image`);
      }
    } else if (part.type === "text/plain" && !isPlainText(new Uint8Array(bytes))) {
      throw new HttpError(415, "unsupported_media_type", `Attachment "${kind}" is not plain text`);
    }
    attachments.push({ kind, name: spec.storedName(part.type), contentType: part.type, bytes });
  }

  const token = form.get(TURNSTILE_FIELD);
  return {
    payload,
    reportJson,
    attachments,
    turnstileToken: typeof token === "string" && token.length > 0 && token.length <= 2048 ? token : null,
    totalBytes: body.byteLength,
  };
}

function turnstileMode(env: ReportsEnv): "off" | "soft" | "required" {
  if (!env.TURNSTILE_SECRET_KEY) return "off";
  const mode = (env.TURNSTILE_MODE ?? "soft").toLowerCase();
  return mode === "required" || mode === "off" ? mode : "soft";
}

async function verifyTurnstile(env: ReportsEnv, token: string | null, ip: string): Promise<boolean> {
  if (!token || !env.TURNSTILE_SECRET_KEY) return false;
  try {
    const body = new URLSearchParams({ secret: env.TURNSTILE_SECRET_KEY, response: token });
    if (ip) body.set("remoteip", ip);
    const res = await fetch(TURNSTILE_VERIFY_URL, {
      method: "POST",
      body,
      signal: AbortSignal.timeout(5000),
    });
    const data = (await res.json()) as { success?: boolean };
    return data.success === true;
  } catch {
    return false;
  }
}

function intVar(raw: string | undefined, fallback: number): number {
  const n = Number(raw);
  return Number.isInteger(n) && n > 0 ? n : fallback;
}

/** Atomically bump a counter and return its new value. */
async function bumpCounter(db: D1Database, bucket: string, expiresAt: number): Promise<number> {
  const row = await db
    .prepare(
      "INSERT INTO rate_counters (bucket, count, expires_at) VALUES (?1, 1, ?2) " +
        "ON CONFLICT(bucket) DO UPDATE SET count = count + 1 RETURNING count",
    )
    .bind(bucket, expiresAt)
    .first<{ count: number }>();
  return row?.count ?? 1;
}

function secondsUntilUtcMidnight(now: number): number {
  return Math.max(60, Math.ceil((Math.floor(now / DAY_MS) * DAY_MS + DAY_MS - now) / 1000));
}

function blobKey(id: string, name: string): string {
  return `reports/${id}/${name}`;
}

interface ReportRow {
  id: string;
  created_at: number;
  updated_at: number;
  status: ReportStatus;
  category: string;
  locale: string;
  app_version: string | null;
  platform: string | null;
  transport: string | null;
  family: string | null;
  model: string | null;
  firmware: string | null;
  connected: number;
  demo: number;
  has_contact: number;
  verified: number;
  excerpt: string;
  attachments: string;
  bytes: number;
  issue_url: string | null;
  status_key_hash: string | null;
  public_answer: PublicAnswer | null;
  fixed_in: string | null;
  questions: string | null;
}

function parseJson(text: string | null): unknown {
  try {
    return JSON.parse(text ?? "null");
  } catch {
    return null;
  }
}

/** The index row as the maintainers see it. The key hash stays out of it. */
function adminRow(row: ReportRow): Record<string, unknown> {
  return {
    id: row.id,
    createdAt: new Date(row.created_at).toISOString(),
    updatedAt: new Date(row.updated_at).toISOString(),
    expiresAt: new Date(row.created_at + RETENTION_MS).toISOString(),
    status: row.status,
    category: row.category,
    locale: row.locale,
    appVersion: row.app_version,
    platform: row.platform,
    transport: row.transport,
    family: row.family,
    model: row.model,
    firmware: row.firmware,
    connected: row.connected === 1,
    demo: row.demo === 1,
    hasContact: row.has_contact === 1,
    verified: row.verified === 1,
    excerpt: row.excerpt,
    attachments: parseJson(row.attachments) ?? [],
    bytes: row.bytes,
    issueUrl: row.issue_url,
    answer: row.public_answer,
    fixedIn: row.fixed_in,
    questions: knownQuestions(parseJson(row.questions)),
  };
}

async function notifyWebhook(env: ReportsEnv, id: string, payload: ReportPayload): Promise<void> {
  const url = env.REPORT_WEBHOOK_URL;
  if (!url || !/^https:\/\//i.test(url)) return;
  try {
    await fetch(url, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(buildWebhookBody(summarizeReport(id, payload))),
      signal: AbortSignal.timeout(5000),
    });
  } catch (err) {
    console.error(JSON.stringify({ event: "webhook_failed", id, message: errorText(err) }));
  }
}

/** One attached file in the index. `dropped` says why it could not be kept. */
interface ManifestEntry {
  kind: AttachmentKind;
  name: string;
  contentType: string;
  size: number;
  note?: string;
  dropped?: "no-room" | "store-failed";
}

async function limitBurst(limiter: RateLimit | undefined, key: string): Promise<void> {
  if (!limiter) return;
  const { success } = await limiter.limit({ key });
  if (!success) {
    throw new HttpError(429, "rate_limited", "Too many requests, try again in a minute", {}, { "Retry-After": "60" });
  }
}

/** Counts this report against every daily cap that applies to it. Throws when one is used up. */
async function claimDailyRoom(
  env: ReportsEnv,
  sender: { key: string; tight: boolean },
  now: number,
  day: string,
): Promise<void> {
  const db = env.REPORTS_DB;
  const expiresAt = now + 2 * DAY_MS;
  const headers = { "Retry-After": String(secondsUntilUtcMidnight(now)) };
  const perSender = sender.tight
    ? intVar(env.DAILY_LIMIT_PER_IP_UNVERIFIED, DEFAULT_DAILY_PER_IP_UNVERIFIED)
    : intVar(env.DAILY_LIMIT_PER_IP, DEFAULT_DAILY_PER_IP);
  if ((await bumpCounter(db, `ip:${day}:${sender.key}`, expiresAt)) > perSender) {
    // Its own code as well: "try again in a minute" would be wrong until midnight.
    throw new HttpError(429, "daily_limit", "Daily report limit reached", {}, headers);
  }
  // `inbox_full` is about everybody's reports, so Studio must not blame this sender for it.
  const inboxFull = (cap: string) => {
    console.error(JSON.stringify({ event: "daily_cap_hit", cap, day }));
    return new HttpError(429, "inbox_full", "The inbox is full for today, try again tomorrow", {}, headers);
  };
  if (sender.tight) {
    const cap = intVar(env.DAILY_LIMIT_GLOBAL_UNVERIFIED, DEFAULT_DAILY_GLOBAL_UNVERIFIED);
    if ((await bumpCounter(db, `unverified:${day}`, expiresAt)) > cap) throw inboxFull("unverified");
  }
  const cap = intVar(env.DAILY_LIMIT_GLOBAL, DEFAULT_DAILY_GLOBAL);
  if ((await bumpCounter(db, `global:${day}`, expiresAt)) > cap) throw inboxFull("global");
}

/** Whether files of this report still fit, see DEFAULT_FILE_BUDGET_MB. */
async function hasRoomForFiles(env: ReportsEnv, tight: boolean, size: number): Promise<boolean> {
  const used = await env.REPORTS_DB.prepare(
    "SELECT COALESCE(SUM(bytes), 0) AS total, COALESCE(SUM(CASE WHEN verified = 0 THEN bytes END), 0) AS unverified FROM reports",
  ).first<{ total: number; unverified: number }>();
  const mb = 1024 * 1024;
  if ((used?.total ?? 0) + size > intVar(env.FILE_BUDGET_MB, DEFAULT_FILE_BUDGET_MB) * mb) return false;
  const tightBudget = intVar(env.FILE_BUDGET_MB_UNVERIFIED, DEFAULT_FILE_BUDGET_MB_UNVERIFIED) * mb;
  return !tight || (used?.unverified ?? 0) + size <= tightBudget;
}

/** What the index will say about the attached files. */
function buildManifest(submission: ParsedSubmission, hasRoom: boolean): ManifestEntry[] {
  return submission.attachments.map((file) => {
    const note = submission.payload.attachments.find((entry) => entry.kind === file.kind)?.note;
    return {
      kind: file.kind,
      name: file.name,
      contentType: file.contentType,
      size: file.bytes.byteLength,
      ...(note ? { note } : {}),
      ...(hasRoom ? {} : { dropped: "no-room" }),
    };
  });
}

/** Bytes the report takes up in the store. */
function storedBytes(reportJson: string, manifest: ManifestEntry[]): number {
  const files = manifest.reduce((sum, entry) => sum + (entry.dropped ? 0 : entry.size), 0);
  return new TextEncoder().encode(reportJson).byteLength + files;
}

/** Stores the files one by one. One that fails is marked in the manifest and never costs the report. */
async function storeFiles(
  store: BlobStore,
  id: string,
  files: ParsedSubmission["attachments"],
  manifest: ManifestEntry[],
): Promise<void> {
  for (const entry of manifest) {
    const file = files.find((f) => f.kind === entry.kind);
    if (!file || entry.dropped) continue;
    try {
      await store.put(blobKey(id, entry.name), file.bytes, entry.contentType);
    } catch (err) {
      entry.dropped = "store-failed";
      console.error(JSON.stringify({ event: "file_dropped", id, kind: entry.kind, message: errorText(err) }));
    }
  }
}

function errorText(err: unknown): string {
  return err instanceof Error ? err.message : "error";
}

/** The key the sender of a request is counted under today. */
function countedAs(request: Request, env: ReportsEnv, day: string): Promise<string> {
  if (!env.IP_HASH_SALT) throw new HttpError(503, "unavailable", "Report intake is not configured");
  return senderKey(request, env.IP_HASH_SALT, day);
}

async function handleSubmit(
  request: Request,
  env: ReportsEnv,
  ctx: ExecutionContext,
  origin: string,
): Promise<Response> {
  const now = Date.now();
  const day = new Date(now).toISOString().slice(0, 10);
  const key = await countedAs(request, env, day);

  // 1. Burst limit before any body is read.
  await limitBurst(env.SUBMIT_LIMITER, key);

  // 2. Size caps, multipart parse, honeypot, schema.
  const submission = await parseSubmission(request);

  // 3. Turnstile (when configured).
  const mode = turnstileMode(env);
  const ip = request.headers.get("CF-Connecting-IP") ?? "";
  const verified = mode === "off" ? false : await verifyTurnstile(env, submission.turnstileToken, ip);
  if (mode === "required" && !verified) {
    throw new HttpError(403, "challenge_failed", "Could not confirm you are human, try again");
  }

  // 4. Daily caps, tighter for a sender who did not pass the check.
  const tight = mode === "soft" && !verified;
  await claimDailyRoom(env, { key, tight }, now, day);

  // 5. Claim an ID in the index, then write the blobs.
  const { payload } = submission;
  const summary = summarizeReport("", payload);
  const statusKey = toHex(crypto.getRandomValues(new Uint8Array(16)));
  const size = submission.attachments.reduce((sum, a) => sum + a.bytes.byteLength, 0);
  const hasRoom = size === 0 || (await hasRoomForFiles(env, tight, size));
  if (!hasRoom) console.error(JSON.stringify({ event: "file_budget_hit", tight }));
  const manifest = buildManifest(submission, hasRoom);
  let id: string | null = null;
  for (let attempt = 0; attempt < 4 && !id; attempt++) {
    const candidate = reportIdFromBytes(crypto.getRandomValues(new Uint8Array(16)));
    if (!candidate) continue;
    const result = await env.REPORTS_DB.prepare(
      "INSERT OR IGNORE INTO reports (id, created_at, updated_at, status, category, locale, app_version, platform, " +
        "transport, family, model, firmware, connected, demo, has_contact, verified, excerpt, attachments, bytes, status_key_hash) " +
        "VALUES (?1, ?2, ?2, 'new', ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11, ?12, ?13, ?14, ?15, ?16, ?17, ?18)",
    )
      .bind(
        candidate,
        now,
        payload.category,
        payload.locale,
        summary.appVersion,
        summary.platform,
        summary.transport,
        summary.family,
        summary.model,
        summary.firmware,
        summary.connected ? 1 : 0,
        summary.demo ? 1 : 0,
        payload.contact && payload.contact.trim() ? 1 : 0,
        verified ? 1 : 0,
        summary.description,
        JSON.stringify(manifest),
        storedBytes(submission.reportJson, manifest),
        toHex(await sha256(statusKey)),
      )
      .run();
    if (result.meta.changes === 1) id = candidate;
  }
  if (!id) throw new HttpError(500, "server_error", "Could not allocate a report ID");

  const store = createBlobStore(env);
  try {
    await store.put(blobKey(id, "report.json"), submission.reportJson, "application/json");
  } catch (err) {
    await env.REPORTS_DB.prepare("DELETE FROM reports WHERE id = ?1").bind(id).run();
    console.error(JSON.stringify({ event: "store_failed", message: errorText(err) }));
    throw new HttpError(500, "server_error", "Could not store the report");
  }

  await storeFiles(store, id, submission.attachments, manifest);
  const dropped = manifest.filter((entry) => entry.dropped).map((entry) => entry.kind);
  const bytes = storedBytes(submission.reportJson, manifest);
  if (hasRoom && dropped.length > 0) {
    await env.REPORTS_DB.prepare("UPDATE reports SET attachments = ?1, bytes = ?2 WHERE id = ?3")
      .bind(JSON.stringify(manifest), bytes, id)
      .run();
  }

  console.log(
    JSON.stringify({
      event: "report_stored",
      id,
      category: payload.category,
      family: summary.family,
      attachments: manifest.map((entry) => entry.kind),
      dropped,
      bytes,
      verified,
    }),
  );
  ctx.waitUntil(notifyWebhook(env, id, payload));
  return json({ ok: true, id, statusKey, dropped, retentionDays: REPORT_RETENTION_DAYS }, 201, origin);
}

function parseStatusQuery(body: Uint8Array): ReportStatusQuery[] {
  let list: unknown;
  try {
    list = (JSON.parse(new TextDecoder().decode(body)) as { reports?: unknown } | null)?.reports;
  } catch {
    list = null;
  }
  const valid = (entry: unknown): entry is ReportStatusQuery => {
    const { id, key } = (entry ?? {}) as Partial<Record<keyof ReportStatusQuery, unknown>>;
    return typeof id === "string" && REPORT_ID_PATTERN.test(id) && typeof key === "string" && STATUS_KEY_PATTERN.test(key);
  };
  if (!Array.isArray(list) || list.length === 0 || list.length > STATUS_MAX_REPORTS || !list.every(valid)) {
    throw new HttpError(400, "bad_request", `Expected { reports: [{ id, key }] } with 1 to ${STATUS_MAX_REPORTS} entries`);
  }
  return list;
}

type StatusRow = Pick<ReportRow, "id" | "status" | "status_key_hash" | "public_answer" | "fixed_in" | "questions">;

function senderAnswer(row: StatusRow): Omit<ReportStatusAnswer, "id"> {
  if (row.public_answer === "fixed") return { state: "fixed", ...(row.fixed_in ? { fixedIn: row.fixed_in } : {}) };
  if (row.public_answer === "needs-answer") {
    return { state: "needs-answer", questions: knownQuestions(parseJson(row.questions)) };
  }
  if (row.public_answer) return { state: row.public_answer };
  const byStatus = { new: "received", triaged: "looking", closed: "closed" } as const;
  return { state: byStatus[row.status] };
}

/**
 * What became of the sender's own reports. A wrong key and a deleted report get the same
 * answer, so report IDs, which people quote in public, can't be tried out here.
 */
async function handleStatus(request: Request, env: ReportsEnv, origin: string): Promise<Response> {
  const day = new Date().toISOString().slice(0, 10);
  await limitBurst(env.STATUS_LIMITER, await countedAs(request, env, day));
  const queries = parseStatusQuery(await readBodyCapped(request, STATUS_BODY_MAX_BYTES));
  const { results } = await env.REPORTS_DB.prepare(
    "SELECT id, status, status_key_hash, public_answer, fixed_in, questions FROM reports " +
      `WHERE id IN (${queries.map((_, i) => `?${i + 1}`).join(", ")})`,
  )
    .bind(...queries.map((q) => q.id))
    .all<StatusRow>();
  const reports: ReportStatusAnswer[] = [];
  for (const { id, key } of queries) {
    const row = results.find((r) => r.id === id);
    const mine = await secretsMatch(toHex(await sha256(key)), row?.status_key_hash ?? "");
    reports.push(row && mine ? { id, ...senderAnswer(row) } : { id, state: "gone" });
  }
  return json({ ok: true, reports }, 200, origin);
}

async function requireAdmin(request: Request, env: ReportsEnv): Promise<void> {
  if (!env.ADMIN_TOKEN) throw new HttpError(503, "unavailable", "Admin access is not configured");
  const header = request.headers.get("Authorization") ?? "";
  const m = /^Bearer\s+(\S+)$/i.exec(header);
  if (!m || !(await secretsMatch(m[1], env.ADMIN_TOKEN))) {
    throw new HttpError(401, "unauthorized", "Unauthorized", {}, { "WWW-Authenticate": "Bearer" });
  }
}

function parseSince(raw: string | null): number | null {
  if (!raw) return null;
  const rel = /^(\d{1,4})([hdw])$/.exec(raw);
  if (rel) {
    const unit = rel[2] === "h" ? DAY_MS / 24 : rel[2] === "d" ? DAY_MS : 7 * DAY_MS;
    return Date.now() - Number(rel[1]) * unit;
  }
  const n = /^\d{10,13}$/.test(raw) ? Number(raw) : Date.parse(raw);
  if (!Number.isFinite(n)) throw new HttpError(400, "bad_request", "Bad 'since' value");
  return n;
}

async function loadRow(env: ReportsEnv, id: string): Promise<ReportRow> {
  const row = await env.REPORTS_DB.prepare("SELECT * FROM reports WHERE id = ?1").bind(id).first<ReportRow>();
  if (!row) throw new HttpError(404, "not_found", "No such report");
  return row;
}

function blobNames(row: ReportRow): string[] {
  const names = ["report.json"];
  for (const a of (parseJson(row.attachments) ?? []) as Array<{ name?: unknown; dropped?: unknown }>) {
    if (!a.dropped && typeof a.name === "string" && /^[A-Za-z0-9._-]{1,80}$/.test(a.name)) names.push(a.name);
  }
  return names;
}

async function deleteReport(env: ReportsEnv, row: ReportRow): Promise<void> {
  await createBlobStore(env).delete(blobNames(row).map((n) => blobKey(row.id, n)));
  await env.REPORTS_DB.prepare("DELETE FROM reports WHERE id = ?1").bind(row.id).run();
}

type PatchedFields = Pick<ReportRow, "status" | "issue_url" | "public_answer" | "fixed_in" | "questions">;

/** The row with a maintainer's changes. A field that is left out stays as it is. */
function applyPatch(row: ReportRow, body: Record<string, unknown>): PatchedFields {
  const next: PatchedFields = {
    status: row.status,
    issue_url: row.issue_url,
    public_answer: row.public_answer,
    fixed_in: row.fixed_in,
    questions: row.questions,
  };
  if (body.status !== undefined) {
    if (!(REPORT_STATUSES as readonly unknown[]).includes(body.status)) {
      throw new HttpError(400, "bad_request", `status must be one of ${REPORT_STATUSES.join(", ")}`);
    }
    next.status = body.status as ReportStatus;
    // A closed report has nothing left to look at or to ask. "Fixed" is worth keeping.
    if (next.status === "closed" && next.public_answer !== "fixed") {
      next.public_answer = null;
      next.questions = null;
    }
  }
  if (body.issueUrl !== undefined) {
    const url = body.issueUrl;
    if (url !== null && (typeof url !== "string" || !/^https:\/\/github\.com\/[\w.-]+\/[\w.-]+\/issues\/\d+$/.test(url))) {
      throw new HttpError(400, "bad_request", "issueUrl must be a GitHub issue URL or null");
    }
    next.issue_url = url;
  }
  if (body.answer !== undefined) {
    const { answer, fixedIn, questions } = body;
    if (answer !== null && !(PUBLIC_ANSWERS as readonly unknown[]).includes(answer)) {
      throw new HttpError(400, "bad_request", `answer must be one of ${PUBLIC_ANSWERS.join(", ")} or null`);
    }
    if (answer === "fixed" && (typeof fixedIn !== "string" || !FIXED_IN_PATTERN.test(fixedIn))) {
      throw new HttpError(400, "bad_request", "fixedIn must be a Studio version such as 2.0.0");
    }
    const asked = answer === "needs-answer" ? knownQuestions(questions) : [];
    if (answer === "needs-answer" && (asked.length === 0 || asked.length !== (questions as unknown[]).length)) {
      throw new HttpError(400, "bad_request", `questions must be a list of ${SENDER_QUESTIONS.join(", ")}`);
    }
    next.public_answer = answer as PublicAnswer | null;
    next.fixed_in = answer === "fixed" ? (fixedIn as string) : null;
    next.questions = asked.length > 0 ? JSON.stringify(asked) : null;
  }
  return next;
}

async function handleAdmin(request: Request, env: ReportsEnv, url: URL): Promise<Response> {
  await requireAdmin(request, env);
  const parts = url.pathname.split("/").filter(Boolean); // ["admin", "reports", id?, "attachments"?, name?]
  if (parts[1] !== "reports") throw new HttpError(404, "not_found", "Not found");

  if (parts.length === 2) {
    if (request.method !== "GET") throw new HttpError(405, "method_not_allowed", "Method not allowed");
    const where: string[] = [];
    const binds: unknown[] = [];
    const status = url.searchParams.get("status");
    if (status) {
      if (!(REPORT_STATUSES as readonly string[]).includes(status)) throw new HttpError(400, "bad_request", "Bad 'status' value");
      binds.push(status);
      where.push(`status = ?${binds.length}`);
    }
    const category = url.searchParams.get("category");
    if (category) {
      if (!(REPORT_CATEGORIES as readonly string[]).includes(category)) throw new HttpError(400, "bad_request", "Bad 'category' value");
      binds.push(category);
      where.push(`category = ?${binds.length}`);
    }
    const locale = url.searchParams.get("locale");
    if (locale) {
      if (!LANGUAGE_TAG_PATTERN.test(locale)) throw new HttpError(400, "bad_request", "Bad 'locale' value");
      binds.push(locale);
      where.push(`locale = ?${binds.length}`);
    }
    const since = parseSince(url.searchParams.get("since"));
    if (since !== null) {
      binds.push(since);
      where.push(`created_at >= ?${binds.length}`);
    }
    const before = parseSince(url.searchParams.get("before"));
    if (before !== null) {
      binds.push(before);
      where.push(`created_at < ?${binds.length}`);
    }
    const limit = Math.min(200, intVar(url.searchParams.get("limit") ?? undefined, 50));
    binds.push(limit);
    const sql =
      `SELECT * FROM reports ${where.length ? `WHERE ${where.join(" AND ")}` : ""} ` +
      `ORDER BY created_at DESC LIMIT ?${binds.length}`;
    const { results } = await env.REPORTS_DB.prepare(sql).bind(...binds).all<ReportRow>();
    const counts = await env.REPORTS_DB.prepare("SELECT status, COUNT(*) AS n FROM reports GROUP BY status").all<{ status: string; n: number }>();
    return json(
      {
        ok: true,
        reports: results.map(adminRow),
        counts: Object.fromEntries(counts.results.map((r) => [r.status, r.n])),
        nextBefore: results.length === limit ? results[results.length - 1].created_at : null,
      },
      200,
      null,
    );
  }

  const id = parts[2];
  if (!REPORT_ID_PATTERN.test(id)) throw new HttpError(400, "bad_request", "Bad report ID");
  const row = await loadRow(env, id);

  if (parts.length === 5 && parts[3] === "attachments") {
    if (request.method !== "GET") throw new HttpError(405, "method_not_allowed", "Method not allowed");
    const name = parts[4];
    if (!blobNames(row).includes(name)) throw new HttpError(404, "not_found", "No such attachment");
    const blob = await createBlobStore(env).get(blobKey(id, name));
    if (!blob) throw new HttpError(404, "not_found", "Attachment is gone");
    return new Response(blob.body, {
      status: 200,
      headers: {
        "Content-Type": blob.contentType,
        "Content-Disposition": `attachment; filename="${id}-${name}"`,
        "Cache-Control": "no-store",
        "X-Content-Type-Options": "nosniff",
      },
    });
  }
  if (parts.length !== 3) throw new HttpError(404, "not_found", "Not found");

  if (request.method === "GET") {
    const blob = await createBlobStore(env).get(blobKey(id, "report.json"));
    let payload: unknown = null;
    if (blob) {
      try {
        payload = JSON.parse(new TextDecoder().decode(blob.body));
      } catch {
        payload = null;
      }
    }
    return json({ ok: true, report: adminRow(row), payload }, 200, null);
  }

  if (request.method === "PATCH") {
    let body: Record<string, unknown>;
    try {
      body = (await request.json()) as typeof body;
    } catch {
      throw new HttpError(400, "bad_request", "Expected a JSON body");
    }
    const next = applyPatch(row, body);
    await env.REPORTS_DB.prepare(
      "UPDATE reports SET status = ?1, issue_url = ?2, public_answer = ?3, fixed_in = ?4, questions = ?5, updated_at = ?6 WHERE id = ?7",
    )
      .bind(next.status, next.issue_url, next.public_answer, next.fixed_in, next.questions, Date.now(), id)
      .run();
    return json({ ok: true, report: adminRow(await loadRow(env, id)) }, 200, null);
  }

  if (request.method === "DELETE") {
    await deleteReport(env, row);
    return json({ ok: true, deleted: id }, 200, null);
  }
  throw new HttpError(405, "method_not_allowed", "Method not allowed");
}

/**
 * Retention sweep: reports past their 90 days, and expired rate counters.
 * Oldest first, batch after batch until none are left or the per-run budget is
 * spent; `more` says whether the next run still has work.
 */
export async function runRetention(
  env: ReportsEnv,
  now = Date.now(),
  maxPerRun = RETENTION_MAX_PER_RUN,
): Promise<{ deleted: number; more: boolean }> {
  const cutoff = now - RETENTION_MS;
  let deleted = 0;
  let more = false;
  while (true) {
    const room = Math.min(RETENTION_BATCH, maxPerRun - deleted);
    // One row past the batch tells us whether anything is left without another query.
    const { results } = await env.REPORTS_DB.prepare(
      "SELECT * FROM reports WHERE created_at < ?1 ORDER BY created_at ASC LIMIT ?2",
    )
      .bind(cutoff, room + 1)
      .all<ReportRow>();
    for (const row of results.slice(0, room)) {
      await deleteReport(env, row);
      deleted++;
    }
    more = results.length > room;
    if (!more || deleted >= maxPerRun) break;
  }
  await env.REPORTS_DB.prepare("DELETE FROM rate_counters WHERE expires_at < ?1").bind(now).run();
  return { deleted, more };
}

export async function handleRequest(
  request: Request,
  env: ReportsEnv,
  ctx: ExecutionContext,
): Promise<Response> {
  const url = new URL(request.url);
  const origin = request.headers.get("Origin");
  const isAdmin = url.pathname === "/admin" || url.pathname.startsWith("/admin/");
  // Admin responses never carry CORS headers: they are for the CLI, not for browsers.
  const errorOrigin = isAdmin ? null : origin;
  try {
    if (isAdmin) {
      if (origin !== null) throw new HttpError(403, "forbidden", "Admin routes are not available to browsers");
      return await handleAdmin(request, env, url);
    }
    if (origin !== null && !ALLOWED_ORIGINS.has(origin)) {
      return json({ ok: false, error: "forbidden", message: "Origin not allowed" }, 403, null);
    }
    if (request.method === "OPTIONS") {
      return new Response(null, { status: 204, headers: corsHeaders(origin) });
    }
    if (url.pathname === "/" || url.pathname === "/health") {
      if (request.method !== "GET" && request.method !== "HEAD") {
        throw new HttpError(405, "method_not_allowed", "Method not allowed");
      }
      return json(
        {
          ok: true,
          service: "airreps-studio-reports",
          retentionDays: REPORT_RETENTION_DAYS,
          turnstile: turnstileMode(env),
        },
        200,
        origin,
      );
    }
    if (url.pathname === "/reports") {
      if (request.method !== "POST") throw new HttpError(405, "method_not_allowed", "Method not allowed", {}, { Allow: "POST, OPTIONS" });
      // Reports come from the Studio web app only: an allowed Origin is mandatory.
      if (origin === null) throw new HttpError(403, "forbidden", "Origin required");
      return await handleSubmit(request, env, ctx, origin);
    }
    if (url.pathname === "/reports/status") {
      if (request.method !== "POST") throw new HttpError(405, "method_not_allowed", "Method not allowed", {}, { Allow: "POST, OPTIONS" });
      if (origin === null) throw new HttpError(403, "forbidden", "Origin required");
      return await handleStatus(request, env, origin);
    }
    throw new HttpError(404, "not_found", "Not found");
  } catch (err) {
    if (err instanceof HttpError) {
      return json({ ok: false, error: err.code, message: err.message, ...err.extra }, err.status, errorOrigin, err.headers);
    }
    console.error(
      JSON.stringify({
        event: "unhandled_error",
        area: isAdmin ? "admin" : "public",
        message: errorText(err),
      }),
    );
    return json({ ok: false, error: "server_error", message: "Internal error" }, 500, errorOrigin);
  }
}

export default {
  fetch: handleRequest,
  async scheduled(_controller: ScheduledController, env: ReportsEnv, ctx: ExecutionContext): Promise<void> {
    ctx.waitUntil(
      runRetention(env).then((r) => {
        console.log(JSON.stringify({ event: "retention_sweep", deleted: r.deleted, more: r.more }));
      }),
    );
  },
} satisfies ExportedHandler<ReportsEnv>;
