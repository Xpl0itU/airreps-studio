/**
 * Maintainer tool for the private "Report a problem" inbox (workers/reports).
 *
 *   npx vite-node scripts/reports-cli.ts -- list [--status new] [--category connect] [--locale vi] [--since 7d] [--limit 50]
 *   npx vite-node scripts/reports-cli.ts -- show <id> [--log] [--json]
 *   npx vite-node scripts/reports-cli.ts -- download <id> [--out <dir>]
 *   npx vite-node scripts/reports-cli.ts -- status <id> <new|triaged|closed>
 *   npx vite-node scripts/reports-cli.ts -- answer <id> <looking|needs-answer|fixed|none> [--ask model,phone] [--version 2.0.0]
 *   npx vite-node scripts/reports-cli.ts -- delete <id> --yes
 *   npx vite-node scripts/reports-cli.ts -- promote <id> [--yes] [--repo owner/name] [--label bug]
 *   npx vite-node scripts/reports-cli.ts -- link <id> <issue-url>
 *
 * Needs REPORTS_API_URL and REPORTS_ADMIN_TOKEN, from the environment or from
 * ~/.config/airreps-studio/reports.env (override the path with REPORTS_ENV_FILE).
 *
 * `answer` sets what the sender sees about the report in Studio, under "Your reports".
 *
 * `promote` opens a public GitHub issue through the `gh` CLI. Only the sanitised
 * summary from src/report/summary.ts goes into it: problem type, description,
 * model, firmware, platform, Studio version and the report ID. Contact details,
 * identifiers and logs never leave the private inbox.
 */
import { spawnSync } from "node:child_process";
import { existsSync, mkdirSync, readFileSync, writeFileSync } from "node:fs";
import os from "node:os";
import path from "node:path";
import { isFirmwareWanted } from "../src/report/bootDump";
import { forTerminal } from "../src/report/plainText";
import {
  FIXED_IN_PATTERN,
  LANGUAGE_TAG_PATTERN,
  PUBLIC_ANSWERS,
  REPORT_CATEGORIES,
  REPORT_STATUSES,
  SENDER_QUESTIONS,
  knownQuestions,
  normalizeReportId,
  type ReportPayload,
} from "../src/report/schema";
import { buildIssueDraft, summarizeReport } from "../src/report/summary";

interface ReportRow {
  id: string;
  createdAt: string;
  updatedAt: string;
  expiresAt: string;
  status: string;
  category: string;
  locale: string;
  appVersion: string | null;
  platform: string | null;
  transport: string | null;
  family: string | null;
  model: string | null;
  firmware: string | null;
  connected: boolean;
  demo: boolean;
  hasContact: boolean;
  verified: boolean;
  excerpt: string | null;
  attachments: Array<{ kind: string; name: string; contentType: string; size: number; note?: string; dropped?: string }>;
  bytes: number;
  issueUrl: string | null;
  answer: string | null;
  fixedIn: string | null;
  questions: string[];
}

const DEFAULT_REPO = "airpodsreplicas/airreps-studio";
const VALUE_FLAGS = new Set(["status", "category", "locale", "since", "before", "limit", "out", "repo", "label", "version", "ask"]);
const SWITCH_FLAGS = new Set(["yes", "force", "json", "log", "help"]);
const ISSUE_URL = /^https:\/\/github\.com\/[\w.-]+\/[\w.-]+\/issues\/\d+$/;

class CliError extends Error {}

/** Reports are written by strangers, so everything goes through here on its way to the terminal. */
function print(text: string): void {
  console.log(forTerminal(text));
}

