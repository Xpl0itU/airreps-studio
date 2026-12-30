/**
 * "Report a problem" wire format, shared by the web app, the intake Worker
 * (`workers/reports`) and the maintainer CLI (`scripts/reports-cli.ts`).
 *
 * Keep this file free of DOM- and Worker-only APIs: all three runtimes import it.
 *
 * A report travels as `multipart/form-data`:
 *   - `report`              the JSON payload described by {@link ReportPayload}
 *   - `attachment.<kind>`   zero or one file per kind in {@link ATTACHMENT_KINDS}
 *   - `website`             honeypot, must stay empty
 *   - `cf-turnstile-response` optional Turnstile token
 */

export const REPORT_SCHEMA = "airreps-studio-report-v1" as const;

/** Plain-language problem buckets. Order is the order shown in the form. */
/** Answers to "Which earbuds are they?" that are no model. Kept in English, like the names. */
export const MODEL_UNSURE = "not sure";
export const MODEL_UNLISTED = "not in the list";

export const REPORT_CATEGORIES = [
  "connect",
  "firmware",
  "settings",
  "sound",
  "app",
  "other",
] as const;
export type ReportCategory = (typeof REPORT_CATEGORIES)[number];

export const REPORT_STATUSES = ["new", "triaged", "closed"] as const;
export type ReportStatus = (typeof REPORT_STATUSES)[number];

/**
 * What a sender can see about their own report, and all they can see: the server never gives
 * a report back. `closed` means the maintainers finished with it without marking it as fixed.
 */
export const SENDER_STATES = ["received", "looking", "needs-answer", "fixed", "closed"] as const;
export type SenderState = (typeof SENDER_STATES)[number];

/** The states a maintainer sets by hand. The others follow the inbox status. */
export const PUBLIC_ANSWERS = ["looking", "needs-answer", "fixed"] as const;
export type PublicAnswer = (typeof PUBLIC_ANSWERS)[number];

/**
 * What a maintainer can ask with `needs-answer`. Only these words leave the server; the question
 * itself is in Studio, in the sender's language.
 */
export const SENDER_QUESTIONS = ["model", "phone", "steps", "newest", "screenshot", "firmware"] as const;
export type SenderQuestion = (typeof SENDER_QUESTIONS)[number];

/** The questions Studio knows, from anywhere. Never throws, drops the rest. */
export function knownQuestions(value: unknown): SenderQuestion[] {
  return Array.isArray(value) ? SENDER_QUESTIONS.filter((q) => value.includes(q)) : [];
}

/** The Studio version a `fixed` answer names. */
export const FIXED_IN_PATTERN = /^\d{1,4}\.\d{1,4}\.\d{1,4}$/;

/** Handed to the sender's browser once, with the report ID. The server keeps only its hash. */
export const STATUS_KEY_PATTERN = /^[0-9a-f]{32}$/;
/** Reports one status request can ask about. */
export const STATUS_MAX_REPORTS = 20;

export interface ReportStatusQuery {
  id: string;
  key: string;
}

/** `gone`: deleted after its 90 days, or the key does not belong to that report. */
export interface ReportStatusAnswer {
  id: string;
  state: SenderState | "gone";
  /** Only with `fixed`. */
  fixedIn?: string;
  /** Only with `needs-answer`. */
  questions?: SenderQuestion[];
}

export const REPORT_FAMILIES = ["yfy", "huilian", "hr", "bluetrum"] as const;
export type ReportFamily = (typeof REPORT_FAMILIES)[number];

export const REPORT_TRANSPORTS = ["webserial", "webbluetooth", "bridge", "demo"] as const;
export type ReportTransport = (typeof REPORT_TRANSPORTS)[number];

/** The transport when it is one Studio knows, otherwise null. Never free text. */
export function knownTransport(value: unknown): ReportTransport | null {
  return (REPORT_TRANSPORTS as readonly unknown[]).includes(value) ? (value as ReportTransport) : null;
}

export const REPORT_LIMITS = {
  descriptionMin: 3,
  descriptionMax: 4000,
  contactMax: 120,
  modelNameMax: 80,
  contextMessageMax: 1500,
  /** Serialized `report` part. */
  jsonMaxBytes: 256 * 1024,
  /** Whole request body, every part included. */
  totalMaxBytes: 6.5 * 1024 * 1024,
  logMaxEntries: 400,
  errorsMaxEntries: 40,
  /** Generic bounds applied to the free-form diagnostics tree. */
  stringMax: 6000,
  arrayMax: 600,
  objectKeysMax: 120,
  depthMax: 8,
} as const;

