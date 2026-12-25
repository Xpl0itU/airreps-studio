/**
 * The only view of a report that may leave private storage: a short, sanitised
 * summary used for the optional maintainer notification and for the GitHub issue
 * `reports-cli promote` opens.
 *
 * It never contains the contact field, identifiers or raw logs, and the
 * description is scrubbed again here so a report from an old or modified client
 * still cannot leak an address into a public issue.
 *
 * Pure TypeScript: shared by the Worker and the CLI.
 */

import { stripDeceptive } from "./plainText";
import { Redactor, maskSerial } from "./redact";
import { knownTransport, type ReportCategory, type ReportPayload } from "./schema";

export const CATEGORY_LABELS: Record<ReportCategory, string> = {
  connect: "Won't connect / can't find earbuds",
  firmware: "Firmware update",
  settings: "Setting or control",
  sound: "Sound or EQ",
  app: "App looks broken",
  other: "Something else",
};

export interface ReportSummary {
  id: string;
  category: ReportCategory;
  categoryLabel: string;
  family: string | null;
  model: string | null;
  firmware: string | null;
  platform: string;
  transport: string | null;
  appVersion: string;
  connected: boolean;
  demo: boolean;
  description: string;
}

const EMAIL = /[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}/g;
/** Any scheme, `www.`, and `//host`, which a page completes with its own scheme. */
const URL_LIKE = /\b(?:[a-z][a-z0-9+.-]{1,20}:\/\/|www\.)\S+|(?<![:/\w])\/\/[^\s/]\S*|\b(?:javascript|vbscript):\S+/gi;
/** `discord.gg/abc`: a host with a path, but no scheme. */
const HOST_WITH_PATH = /(?<![\w@.-])(?:[a-z0-9-]+\.)+[a-z]{2,24}\/\S*/gi;
const PHONE_LIKE = /(?<![\w.])\+?\d[\d\s().-]{8,}\d(?![\w.])/g;
const CONTACT_PLACES =
  "discord|reddit|telegram|tg|wechat|weixin|qq|whatsapp|instagram|insta|ig|twitter|signal|snapchat|snap|e-?mail|微信|微信号";
/**
 * "discord: name", "my reddit username is name", "微信：name". A separator is
 * required, so "the discord server said" and words like "right" are left alone.
 */
const HANDLE_AFTER_KEYWORD = new RegExp(
  `(?<![A-Za-z])((?:${CONTACT_PLACES})(?:\\s+(?:id|name|user(?:name)?|handle|tag))?(?:\\s+is\\s+|\\s*是\\s*|\\s*[=:：]\\s*))([^\\s[]\\S*)`,
  "gi",
);
/** "add me on discord name": the invitation makes the next word a name. */
const HANDLE_AFTER_INVITATION = new RegExp(
  `(?<![A-Za-z])((?:add|dm|pm|message|msg|text|contact|reach|find|ping|write)\\s+(?:to\\s+)?me\\s+(?:on|at|via|in)\\s+(?:${CONTACT_PLACES})\\s+(?:(?:as|under)\\s+)?)([^\\s[]\\S*)`,
  "gi",
);
/** "微信号 name": Chinese needs no separator. Without 号, only something with a digit counts. */
const HANDLE_IN_CHINESE = /((?:微信|[Qq]{2})(?:号\s*|\s*(?=[\w-]*\d)))([A-Za-z0-9][\w-]{4,19})/g;
const REDDIT_USER = /(?<![\w/])\/?u\/[A-Za-z0-9_-]{3,20}/g;
const AT_HANDLE = /(?<![\w@])@[A-Za-z0-9_.]{2,32}/g;
const DISCORD_TAG = /\b[\w.]{2,32}#\d{4}\b/g;
/**
 * iPhones name earbuds after their owner: "Jane Example's AirPods Pro", "AirPods Pro de Juana
 * Ejemplo", "“张三”的 AirPods Pro". This also takes "my friend's AirPods", which loses nothing worth
 * keeping. A Chinese name has no edges, so some words before it may go with it.
 */