function parseArgs(argv: string[]): { positional: string[]; flags: Map<string, string | true> } {
  const positional: string[] = [];
  const flags = new Map<string, string | true>();
  const args = argv.filter((a) => a !== "--");
  for (let i = 0; i < args.length; i++) {
    const arg = args[i];
    if (!arg.startsWith("--")) {
      positional.push(arg);
      continue;
    }
    const eq = arg.indexOf("=");
    const name = arg.slice(2, eq < 0 ? undefined : eq);
    const inline = eq < 0 ? undefined : arg.slice(eq + 1);
    if (SWITCH_FLAGS.has(name)) {
      // A switch is on or absent. `--yes=false` must not count as a confirmation.
      if (inline !== undefined) throw new CliError(`--${name} does not take a value`);
      flags.set(name, true);
    } else if (VALUE_FLAGS.has(name)) {
      const value = inline ?? args[++i];
      if (value === undefined || value === "") throw new CliError(`--${name} needs a value`);
      flags.set(name, value);
    } else throw new CliError(`Unknown option --${name}`);
  }
  return { positional, flags };
}

/** https anywhere, plain http only for a wrangler dev server on this machine. */
function isAllowedApiUrl(raw: string): boolean {
  let url: URL;
  try {
    url = new URL(raw);
  } catch {
    return false;
  }
  if (url.username || url.password) return false;
  if (url.protocol === "https:") return true;
  return url.protocol === "http:" && ["localhost", "127.0.0.1", "[::1]"].includes(url.hostname);
}