/** Any well-formed language tag (`en`, `zh`, `pt-BR`), so a new language needs no server change. */
export const LANGUAGE_TAG_PATTERN = /^[a-z]{2,3}(?:-[A-Za-z0-9]{2,8}){0,2}$/;

/** Days a report (index row, JSON and attachments) is kept before it is deleted. */
export const REPORT_RETENTION_DAYS = 90;

export interface AttachmentKindSpec {
  /** Largest accepted file. */
  maxBytes: number;
  /** Exact content types accepted for this kind. */
  contentTypes: readonly string[];
  /** File name the maintainers see; the user's own file name is never stored. */
  storedName: (contentType: string) => string;
}

/**
 * Every kind of file a report can carry. Adding a kind here (plus a checkbox in the
 * form) is all it takes: the Worker validates and stores whatever is listed.
 */
export const ATTACHMENT_KINDS = {
  screenshot: {
    maxBytes: 4 * 1024 * 1024,
    contentTypes: ["image/png", "image/jpeg", "image/webp"],
    storedName: (type: string) =>
      `screenshot.${type === "image/png" ? "png" : type === "image/webp" ? "webp" : "jpg"}`,
  },
  /** The start of the memory: the start-up area, or up to the end of the firmware (see `bootDump.ts`). */
  bootdump: {
    maxBytes: 1536 * 1024,
    contentTypes: ["application/octet-stream"],
    storedName: () => "bootdump-0x000000.bin",
  },
  /** What a test page of Studio recorded, such as the two devices test. */
  measurement: {
    maxBytes: 512 * 1024,
    contentTypes: ["text/plain"],
    storedName: () => "measurement.txt",
  },
} as const satisfies Record<string, AttachmentKindSpec>;
export type AttachmentKind = keyof typeof ATTACHMENT_KINDS;
export const ATTACHMENT_KIND_IDS = Object.keys(ATTACHMENT_KINDS) as AttachmentKind[];

export const ATTACHMENT_FIELD_PREFIX = "attachment.";
export const HONEYPOT_FIELD = "website";
export const TURNSTILE_FIELD = "cf-turnstile-response";

export type JsonValue =
  | string
  | number
  | boolean
  | null
  | JsonValue[]
  | { [key: string]: JsonValue };

export interface ReportLogEntry {
  /** Milliseconds before the report was put together (0 = just now). */
  ago: number;
  kind: "packet" | "event" | "error";
  /** `packet`: which protocol produced the frame. */
  proto?: "race" | "huilian" | "hr" | "bluetrum";
  dir?: "tx" | "rx";
  /** Command id, e.g. `0x0A00`. */
  cmd?: string;
  /** Total frame length in bytes (the hex below may be shorter). */
  len?: number;
  /** Leading bytes of the frame, identifiers masked. */
  hex?: string;
  /** How many identical-looking frames were folded into this line. */
  repeat?: number;
  /** `event` / `error`: short machine tag such as `connect.failed`. */
  tag?: string;
  text?: string;
}

export interface ReportErrorEntry {
  ago: number;
  source: string;
  message: string;
}

export interface ReportDevice {
  family: ReportFamily;
  model: string | null;
  modelId: string | null;
  modelNumber: string | null;
  chip: string | null;
  /** Every firmware / SDK / build string the earbuds reported, keyed by where it came from. */
  firmware: Record<string, string | null>;
  /** Factory names are kept; a custom name is replaced by a length-only placeholder. */
  bluetoothName: string | null;
  /** Masked: only the tail survives so left/right or two units can be told apart. */
  identifiers: Record<string, string>;
  battery: Record<string, number | boolean | null>;
  linked: boolean;
  flags: Record<string, string | number | boolean | null>;
}

/** One bud's side of the iPhone identity check: flags and lengths, never record contents. */
export interface ReportIdentityBud {
  verdict: "ok" | "mode-off" | "too-long" | "missing" | "inconclusive";
  /** First byte of the mode switch (`FB00`) when it is stored; 0 means off. */
  mode: number | null;
  modelNumber: string | null;
  /** Keyed by record id (`FB00` … `FB24`). `length` is the stored size in bytes. */
  records: Record<
    string,
    { state: "present" | "missing" | "unreadable"; length: number | null }
  >;
}

