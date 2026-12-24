import { createServer, type Server } from "node:http";
import { gzipSync } from "node:zlib";
import path from "node:path";
import type { AddressInfo } from "node:net";
import { integrityOf, readRelease, savedFiles, serviceWorker } from "../src/platform/build";

/** A build, by address: what a deploy uploads. */
export type Release = Map<string, Uint8Array>;

const TYPES: Record<string, string> = {
  ".html": "text/html; charset=utf-8",
  ".js": "text/javascript",
  ".css": "text/css",
  ".json": "application/json",
  ".webmanifest": "application/manifest+json",
  ".webp": "image/webp",
  ".png": "image/png",
  ".ico": "image/x-icon",
  ".woff2": "font/woff2",
  ".wav": "audio/wav",
};

/** `_headers`, as far as Studio uses it: paths with one `*` at the end. */
function headersFor(release: Release, url: string): Record<string, string> {
  const headers: Record<string, string> = { "cache-control": "public, max-age=0, must-revalidate" };
  let applies = false;
  for (const line of new TextDecoder().decode(release.get("_headers")).split("\n")) {
    if (!line.trim() || line.startsWith("#")) continue;
    if (!line.startsWith(" ")) {
      applies = line.endsWith("*") ? url.startsWith(line.slice(0, -1)) : url === line;
    } else if (applies) {
      const at = line.indexOf(":");
      headers[line.slice(0, at).trim().toLowerCase()] = line.slice(at + 1).trim();
    }
  }
  return headers;
}

export interface Answer {
  status?: number;
  body?: string;
  headers?: Record<string, string>;
}

/** What the next request for an address gets instead of the file. "hang": no answer at all. */
export type Fault = (url: string) => Answer | "hang" | undefined;

/** Serves a build the way Cloudflare Pages does, with room for things going wrong. */
export class PagesServer {
  release: Release;
  fault: Fault = () => undefined;
  /** The long Content Security Policy blocks instead of only reporting. */
  enforcePolicy = false;
  requests: string[] = [];
  base = "";
  private server: Server | null = null;

  constructor(release: Release) {
    this.release = release;
  }

  async start(): Promise<void> {
    this.server = createServer((request, response) => {
      const url = new URL(request.url!, "http://pages").pathname;
      this.requests.push(url);
      const fault = this.fault(url);
      if (fault === "hang") return;
      const send = (status: number, headers: Record<string, string>, body: string | Uint8Array = "") => {
        response.writeHead(status, headers).end(body);
      };
      if (fault) return send(fault.status ?? 200, fault.headers ?? {}, fault.body);
      if (url === "/index.html") return send(308, { location: "/" });
      const file = url === "/" ? "index.html" : url.slice(1);
      const data = this.release.get(file);
      if (!data) return send(404, { "content-type": TYPES[".html"], "cache-control": "no-store" }, this.release.get("404.html"));
      const headers = headersFor(this.release, url);
      if (this.enforcePolicy) headers["content-security-policy"] = headers["content-security-policy-report-only"];
      headers["content-type"] = TYPES[path.extname(file)] ?? "application/octet-stream";
      if (!/^(text|application)\//.test(headers["content-type"])) return send(200, headers, data);
      send(200, { ...headers, "content-encoding": "gzip" }, gzipSync(data, { level: 1 }));
    });
    await new Promise<void>((done) => this.server!.listen(0, "127.0.0.1", done));
    this.base = `http://127.0.0.1:${(this.server!.address() as AddressInfo).port}`;
  }

  /** Cuts open connections too: from now on the server is not there. */
  async stop(): Promise<void> {
    const server = this.server;
    this.server = null;
    server?.closeAllConnections();
    await new Promise<void>((done) => (server ? server.close(() => done()) : done()));
  }
}

export const builtRelease = (): Release => readRelease("dist");

/** The file name of the main script. */
export const mainScript = (release: Release) =>
  /assets\/index-[\w-]+\.js/.exec(new TextDecoder().decode(release.get("index.html")))![0];

/** The next version: our own scripts have other content, so other names, and the worker knows. */
export async function nextRelease(release: Release, mode: "on" | "off" = "on"): Promise<Release> {
  const renamed = [...release.keys()]
    .filter((file) => /^assets\/(?!vendor).*\.js$/.test(file))
    .map((file) => [path.basename(file), path.basename(file).replace(/[\w-]{8}\.js$/, "NextOne1.js")]);
  const rename = (text: string) => renamed.reduce((done, [from, to]) => done.replaceAll(from, to), text);
  const next: Release = new Map();
  for (const [file, data] of release) {
    const isText = /\.(js|html|json)$/.test(file);
    next.set(rename(file), isText ? new TextEncoder().encode(rename(new TextDecoder().decode(data))) : data);
  }
  const buildOf = (r: Release) => (JSON.parse(new TextDecoder().decode(r.get("version.json"))) as { build: string }).build;
  const build = integrityOf(next.get("index.html")!).slice(7, 19).replace(/\W/g, "x");
  for (const file of ["index.html", "version.json"]) {
    const text = new TextDecoder().decode(next.get(file)).replaceAll(buildOf(release), build);
    next.set(file, new TextEncoder().encode(text));
  }
  next.set("sw.js", new TextEncoder().encode(await serviceWorker(mode, savedFiles(next, new Set()))));
  return next;
}