const EARBUDS = "(?:[Aa]ir\\s?[Pp]ods|[Ee]ar\\s?[Bb]uds|[Bb]uds)";
const NAME_WORD = "\\p{Lu}[\\p{L}.'’-]*";
const NAME_BEFORE_EARBUDS = new RegExp(
  "(?:(?<!\\p{L})\\p{Lu}[\\p{L}.-]*\\s+){0,2}(?<!\\p{L})(?!(?:[Ii]t|[Tt]hat|[Ww]hat|[Hh]ere|[Tt]here)['’]s)" +
    `\\p{L}[\\p{L}.-]*['’]s(?=\\s+${EARBUDS})`,
  "gu",
);
const NAME_AFTER_EARBUDS = new RegExp(
  `(${EARBUDS}(?:\\s+(?:[Pp]ro|[Mm]ax|\\d))*\\s+(?:(?:de|di|do|da|du|von|van)\\s+|d['’]))${NAME_WORD}(?:\\s+${NAME_WORD}){0,2}`,
  "gu",
);
/** Not "我的", "左边的", "新买的", "白色的": no name ends in these. */
const NAME_IN_CHINESE = new RegExp(
  "(?:[“\"‘「『][^“”\"‘’「」『』\\n]{1,24}[”\"’」』]" +
    "|\\p{Script=Han}{1,3}(?![我你您他她它们买用送到边侧耳只个色款代版样])\\p{Script=Han}" +
    `|(?<!\\p{L})\\p{Lu}[\\p{L}.-]*(?:\\s+${NAME_WORD}){0,2})(?=\\s*的\\s*${EARBUDS})`,
  "gu",
);
/**
 * A serial typed in lower case. Two separate groups of digits tell it from words such as
 * "iphone15pro" and "bluetooth5".
 */
const LOWER_CASE_SERIAL =
  /(?<![A-Za-z0-9_.-])(?=[A-Za-z]*\d+[A-Za-z]+\d)[A-Za-z0-9]{10,12}(?![A-Za-z0-9_-])/g;