/** Result of the read-only iPhone identity check, when it was run in this session. */
export interface ReportIdentityCheck {
  /** Seconds between the check and the report. */
  ranSecAgo: number;
  verdict: ReportIdentityBud["verdict"];
  partnerStatus: "checked" | "unreachable";
  connected: ReportIdentityBud;
  /** Null when the partner bud could not be reached. */
  partner: ReportIdentityBud | null;
}

/** Result of the read-only AirPods Max flash-layout check, when it was run in this session. */
export interface ReportMaxLayout {
  /** Seconds between the check and the report. */
  ranSecAgo: number;
  /** Which official build the layout was compared with, e.g. `h23-152.6.23.50`. */
  target: string;
  ok: boolean;
  checks: Array<{ id: string; ok: boolean; detail: string }>;
  /** Flash offsets and lengths as hex strings. No identifiers. */
  bootConfig: {
    bootloader: { offset: string; size: string };
    imageHeader: { offset: string; size: string };
    fotaOffset: string;
    recordIds: number[];
  } | null;
  /**
   * Space-separated hex of the first bytes of flash 0. Present only when the boot
   * configuration was not recognised; blank-checked and bounded (at most 256 bytes) on the
   * device side, and run through the redactor like every other field.
   */
  bootHead: { hex: string; bytes: number; truncated: boolean } | null;
  headerRecords: Array<{ id: number; address: string; size: string }> | null;
  headerVersion: {
    major: number;
    minor: number;
    project: number;
    build: number;
    date: string | null;
    company: string;
    module: string;
  } | null;
  headerExtTable: Array<{ id: number; offset: string; length: string }> | null;
  fotaPartition: { storage: number; offset: string; length: string } | null;
  readErrors: string[];
}

/** The last connect attempt that did not work, in Studio's own words. No device names. */
export interface ReportConnectFailure {
  transport: string;
  /** Studio's classification, such as `ble-connect` or `picker-not-shown`. */
  reason: string;
  /** Bluetooth list: `filtered` to earbuds or `all`. Serial list: `tigerbuilder` when narrowed. */
  list?: string;
  /** The kind of serial entry that was opened. */
  entry?: string;
}

export interface ReportDiagnostics {
  app: {
    version: string;
    commit: string | null;
    mode: string;
    path: string;
    tab: string;
  };
  platform: {
    userAgent: string;
    browser: string;
    os: string;
    language: string;
    viewport: string;
    touch: boolean;
    online: boolean;
    secureContext: boolean;
    webSerial: boolean;
    webBluetooth: boolean;
  };
  connection: {
    state: "connected" | "connecting" | "disconnected";
    transport: ReportTransport | null;
    transportName: string | null;
    demo: boolean;
    connectedForSec: number | null;
    lastError: string | null;
    /** Absent in reports from Studio 1.x, null when the last attempt worked. */
    failure?: ReportConnectFailure | null;
    lastFamily: ReportFamily | null;
    bridge: { version: string; deviceCount: number } | null;
    firmwareUpdateInProgress: boolean;
  };
  device: ReportDevice | null;
  /**
   * The model the sender picked from a list, or {@link MODEL_UNSURE} or {@link MODEL_UNLISTED}. Their
   * words, not read from any earbuds. Absent when they did not answer.
   */
  saidModel?: string;
  /** What the shop called them, typed by a sender whose model was not in the list. */
  saidName?: string;
  /** The known problem Studio answered first, and the sender said that did not help. */
  answerShown?: string;
  /** Present only when the iPhone identity check was run on this connection. */
  identityCheck?: ReportIdentityCheck;
  /** Present only when the Max flash-layout check was run on this connection. */
  maxLayout?: ReportMaxLayout;
  settings: Record<string, JsonValue> | null;
  log: ReportLogEntry[];
  errors: ReportErrorEntry[];
  redaction: {
    version: number;
    /** How many identifiers were masked while building this report. */
    masked: number;
  };
}

export interface ReportAttachmentManifestEntry {
  kind: AttachmentKind;
  contentType: string;
  size: number;
  /** Free-form note, e.g. the flash range of a dump. */
  note?: string;
}

