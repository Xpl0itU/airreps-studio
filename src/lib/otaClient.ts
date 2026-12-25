/**
 * Official Vendor OTA Client — talks to AirReps Studio's Cloudflare Worker proxy
 * (`https://ota.airpodsreplicas.com`) to check & stream official firmware updates
 * across all three ecosystems:
 *   - TigerBuilder / FlyCC (`twsfota.198509.xyz`)
 *   - Huilian / StarFun (`ota.starfun.fun`)
 *   - HR / BullSuper (`43.138.251.38`)
 */

import { FlashError, whyOf } from "./flashText";

export const STUDIO_OTA_PROXY_URL = "https://ota.airpodsreplicas.com";

export interface OtaProxyFile {
  role: "unified" | "left" | "right" | "filesystem";
  filename: string;
  proxyPath: string;
}

export interface FlyccOtaCheckResult {
  ok: boolean;
  vendor: "flycc";
  project: string;
  chip: string;
  currentVersion: string;
  latestVersion: string | null;
  isUpdateAvailable: boolean;
  mode: "unified" | "dual-lr" | "single-rofs";
  files: OtaProxyFile[];
  releaseNotes?: string | null;
  error?: string;
}

export interface StarfunOtaCheckResult {
  ok: boolean;
  vendor: "starfun";
  model: string;
  currentVersion: string;
  latestVersion: string | null;
  isUpdateAvailable: boolean;
  comment?: string | null;
  file: { filename: string; proxyPath: string } | null;
  error?: string;
}

export interface BullsuperOtaCheckResult {
  ok: boolean;
  vendor: "bullsuper";
  deviceType: string;
  leftVersion: number | string | null;
  rightVersion: number | string | null;
  remark?: string | null;
  isUpdateAvailable: boolean;
  files: OtaProxyFile[];
  error?: string;
}

export function buildOtaDownloadUrl(
  proxyPath: string,
  baseUrl = STUDIO_OTA_PROXY_URL,
): string {
  if (/^https?:\/\//i.test(proxyPath)) {
    throw new FlashError("flash.online.downloadFailed", {}, "refused a non-relative path");
  }
  const clean = proxyPath.startsWith("/") ? proxyPath : `/${proxyPath}`;
  return `${baseUrl.replace(/\/+$/, "")}${clean}`;
}

/** The connection broke while the file was coming in. */
const interrupted = (e: unknown): never => {
  throw new FlashError("flash.online.interrupted", {}, whyOf(e));
};

async function reach(url: string, cache: RequestCache): Promise<Response> {
  try {
    return await fetch(url, { cache });
  } catch (e) {
    throw new FlashError("flash.online.unreachable", {}, whyOf(e));
  }
}

/** Ask the proxy. Its own `error` is for support: it names vendors and status codes. */
async function askServer<T extends { ok: boolean; error?: string }>(url: string): Promise<T> {
  const res = await reach(url, "no-store");
  const json = (await res.json().catch(() => null)) as T | null;
  if (!res.ok || !json?.ok) {
    throw new FlashError(
      res.status === 429 ? "flash.online.busy" : "flash.online.checkFailed",
      {},
      json?.error || `HTTP ${res.status}`,
    );
  }
  return json;
}

export interface FlyccOtaCheckOptions {
  project?: string | null;
  company?: string | null;
  module?: string | null;
  baseUrl?: string;
}

export async function checkFlyccOfficialOta(
  version: string,
  chip?: string | null,
  baseUrlOrOptions: string | FlyccOtaCheckOptions = STUDIO_OTA_PROXY_URL,
): Promise<FlyccOtaCheckResult> {
  const opts: FlyccOtaCheckOptions =
    typeof baseUrlOrOptions === "string"
      ? { baseUrl: baseUrlOrOptions }
      : baseUrlOrOptions;
  const baseUrl = opts.baseUrl ?? STUDIO_OTA_PROXY_URL;
  const qs = new URLSearchParams({ version: version.trim() });
  if (chip?.trim()) qs.set("chip", chip.trim());
  if (opts.project?.trim()) qs.set("project", opts.project.trim());
  if (opts.company?.trim()) qs.set("company", opts.company.trim());
  if (opts.module?.trim()) qs.set("module", opts.module.trim());
  return askServer<FlyccOtaCheckResult>(`${baseUrl}/flycc/check?${qs.toString()}`);
}

export async function checkStarfunOfficialOta(
  model: string,
  version: string,
  baseUrl = STUDIO_OTA_PROXY_URL,
): Promise<StarfunOtaCheckResult> {
  const qs = new URLSearchParams({
    model: model.trim(),
    version: version.trim() || "0",
  });
  return askServer<StarfunOtaCheckResult>(`${baseUrl}/starfun/check?${qs.toString()}`);
}

export async function checkBullsuperOfficialOta(
  otaVersion: string,
  baseUrl = STUDIO_OTA_PROXY_URL,
): Promise<BullsuperOtaCheckResult> {
  const qs = new URLSearchParams({ otaVersion: otaVersion.trim() });
  return askServer<BullsuperOtaCheckResult>(`${baseUrl}/bullsuper/check?${qs.toString()}`);
}

export async function downloadOtaBinary(
  proxyPath: string,
  onProgress?: (loaded: number, total: number) => void,
  baseUrl = STUDIO_OTA_PROXY_URL,
): Promise<Uint8Array<ArrayBuffer>> {
  const url = buildOtaDownloadUrl(proxyPath, baseUrl);
  const res = await reach(url, "no-cache");
  if (!res.ok) {
    throw new FlashError("flash.online.downloadFailed", {}, `HTTP ${res.status}`);
  }
  const total = Number(res.headers.get("content-length")) || 0;
  if (!res.body) {
    const buf = new Uint8Array(await res.arrayBuffer().catch(interrupted));
    onProgress?.(buf.length, buf.length);
    return buf;
  }
  const reader = res.body.getReader();
  const chunks: Uint8Array[] = [];
  let loaded = 0;
  for (;;) {
    const { value, done } = await reader.read().catch(interrupted);
    if (done) break;
    if (value) {
      chunks.push(value);
      loaded += value.length;
      onProgress?.(loaded, total);
    }
  }
  const out = new Uint8Array(loaded);
  let off = 0;
  for (const c of chunks) {
    out.set(c, off);
    off += c.length;
  }
  return out;
}