/** `&#64;` and `&#x40;` show up as `@` on a web page, so they are read as that first. */
function decodeNumericEntities(text: string): string {
  const char = (code: number) => (code > 0x1f && code <= 0x10ffff ? String.fromCodePoint(code) : " ");
  return text
    .replace(/&#(\d{1,7});?/g, (_m, code: string) => char(Number(code)))
    .replace(/&#x([0-9a-f]{1,6});?/gi, (_m, code: string) => char(Number.parseInt(code, 16)))
    .replace(/&commat;/gi, "@");
}

/**
 * Free text for somewhere public: identifiers, names, contact details and links out, mentions
 * and markup defused. Line breaks stay.
 */
export function publicText(text: string): string {
  const plain = stripDeceptive(decodeNumericEntities(text))
    // Square brackets make links and pictures. Ours, such as [link removed], come later.
    .replace(/\[/g, "(")
    .replace(/\]/g, ")");
  return new Redactor()
    .text(plain)
    .replace(EMAIL, "[email removed]")
    .replace(URL_LIKE, "[link removed]")
    .replace(HOST_WITH_PATH, "[link removed]")
    .replace(HANDLE_AFTER_KEYWORD, (_m, lead: string) => `${lead}[contact removed]`)
    .replace(HANDLE_AFTER_INVITATION, (_m, lead: string) => `${lead}[contact removed]`)
    .replace(HANDLE_IN_CHINESE, (_m, lead: string) => `${lead}[contact removed]`)
    .replace(REDDIT_USER, "[contact removed]")
    .replace(DISCORD_TAG, "[contact removed]")
    .replace(AT_HANDLE, "[contact removed]")
    .replace(PHONE_LIKE, "[number removed]")
    .replace(NAME_BEFORE_EARBUDS, "[name removed]")
    .replace(NAME_AFTER_EARBUDS, (_m, lead: string) => `${lead}[name removed]`)
    .replace(NAME_IN_CHINESE, "[name removed]")
    .replace(LOWER_CASE_SERIAL, (serial) => maskSerial(serial))
    // What is left of markup and mentions, and "#12", which GitHub links to another issue.
    .replace(/[`<>|]/g, " ")
    .replace(/@/g, "(at)")
    .replace(/&(?=#|\w+;)/g, "& ")
    .replace(/#(?=\d)/g, "No. ")
    .replace(/#/g, "")
    .replace(/\bGH-(?=\d)/gi, "GH ");
}

/** {@link publicText} on one line, with a hard length cap. */
export function sanitizeForPublic(text: string, maxChars: number): string {
  const out = publicText(text ?? "").replace(/\s+/g, " ").trim();
  return out.length > maxChars ? `${out.slice(0, maxChars - 1).trimEnd()}…` : out;
}

/**
 * Version strings are not personal, but they still come from the client: keep
 * them to the characters a version uses so they cannot carry markup or a mention.
 */
function versionLabel(value: unknown): string | null {
  if (typeof value !== "string") return null;
  const clean = value.replace(/[^\w .:/+()-]/g, " ").replace(/\s+/g, " ").trim().slice(0, 48);
  return clean || null;
}

function firmwareLine(payload: ReportPayload): string | null {
  const fw = payload.diagnostics.device?.firmware;
  if (!fw) return null;
  const parts: string[] = [];
  for (const key of ["primary", "partner", "reported", "ota", "caseSoftware"]) {
    const value = versionLabel(fw[key]);
    if (value) parts.push(key === "primary" || key === "reported" ? value : `${key} ${value}`);
  }
  return parts.length ? parts.join(", ").slice(0, 160) : null;
}

export function summarizeReport(
  id: string,
  payload: ReportPayload,
  descriptionChars = 200,
): ReportSummary {
  const d = payload.diagnostics;
  return {
    id,
    category: payload.category,
    categoryLabel: CATEGORY_LABELS[payload.category] ?? payload.category,
    family: d.device?.family ?? null,
    model: d.device?.model ? sanitizeForPublic(d.device.model, 80) : null,
    firmware: firmwareLine(payload),
    platform: sanitizeForPublic(`${d.platform.browser} on ${d.platform.os}`, 80),
    // Stored reports are validated, but this text ends up in public places.
    transport: knownTransport(d.connection.transport),
    appVersion: sanitizeForPublic(d.app.version, 30),
    connected: d.connection.state === "connected",
    demo: d.connection.demo === true,
    description: sanitizeForPublic(payload.description, descriptionChars),
  };
}

/** Discord-compatible webhook body. Mentions are disabled outright. */
export function buildWebhookBody(summary: ReportSummary): {
  content: string;
  allowed_mentions: { parse: never[] };
} {
  const lines = [
    `New problem report ${summary.id} (${summary.categoryLabel})`,
    `Model: ${summary.model ?? "not connected"}${summary.demo ? " (demo)" : ""}`,
    `Firmware: ${summary.firmware ?? "n/a"}`,
    `Studio ${summary.appVersion}, ${summary.platform}`,
    `> ${summary.description || "(no description)"}`,
  ];
  return {
    content: lines.join("\n").slice(0, 1800),
    allowed_mentions: { parse: [] },
  };
}

/** Title and body of the public GitHub issue for a promoted report. */
export function buildIssueDraft(summary: ReportSummary): { title: string; body: string } {
  const subject = summary.description.length > 70
    ? `${summary.description.slice(0, 69).trimEnd()}…`
    : summary.description || summary.categoryLabel;
  const row = (label: string, value: string | null) => `| ${label} | ${value ?? "n/a"} |`;
  const body = [
    `Promoted from in-app problem report \`${summary.id}\`.`,
    "",
    "### What the user reported",
    "",
    `> ${summary.description || "(no description)"}`,
    "",
    "### Environment",
    "",
    "| | |",
    "|---|---|",
    row("Problem type", summary.categoryLabel),
    row("Model", summary.model ? `${summary.model}${summary.demo ? " (demo mode)" : ""}` : "not connected"),
    row("Chipset family", summary.family),
    row("Firmware", summary.firmware),
    row("Connection", summary.transport),
    row("Platform", summary.platform),
    row("Studio version", summary.appVersion),
    row("Report ID", `\`${summary.id}\``),
    "",
    "_Diagnostics, logs and contact details stay in the private report. Maintainers: `reports-cli show " +
      summary.id +
      "`._",
  ].join("\n");
  return { title: `[report ${summary.id}] ${subject}`, body };
}