export interface ReportPayload {
  schema: typeof REPORT_SCHEMA;
  createdAt: string;
  /** The language Studio was shown in. */
  locale: string;
  category: ReportCategory;
  description: string;
  /** Optional way to reach the reporter. Never leaves private storage. */
  contact?: string;
  /** Where the form was opened from, and the error on screen at that moment. */
  context?: { source: string; message?: string };
  diagnostics: ReportDiagnostics;
  attachments: ReportAttachmentManifestEntry[];
}

export type ValidationResult<T> =
  | { ok: true; value: T }
  | { ok: false; errors: string[] };

function isPlainObject(v: unknown): v is Record<string, unknown> {
  return typeof v === "object" && v !== null && !Array.isArray(v);
}

function isIsoDate(v: unknown): v is string {
  return (
    typeof v === "string" &&
    v.length <= 40 &&
    /^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}(?:\.\d{1,6})?(?:Z|[+-]\d{2}:\d{2})$/.test(v) &&
    Number.isFinite(Date.parse(v))
  );
}

/** Control characters other than tab / newline / carriage return. */
const CONTROL_CHARS = /[\u0000-\u0008\u000B\u000C\u000E-\u001F\u007F]/;

/** Walk an arbitrary JSON tree and reject anything outside the generic bounds. */
function checkJsonTree(
  value: unknown,
  path: string,
  depth: number,
  errors: string[],
): void {
  if (errors.length >= 12) return;
  if (value === null || typeof value === "boolean") return;
  if (typeof value === "number") {
    if (!Number.isFinite(value)) errors.push(`${path}: not a finite number`);
    return;
  }
  if (typeof value === "string") {
    if (value.length > REPORT_LIMITS.stringMax) {
      errors.push(`${path}: string longer than ${REPORT_LIMITS.stringMax}`);
    } else if (CONTROL_CHARS.test(value)) {
      errors.push(`${path}: contains control characters`);
    }
    return;
  }
  if (depth >= REPORT_LIMITS.depthMax) {
    errors.push(`${path}: nested deeper than ${REPORT_LIMITS.depthMax}`);
    return;
  }
  if (Array.isArray(value)) {
    if (value.length > REPORT_LIMITS.arrayMax) {
      errors.push(`${path}: more than ${REPORT_LIMITS.arrayMax} items`);
      return;
    }
    for (let i = 0; i < value.length; i++) {
      checkJsonTree(value[i], `${path}[${i}]`, depth + 1, errors);
    }
    return;
  }
  if (isPlainObject(value)) {
    const keys = Object.keys(value);
    if (keys.length > REPORT_LIMITS.objectKeysMax) {
      errors.push(`${path}: more than ${REPORT_LIMITS.objectKeysMax} keys`);
      return;
    }
    for (const key of keys) {
      if (key.length > 64 || key === "__proto__" || key === "constructor") {
        errors.push(`${path}: bad key`);
        return;
      }
      checkJsonTree(value[key], `${path}.${key}`, depth + 1, errors);
    }
    return;
  }
  errors.push(`${path}: unsupported value type`);
}

function requireString(
  obj: Record<string, unknown>,
  key: string,
  path: string,
  max: number,
  errors: string[],
): void {
  const v = obj[key];
  if (typeof v !== "string" || v.length === 0 || v.length > max) {
    errors.push(`${path}.${key}: expected a non-empty string up to ${max} chars`);
  }
}

const TOP_LEVEL_KEYS = new Set([
  "schema",
  "createdAt",
  "locale",
  "category",
  "description",
  "contact",
  "context",
  "diagnostics",
  "attachments",
]);

/**
 * Validate an untrusted, already JSON-parsed report. Strict about the envelope
 * (unknown top-level keys are rejected) and bounded-but-lenient about the
 * diagnostics tree so newer app versions can add fields without a Worker deploy.
 */