/** KEY=value lines; quotes optional, `#` comments and blank lines ignored. */
function parseEnvFile(text: string): Record<string, string> {
  const out: Record<string, string> = {};
  for (const line of text.split(/\r?\n/)) {
    const m = /^\s*(?:export\s+)?([A-Z0-9_]+)\s*=\s*(.*?)\s*$/.exec(line);
    if (!m || line.trim().startsWith("#")) continue;
    out[m[1]] = m[2].replace(/^(['"])(.*)\1$/, "$2");
  }
  return out;
}

function loadConfig(): { api: string; token: string } {
  const file =
    process.env.REPORTS_ENV_FILE ?? path.join(os.homedir(), ".config", "airreps-studio", "reports.env");
  const fromFile = existsSync(file) ? parseEnvFile(readFileSync(file, "utf8")) : {};
  const api = process.env.REPORTS_API_URL ?? fromFile.REPORTS_API_URL;
  const token = process.env.REPORTS_ADMIN_TOKEN ?? fromFile.REPORTS_ADMIN_TOKEN;
  if (!api || !token) {
    throw new CliError(
      "Set REPORTS_API_URL and REPORTS_ADMIN_TOKEN, in the environment or in " +
        "~/.config/airreps-studio/reports.env (see workers/reports/README.md).",
    );
  }
  if (!isAllowedApiUrl(api)) {
    throw new CliError("REPORTS_API_URL must be https (or a local wrangler dev address).");
  }
  return { api: api.replace(/\/+$/, ""), token };
}

async function call(
  config: { api: string; token: string },
  method: string,
  route: string,
  body?: unknown,
): Promise<Response> {
  let res: Response;
  try {
    res = await fetch(`${config.api}${route}`, {
      method,
      headers: {
        Authorization: `Bearer ${config.token}`,
        ...(body === undefined ? {} : { "Content-Type": "application/json" }),
      },
      body: body === undefined ? undefined : JSON.stringify(body),
    });
  } catch (e) {
    throw new CliError(`Could not reach ${config.api}: ${e instanceof Error ? e.message : String(e)}`);
  }
  if (!res.ok) {
    let message = res.statusText;
    try {
      const data = (await res.json()) as { message?: string };
      if (data.message) message = data.message;
    } catch {
      // keep the status text
    }
    throw new CliError(`${method} ${route} failed: ${res.status} ${message}`);
  }
  return res;
}

async function callJson<T>(
  config: { api: string; token: string },
  method: string,
  route: string,
  body?: unknown,
): Promise<T> {
  return (await (await call(config, method, route, body)).json()) as T;
}

function requireId(raw: string | undefined): string {
  const id = raw ? normalizeReportId(raw) : null;
  if (!id) throw new CliError("Expected a report ID such as AR-7F3K2Q.");
  return id;
}

function age(iso: string): string {
  const minutes = Math.max(0, Math.round((Date.now() - Date.parse(iso)) / 60_000));
  if (minutes < 60) return `${minutes}m`;
  if (minutes < 48 * 60) return `${Math.round(minutes / 60)}h`;
  return `${Math.round(minutes / 1440)}d`;
}

function clip(text: string | null | undefined, width: number): string {
  const s = (text ?? "").replace(/\s+/g, " ").trim();
  return s.length > width ? `${s.slice(0, width - 1)}…` : s;
}

function kb(bytes: number): string {
  return bytes < 1024 ? `${bytes} B` : `${(bytes / 1024).toFixed(bytes < 10_240 ? 1 : 0)} KB`;
}

function table(rows: string[][]): string {
  const widths = rows[0].map((_, col) => Math.max(...rows.map((r) => r[col].length)));
  return rows
    .map((r) => r.map((cell, col) => (col === r.length - 1 ? cell : cell.padEnd(widths[col]))).join("  ").trimEnd())
    .join("\n");
}

async function cmdList(config: { api: string; token: string }, flags: Map<string, string | true>): Promise<void> {
  const query = new URLSearchParams();
  for (const key of ["status", "category", "locale", "since", "before", "limit"]) {
    const value = flags.get(key);
    if (typeof value === "string") query.set(key, value);
  }
  const status = query.get("status");
  if (status && !(REPORT_STATUSES as readonly string[]).includes(status)) {
    throw new CliError(`--status must be one of ${REPORT_STATUSES.join(", ")}`);
  }
  const category = query.get("category");
  if (category && !(REPORT_CATEGORIES as readonly string[]).includes(category)) {
    throw new CliError(`--category must be one of ${REPORT_CATEGORIES.join(", ")}`);
  }
  const locale = query.get("locale");
  if (locale && !LANGUAGE_TAG_PATTERN.test(locale)) throw new CliError("--locale must be a language tag such as en or pt-BR");
  const suffix = query.size ? `?${query}` : "";
  const data = await callJson<{ reports: ReportRow[]; counts: Record<string, number>; nextBefore: number | null }>(
    config,
    "GET",
    `/admin/reports${suffix}`,
  );
  if (flags.has("json")) {
    print(JSON.stringify(data, null, 2));
    return;
  }
  const counts = REPORT_STATUSES.map((s) => `${data.counts[s] ?? 0} ${s}`).join(", ");
  print(`Inbox: ${counts}`);
  if (data.reports.length === 0) {
    print("No reports match.");
    return;
  }
  const rows = [["ID", "AGE", "STATUS", "TYPE", "LANG", "MODEL", "FILES", "DESCRIPTION"]];
  for (const r of data.reports) {
    rows.push([
      r.id,
      age(r.createdAt),
      r.status,
      r.category,
      r.locale,
      clip(r.model ?? (r.connected ? "unknown" : "not connected"), 22) + (r.demo ? " (demo)" : ""),
      String(r.attachments.filter((a) => !a.dropped).length),
      clip(r.excerpt, 70),
    ]);
  }
  print(table(rows));
  if (data.nextBefore !== null) print(`More: add --before ${data.nextBefore}`);
}

/** What Studio shows the sender, in the words of this tool. */
function senderSees(row: ReportRow): string {
  if (row.answer === "fixed") return `fixed in ${row.fixedIn}`;
  if (row.answer === "needs-answer") return `needs-answer (${row.questions.join(", ")})`;
  return row.answer ?? `what follows from its status (${row.status})`;
}

function printReport(row: ReportRow, payload: ReportPayload | null, fullLog: boolean): void {
  const line = (label: string, value: unknown) => print(`${`${label}:`.padEnd(14)}${value ?? "n/a"}`);
  print(`${row.id}  ${row.status}  ${row.category}`);
  line("Sent", `${row.createdAt} (${age(row.createdAt)} ago), kept until ${row.expiresAt.slice(0, 10)}`);
  line("Studio", `${row.appVersion ?? "?"}, ${row.platform ?? "?"}, shown in ${row.locale}`);
  line("Sender sees", senderSees(row));
  line("Device", row.model ? `${row.model}${row.demo ? " (demo mode)" : ""} [${row.family ?? "?"}]` : "not connected");
  line("Firmware", row.firmware);
  line("Connection", row.transport);
  line("Human check", row.verified ? "passed" : "not verified");
  if (row.issueUrl) line("Issue", row.issueUrl);
  for (const a of row.attachments) {
    const lost = a.dropped === "no-room" ? ", not kept: no room for files" : a.dropped ? ", not kept: storing it failed" : "";
    line("Attachment", `${a.name} (${kb(a.size)}${a.note ? `, ${a.note}` : ""}${lost})`);
  }
  if (!payload) {
    print("\nThe report body is no longer stored.");
    return;
  }
  print(`\n${payload.description}\n`);
  if (payload.contact) line("Contact", `${payload.contact}  (private: do not repost)`);
  if (payload.context) line("Opened from", `${payload.context.source}${payload.context.message ? `: ${payload.context.message}` : ""}`);
  const d = payload.diagnostics;
  if (d.saidModel) line("They have", `${d.saidModel}  (picked from a list, not read)`);
  if (d.saidName) line("Shop name", `${d.saidName}  (typed, not read)`);
  if (d.answerShown) line("Answer shown", `${d.answerShown}  (they say it did not help)`);
  const { failure } = d.connection;
  if (failure) {
    const tried = [failure.transport, failure.list && `${failure.list} list`, failure.entry && `${failure.entry} entry`];
    line("Last try", `${failure.reason} (${tried.filter(Boolean).join(", ")})`);
  }
  line("Last error", d.connection.lastError);
  if (d.device) {
    line("Chip", d.device.chip);
    line("All firmware", JSON.stringify(d.device.firmware));
    line("Battery", JSON.stringify(d.device.battery));
    line("Identifiers", JSON.stringify(d.device.identifiers));
  }
  line("Masked", `${d.redaction.masked} identifier(s) before sending`);
  if (d.errors.length) {
    print("\nRecent errors");
    for (const e of d.errors) print(`  -${(e.ago / 1000).toFixed(1)}s  ${e.source}: ${e.message}`);
  }
  const log = fullLog ? d.log : d.log.slice(-25);
  if (log.length) {
    print(`\nSession log (${fullLog ? "all" : "last"} ${log.length} of ${d.log.length}${fullLog ? "" : ", --log for all"})`);
    for (const e of log) {
      const when = `-${(e.ago / 1000).toFixed(1)}s`.padStart(9);
      const what =
        e.kind === "packet"
          ? `${e.dir ?? "  "} ${e.proto ?? ""} ${e.cmd ?? ""} ${e.hex ?? e.text ?? ""}${e.repeat ? `  x${e.repeat}` : ""}`
          : `${e.kind === "error" ? "ERROR" : "event"} ${e.tag ?? ""} ${e.text ?? ""}`;
      print(`${when}  ${what}`);
    }
  }
}

async function cmdShow(config: { api: string; token: string }, id: string, flags: Map<string, string | true>): Promise<void> {
  const data = await callJson<{ report: ReportRow; payload: ReportPayload | null }>(config, "GET", `/admin/reports/${id}`);
  if (flags.has("json")) print(JSON.stringify(data, null, 2));
  else printReport(data.report, data.payload, flags.has("log"));
}

async function cmdDownload(config: { api: string; token: string }, id: string, flags: Map<string, string | true>): Promise<void> {
  const data = await callJson<{ report: ReportRow; payload: ReportPayload | null }>(config, "GET", `/admin/reports/${id}`);
  const out = flags.get("out");
  // Outside the repository by default, so a private report is never committed by accident.
  const dir = path.resolve(typeof out === "string" ? out : path.join(os.tmpdir(), "airreps-reports", id));
  mkdirSync(dir, { recursive: true, mode: 0o700 });
  const saved: string[] = [];
  if (data.payload) {
    const file = path.join(dir, "report.json");
    writeFileSync(file, `${JSON.stringify(data.payload, null, 2)}\n`, { mode: 0o600 });
    saved.push(file);
  }
  for (const a of data.report.attachments) {
    // The name comes from the server: keep it to a plain file name.
    if (a.dropped || !/^[A-Za-z0-9._-]{1,80}$/.test(a.name) || a.name.startsWith(".")) continue;
    const res = await call(config, "GET", `/admin/reports/${id}/attachments/${a.name}`);
    const file = path.join(dir, a.name);
    writeFileSync(file, Buffer.from(await res.arrayBuffer()), { mode: 0o600 });
    saved.push(file);
  }
  if (saved.length === 0) print("Nothing stored for this report any more.");
  for (const file of saved) print(file);
}

async function cmdStatus(config: { api: string; token: string }, id: string, status: string | undefined): Promise<void> {
  if (!status || !(REPORT_STATUSES as readonly string[]).includes(status)) {
    throw new CliError(`Status must be one of ${REPORT_STATUSES.join(", ")}`);
  }
  const data = await callJson<{ report: ReportRow }>(config, "PATCH", `/admin/reports/${id}`, { status });
  print(`${data.report.id} is now ${data.report.status}. Its sender sees: ${senderSees(data.report)}`);
}

async function cmdAnswer(config: { api: string; token: string }, id: string, answer: string | undefined, flags: Map<string, string | true>): Promise<void> {
  if (answer !== "none" && !(PUBLIC_ANSWERS as readonly (string | undefined)[]).includes(answer)) {
    throw new CliError(`Answer must be one of ${PUBLIC_ANSWERS.join(", ")}, none`);
  }
  const version = flags.get("version");
  if (answer === "fixed" && (typeof version !== "string" || !FIXED_IN_PATTERN.test(version))) {
    throw new CliError("Say which Studio version fixes it: --version 2.0.0");
  }
  const asked = String(flags.get("ask") ?? "").split(",");
  const questions = knownQuestions(asked);
  if (answer === "needs-answer" && questions.length !== asked.length) {
    throw new CliError(`Say what to ask for: --ask with one or more of ${SENDER_QUESTIONS.join(",")}`);
  }
  if (questions.includes("firmware")) {
    const { payload } = await callJson<{ payload: ReportPayload }>(config, "GET", `/admin/reports/${id}`);
    const { fotaCompany, primary } = payload.diagnostics.device?.firmware ?? {};
    if (!isFirmwareWanted(fotaCompany, primary)) {
      throw new CliError("Studio does not offer to send the firmware of this version. See WANTED_FIRMWARE in src/report/bootDump.ts.");
    }
    // A Studio from before 2.4.3 does not know this question. It then asks for a reload instead.
    if (!questions.includes("newest")) questions.push("newest");
  }
  const { report } = await callJson<{ report: ReportRow }>(config, "PATCH", `/admin/reports/${id}`, {
    answer: answer === "none" ? null : answer,
    ...(answer === "fixed" ? { fixedIn: version } : {}),
    ...(answer === "needs-answer" ? { questions } : {}),
  });
  print(`The sender of ${report.id} now sees: ${senderSees(report)}`);
}

async function cmdDelete(config: { api: string; token: string }, id: string, flags: Map<string, string | true>): Promise<void> {
  if (!flags.has("yes")) {
    const data = await callJson<{ report: ReportRow }>(config, "GET", `/admin/reports/${id}`);
    print(`${id}: ${clip(data.report.excerpt, 80)} (${data.report.attachments.length} attachment(s))`);
    print("This deletes the report and its attachments for good. Run again with --yes.");
    return;
  }
  await callJson(config, "DELETE", `/admin/reports/${id}`);
  print(`${id} deleted`);
}

async function cmdPromote(config: { api: string; token: string }, id: string, flags: Map<string, string | true>): Promise<void> {
  const repoFlag = flags.get("repo");
  const repo = typeof repoFlag === "string" ? repoFlag : (process.env.REPORTS_ISSUE_REPO ?? DEFAULT_REPO);
  if (!/^[\w.-]+\/[\w.-]+$/.test(repo)) throw new CliError("--repo must look like owner/name");
  const label = flags.get("label");
  if (typeof label === "string" && !/^[\w][\w .:/-]{0,49}$/.test(label)) {
    throw new CliError("--label must be a plain label name");
  }
  const data = await callJson<{ report: ReportRow; payload: ReportPayload | null }>(config, "GET", `/admin/reports/${id}`);
  if (!data.payload) throw new CliError("The report body is no longer stored, so there is nothing to promote.");
  if (data.report.issueUrl && !flags.has("force")) {
    throw new CliError(`Already promoted: ${data.report.issueUrl} (use --force to open another issue).`);
  }
  const draft = buildIssueDraft(summarizeReport(id, data.payload, 1200));
  print(`Repository: ${repo} (public)\nTitle:      ${draft.title}\n\n${draft.body}\n`);
  if (!flags.has("yes")) {
    print("Dry run. Read the text above: it will be public. Run again with --yes to open the issue.");
    return;
  }
  const args = ["issue", "create", "--repo", repo, "--title", draft.title, "--body-file", "-"];
  if (typeof label === "string") args.push("--label", label);
  const gh = spawnSync("gh", args, { input: draft.body, encoding: "utf8" });
  if (gh.error) throw new CliError(`Could not run gh: ${gh.error.message}`);
  if (gh.status !== 0) throw new CliError(`gh issue create failed: ${gh.stderr.trim()}`);
  const issueUrl = /https:\/\/github\.com\/[\w.-]+\/[\w.-]+\/issues\/\d+/.exec(gh.stdout)?.[0];
  if (!issueUrl) throw new CliError(`gh did not print an issue URL: ${gh.stdout.trim()}`);
  // The issue exists from here on. Say so before the inbox update, which can still fail.
  print(`Opened ${issueUrl}`);
  try {
    await linkIssue(config, id, issueUrl);
  } catch (e) {
    throw new CliError(
      `${e instanceof Error ? e.message : String(e)}\n` +
        `The issue is open but ${id} is not linked to it yet. Do not promote again; run:\n` +
        `  npx vite-node scripts/reports-cli.ts -- link ${id} ${issueUrl}`,
    );
  }
}

async function linkIssue(config: { api: string; token: string }, id: string, issueUrl: string): Promise<void> {
  await callJson(config, "PATCH", `/admin/reports/${id}`, { status: "triaged", issueUrl });
  print(`${id} is now triaged and linked to ${issueUrl}`);
}

/** Record an issue that already exists, without opening one. */
async function cmdLink(config: { api: string; token: string }, id: string, issueUrl: string | undefined): Promise<void> {
  if (!issueUrl || !ISSUE_URL.test(issueUrl)) {
    throw new CliError("Expected an issue URL such as https://github.com/owner/name/issues/12.");
  }
  await linkIssue(config, id, issueUrl);
}

const USAGE = `Usage: npx vite-node scripts/reports-cli.ts -- <command>

  list [--status new|triaged|closed] [--category <type>] [--locale <tag>] [--since 7d] [--limit 50] [--json]
  show <id> [--log] [--json]
  download <id> [--out <dir>]
  status <id> <new|triaged|closed>
  answer <id> looking | none
  answer <id> needs-answer --ask ${SENDER_QUESTIONS.join(",")}
  answer <id> fixed --version 2.0.0
  delete <id> --yes
  promote <id> [--yes] [--force] [--repo owner/name] [--label <label>]
  link <id> <issue-url>`;

async function main(): Promise<void> {
  const { positional, flags } = parseArgs(process.argv.slice(2));
  const [command, idArg, extra] = positional;
  if (!command || command === "help" || flags.has("help")) {
    print(USAGE);
    return;
  }
  const config = loadConfig();
  switch (command) {
    case "list":
      return cmdList(config, flags);
    case "show":
      return cmdShow(config, requireId(idArg), flags);
    case "download":
      return cmdDownload(config, requireId(idArg), flags);
    case "status":
      return cmdStatus(config, requireId(idArg), extra);
    case "answer":
      return cmdAnswer(config, requireId(idArg), extra, flags);
    case "delete":
      return cmdDelete(config, requireId(idArg), flags);
    case "promote":
      return cmdPromote(config, requireId(idArg), flags);
    case "link":
      return cmdLink(config, requireId(idArg), extra);
    default:
      throw new CliError(`Unknown command "${command}".\n\n${USAGE}`);
  }
}

main().catch((e: unknown) => {
  console.error(e instanceof CliError ? forTerminal(e.message) : e);
  process.exitCode = 1;
});
