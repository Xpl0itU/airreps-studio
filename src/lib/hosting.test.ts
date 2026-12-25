import fs from "node:fs";
import { describe, expect, it } from "vitest";
import { integrityOf, missingFiles, savedFiles, serviceWorker } from "../platform/build";
import { SAVED_COPY_PREFIX } from "../platform/offlineSwitch";

const bytes = (text: string) => new TextEncoder().encode(text);
const headers = fs.readFileSync("public/_headers", "utf8");
/** The rules under one path of `_headers`. */
const rulesFor = (path: string) => {
  const lines = headers.split("\n");
  const from = lines.indexOf(path) + 1;
  expect(from, `${path} is missing in _headers`).toBeGreaterThan(0);
  const to = lines.findIndex((line, i) => i >= from && !line.startsWith("  "));
  return lines.slice(from, to === -1 ? undefined : to).join("\n");
};

describe("hosting on Cloudflare Pages", () => {
  it("answers missing files with a real 404, so a deploy can't leave a page cached as a script", () => {
    // /assets/ is cached for a year. Without 404.html a missing script is index.html with
    // status 200, and that answer would be cached for a year too.
    expect(rulesFor("/assets/*")).toMatch(/Cache-Control: .*immutable/);
    expect(fs.existsSync("public/404.html")).toBe(true);
    // It must not look like the app, or a missing file is mistaken for it again.
    expect(fs.readFileSync("public/404.html", "utf8")).not.toMatch(/<script|id="root"/);
  });

  it("never lets a cache answer for the worker or the version", () => {
    for (const path of ["/sw.js", "/version.json", "/old-assets.json"]) {
      expect(rulesFor(path)).toContain("Cache-Control: no-store");
    }
  });

  it("keeps Studio out of other pages and on https", () => {
    const rules = rulesFor("/*");
    expect(rules).toMatch(/Content-Security-Policy: .*frame-ancestors 'none'/);
    expect(rules).toMatch(/Strict-Transport-Security: max-age=\d{8}$/m);
    // Taking a feature away from Studio itself would break connecting.
    expect(rules).not.toMatch(/(serial|bluetooth|wake-lock|clipboard-\w+)=\(\)/);
  });

  it("stays inside Cloudflare's limit of 2,000 characters a line", () => {
    for (const line of headers.split("\n")) expect(line.length).toBeLessThan(1800);
  });
});

describe("index.html", () => {
  const html = fs.readFileSync("index.html", "utf8");

  it("needs nothing from other servers, which may be slow or blocked", () => {
    const loads = html.match(/<(script|link)[^>]*>/g)!.filter((tag) => !tag.includes('rel="canonical"'));
    expect(loads.filter((tag) => /https?:/.test(tag))).toEqual([]);
  });

  it("starts the watch before anything that can fail", () => {
    expect(html.indexOf("<!-- boot.js -->")).toBeGreaterThan(0);
    expect(html.indexOf("<!-- boot.js -->")).toBeLessThan(html.search(/<(link|script)/));
  });

  it("is refused by the build when a file it needs is missing", () => {
    const page = '<script src="./assets/a-1.js"></script><link href="./icon.png?v=2">';
    expect(missingFiles(page, new Map([["icon.png", bytes("")]]))).toEqual(["assets/a-1.js"]);
  });
});

describe("the offline worker", () => {
  const release = new Map(
    ["assets/index-1.js", "assets/zh-1.js", "assets/geist-cyrillic-1.woff2", "chimes/a.wav", "og-banner.png", "firmware/x.bin", "404.html"].map(
      (file): [string, Uint8Array] => [file, bytes(file)],
    ),
  ).set("index.html", bytes("page"));
  const files = savedFiles(release, new Set(["assets/zh-1.js"]));

  it("saves the app with its hashes, never firmware, and other languages only when used", () => {
    expect(files).toEqual([
      ["./", integrityOf(bytes("page"))],
      ["./assets/index-1.js", integrityOf(bytes("assets/index-1.js"))],
      ["./assets/zh-1.js", integrityOf(bytes("assets/zh-1.js")), 1],
      ["./assets/geist-cyrillic-1.woff2", integrityOf(bytes("assets/geist-cyrillic-1.woff2")), 1],
      ["./chimes/a.wav", integrityOf(bytes("chimes/a.wav"))],
    ]);
  });

  it.each(["on", "off"] as const)("never reloads a page (switch %s)", async (mode) => {
    const code = await serviceWorker(mode, files);
    expect(code).toContain(SAVED_COPY_PREFIX);
    expect(code).not.toMatch(/__[A-Z_]+__|\.reload\(|\.navigate\(|openWindow/);
    // A reload with earbuds connected can lock their port until the browser restarts.
    expect(code).not.toMatch(/cache:"reload"/);
    expect(code.includes("unregister()")).toBe(mode === "off");
  });

  it("removes the same caches as the start-up script", () => {
    expect(fs.readFileSync("src/platform/boot.js", "utf8")).toContain(`"${SAVED_COPY_PREFIX}"`);
  });
});

describe("the installed app", () => {
  const manifest = JSON.parse(fs.readFileSync("public/manifest.webmanifest", "utf8"));

  it("has its icons, and brings the open window to the front instead of reloading it", () => {
    // Browsers fetch one of them on the first visit, for the icon and the offer to install.
    for (const { src } of manifest.icons) expect(fs.statSync(`public/${src}`).size, src).toBeLessThan(100_000);
    expect(manifest.launch_handler).toEqual({ client_mode: "focus-existing" });
  });
});