export function validateReportPayload(input: unknown): ValidationResult<ReportPayload> {
  const errors: string[] = [];
  if (!isPlainObject(input)) {
    return { ok: false, errors: ["report: expected a JSON object"] };
  }
  for (const key of Object.keys(input)) {
    if (!TOP_LEVEL_KEYS.has(key)) errors.push(`report.${key}: unknown field`);
  }
  if (input.schema !== REPORT_SCHEMA) {
    errors.push(`report.schema: expected "${REPORT_SCHEMA}"`);
  }
  if (!isIsoDate(input.createdAt)) {
    errors.push("report.createdAt: expected an ISO-8601 timestamp");
  }
  if (typeof input.locale !== "string" || !LANGUAGE_TAG_PATTERN.test(input.locale)) {
    errors.push("report.locale: expected a language tag");
  }
  if (!(REPORT_CATEGORIES as readonly unknown[]).includes(input.category)) {
    errors.push("report.category: unknown category");
  }

  const description = input.description;
  if (typeof description !== "string") {
    errors.push("report.description: expected a string");
  } else {
    const trimmed = description.trim();
    if (trimmed.length < REPORT_LIMITS.descriptionMin) {
      errors.push("report.description: too short");
    }
    if (description.length > REPORT_LIMITS.descriptionMax) {
      errors.push(`report.description: longer than ${REPORT_LIMITS.descriptionMax}`);
    }
    if (CONTROL_CHARS.test(description)) {
      errors.push("report.description: contains control characters");
    }
  }

  if (input.contact !== undefined) {
    const contact = input.contact;
    if (
      typeof contact !== "string" ||
      contact.length > REPORT_LIMITS.contactMax ||
      CONTROL_CHARS.test(contact) ||
      /[\r\n]/.test(contact)
    ) {
      errors.push(`report.contact: expected one line up to ${REPORT_LIMITS.contactMax} chars`);
    }
  }

  if (input.context !== undefined) {
    const context = input.context;
    if (!isPlainObject(context)) {
      errors.push("report.context: expected an object");
    } else {
      for (const key of Object.keys(context)) {
        if (key !== "source" && key !== "message") {
          errors.push(`report.context.${key}: unknown field`);
        }
      }
      if (
        typeof context.source !== "string" ||
        !/^[a-z0-9][a-z0-9.-]{0,39}$/.test(context.source)
      ) {
        errors.push("report.context.source: expected a short tag");
      }
      if (
        context.message !== undefined &&
        (typeof context.message !== "string" ||
          context.message.length > REPORT_LIMITS.contextMessageMax ||
          CONTROL_CHARS.test(context.message))
      ) {
        errors.push("report.context.message: too long or malformed");
      }
    }
  }

  const diag = input.diagnostics;
  if (!isPlainObject(diag)) {
    errors.push("report.diagnostics: expected an object");
  } else {
    checkJsonTree(diag, "report.diagnostics", 0, errors);
    const app = diag.app;
    if (!isPlainObject(app)) errors.push("report.diagnostics.app: expected an object");
    else requireString(app, "version", "report.diagnostics.app", 40, errors);
    const platform = diag.platform;
    if (!isPlainObject(platform)) {
      errors.push("report.diagnostics.platform: expected an object");
    } else {
      requireString(platform, "userAgent", "report.diagnostics.platform", 600, errors);
    }
    const connection = diag.connection;
    if (!isPlainObject(connection)) {
      errors.push("report.diagnostics.connection: expected an object");
    } else if (
      connection.state !== "connected" &&
      connection.state !== "connecting" &&
      connection.state !== "disconnected"
    ) {
      errors.push("report.diagnostics.connection.state: unknown state");
    } else if (
      connection.transport !== null &&
      connection.transport !== undefined &&
      knownTransport(connection.transport) === null
    ) {
      errors.push("report.diagnostics.connection.transport: unknown transport");
    }
    const device = diag.device;
    if (device !== null) {
      if (!isPlainObject(device)) {
        errors.push("report.diagnostics.device: expected an object or null");
      } else if (!(REPORT_FAMILIES as readonly unknown[]).includes(device.family)) {
        errors.push("report.diagnostics.device.family: unknown family");
      }
    }
    if (diag.settings !== null && !isPlainObject(diag.settings)) {
      errors.push("report.diagnostics.settings: expected an object or null");
    }
    if (!Array.isArray(diag.log) || diag.log.length > REPORT_LIMITS.logMaxEntries) {
      errors.push(`report.diagnostics.log: expected up to ${REPORT_LIMITS.logMaxEntries} entries`);
    }
    if (!Array.isArray(diag.errors) || diag.errors.length > REPORT_LIMITS.errorsMaxEntries) {
      errors.push(
        `report.diagnostics.errors: expected up to ${REPORT_LIMITS.errorsMaxEntries} entries`,
      );
    }
  }

  const attachments = input.attachments;
  if (!Array.isArray(attachments) || attachments.length > ATTACHMENT_KIND_IDS.length) {
    errors.push("report.attachments: expected a short list");
  } else {
    const seen = new Set<string>();
    attachments.forEach((entry, i) => {
      const path = `report.attachments[${i}]`;
      if (!isPlainObject(entry)) {
        errors.push(`${path}: expected an object`);
        return;
      }
      const kind = entry.kind;
      if (typeof kind !== "string" || !Object.hasOwn(ATTACHMENT_KINDS, kind)) {
        errors.push(`${path}.kind: unknown attachment kind`);
        return;
      }
      if (seen.has(kind)) errors.push(`${path}.kind: listed twice`);
      seen.add(kind);
      const spec: AttachmentKindSpec = ATTACHMENT_KINDS[kind as AttachmentKind];
      if (typeof entry.contentType !== "string" || !spec.contentTypes.includes(entry.contentType)) {
        errors.push(`${path}.contentType: not accepted for ${kind}`);
      }
      if (
        typeof entry.size !== "number" ||
        !Number.isInteger(entry.size) ||
        entry.size <= 0 ||
        entry.size > spec.maxBytes
      ) {
        errors.push(`${path}.size: expected 1..${spec.maxBytes} bytes`);
      }
      if (
        entry.note !== undefined &&
        (typeof entry.note !== "string" || entry.note.length > 200 || CONTROL_CHARS.test(entry.note))
      ) {
        errors.push(`${path}.note: too long or malformed`);
      }
      for (const key of Object.keys(entry)) {
        if (!["kind", "contentType", "size", "note"].includes(key)) {
          errors.push(`${path}.${key}: unknown field`);
        }
      }
    });
  }

  if (errors.length > 0) return { ok: false, errors: errors.slice(0, 12) };
  return { ok: true, value: input as unknown as ReportPayload };
}

/** Report IDs are short enough to read out loud: `AR-` plus six unambiguous characters. */
export const REPORT_ID_ALPHABET = "23456789ABCDEFGHJKMNPQRSTVWXYZ";
export const REPORT_ID_PATTERN = /^AR-[23456789ABCDEFGHJKMNPQRSTVWXYZ]{6}$/;

/**
 * Build a report ID from random bytes. Bytes of 240 and above are skipped so every
 * character is equally likely (240 = 8 × 30); pass 16 bytes and a null is a 1-in-10^9 event.
 */
export function reportIdFromBytes(bytes: Uint8Array): string | null {
  let out = "";
  for (const b of bytes) {
    if (b >= 240) continue;
    out += REPORT_ID_ALPHABET[b % REPORT_ID_ALPHABET.length];
    if (out.length === 6) return `AR-${out}`;
  }
  return null;
}

/** Accept what people actually type: lower case, missing dash, stray spaces. */
export function normalizeReportId(input: string): string | null {
  const compact = input.trim().toUpperCase().replace(/[\s_-]+/g, "");
  const body = compact.startsWith("AR") ? compact.slice(2) : compact;
  const id = `AR-${body}`;
  return REPORT_ID_PATTERN.test(id) ? id : null;
}

/** Magic-byte check so a `.png` label on arbitrary bytes is rejected. */
export function sniffImageType(head: Uint8Array): string | null {
  if (
    head.length >= 8 &&
    head[0] === 0x89 &&
    head[1] === 0x50 &&
    head[2] === 0x4e &&
    head[3] === 0x47 &&
    head[4] === 0x0d &&
    head[5] === 0x0a &&
    head[6] === 0x1a &&
    head[7] === 0x0a
  ) {
    return "image/png";
  }
  if (head.length >= 3 && head[0] === 0xff && head[1] === 0xd8 && head[2] === 0xff) {
    return "image/jpeg";
  }
  if (
    head.length >= 12 &&
    head[0] === 0x52 &&
    head[1] === 0x49 &&
    head[2] === 0x46 &&
    head[3] === 0x46 &&
    head[8] === 0x57 &&
    head[9] === 0x45 &&
    head[10] === 0x42 &&
    head[11] === 0x50
  ) {
    return "image/webp";
  }
  return null;
}

/** The same for a text file: valid UTF-8 without control characters, so nothing else travels as one. */
export function isPlainText(bytes: Uint8Array): boolean {
  try {
    return !CONTROL_CHARS.test(new TextDecoder("utf-8", { fatal: true, ignoreBOM: false }).decode(bytes));
  } catch {
    return false;
  }
}
