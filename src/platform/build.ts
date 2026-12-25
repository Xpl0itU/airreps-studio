/**
 * Vite plugin for everything around the app: the start-up script and first screen in
 * index.html, version.json, the offline worker and the Content Security Policy. It runs while
 * building (vite.config.ts), never in the browser.
 */
import { createHash } from "node:crypto";
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";
import { runnerImport, transformWithEsbuild, type Plugin, type Rollup, type ViteDevServer } from "vite";
import type { MessageKey } from "../i18n/en";
import { OFFLINE_COPY, SAVED_COPY_PREFIX } from "./offlineSwitch";
import { isOtherLanguage, splitTexts } from "./texts";

type AllTexts = typeof import("./allTexts");

const source = (name: string) => fs.readFileSync(new URL(`./${name}`, import.meta.url), "utf8");
const sha256 = (data: string | Uint8Array) => createHash("sha256").update(data);
export const integrityOf = (data: string | Uint8Array) => `sha256-${sha256(data).digest("base64")}`;

/** JSON that may stand inside a <script>. */
const inlineJson = (value: unknown) => JSON.stringify(value).replaceAll("<", "\\u003c");

/** Fails the build when the code needs a newer browser than the one it must still talk to. */
async function minify(code: string, file: string, target: "es5" | "es2020"): Promise<string> {
  return (await transformWithEsbuild(code, file, { minify: true, target, charset: "utf8", sourcemap: false })).code.trim();
}

async function readTexts(server?: ViteDevServer) {
  // Not a plain import: then `vite dev` would restart whenever a text changes.
  const file = fileURLToPath(new URL("./allTexts.ts", import.meta.url));
  const { ALL_TEXTS } = server
    ? ((await server.ssrLoadModule(file)) as AllTexts)
    : (await runnerImport<AllTexts>(file, { logLevel: "error" })).module;
  return ALL_TEXTS;
}

/** The texts index.html needs, in every language: `data-text` in the page, `boot.*` in the script. */
async function firstScreenTexts(html: string, server?: ViteDevServer) {
  const languages = await readTexts(server);
  const [english] = languages;
  const keys = new Set([
    ...Array.from(html.matchAll(/data-text="([^"]+)"/g), (m) => m[1]),
    ...Object.keys(english.texts).filter((key) => key.startsWith("boot.")),
  ]) as Set<MessageKey>;
  const unknown = [...keys].filter((key) => !(key in english.texts));
  if (unknown.length) throw new Error(`index.html uses texts that don't exist: ${unknown.join(", ")}`);
  const texts: Record<string, Record<string, string>> = {};
  const htmlLang: Record<string, string> = {};
  for (const language of languages) {
    texts[language.id] = Object.fromEntries(Array.from(keys, (key) => [key, language.texts[key]]));
    htmlLang[language.id] = language.htmlLang;
  }
  return { texts, htmlLang };
}

const escapeHtml = (text: string) => text.replaceAll("&", "&amp;").replaceAll("<", "&lt;");

/** Puts the start-up script and the English texts into index.html. */
async function fillIndexHtml(html: string, server?: ViteDevServer): Promise<string> {
  const { texts, htmlLang } = await firstScreenTexts(html, server);
  const boot = await minify(
    source("boot.js")
      .replace("__BOOT_TEXTS__", () => inlineJson(texts))
      .replace("__BOOT_HTML_LANG__", () => inlineJson(htmlLang))
      .replace("__BOOT_AUTO__", String(!server)),
    "boot.js",
    "es5",
  );
  return html
    .replace("<!-- boot.js -->", () => `<script>${boot}</script>`)
    .replace(/(data-text="([^"]+)"[^>]*>)/g, (tag, _, key: string) => tag + escapeHtml(texts.en[key]));
}

/** Changes with every script, style and text (their names carry a hash), not with a readme commit. */
const buildId = (bundle: Rollup.OutputBundle, page: string) =>
  sha256([...Object.keys(bundle).sort(), page].join("\n")).digest("hex").slice(0, 12);

/** Everything Studio needs without internet. Firmware is 86 MB and always comes from the server. */
const SAVED = /^(assets|buds|chips|chimes)\/|^(manifest\.webmanifest|favicon\.ico|studio-favicon-32\.png)$/;
/** Letters of other languages. Like their dictionaries, only saved where they are used. */
const OTHER_LETTERS = /\/geist-(mono-)?(latin-ext|cyrillic|vietnamese)-/;

type SavedFile = [address: string, integrity: string, onlyIfUsed?: 1];

export function savedFiles(release: Map<string, Uint8Array>, dictionaries: Set<string>): SavedFile[] {
  // "./" and not index.html: that address is a redirect on Cloudflare Pages.
  const files: SavedFile[] = [["./", integrityOf(release.get("index.html")!)]];
  for (const [file, data] of release) {
    if (!SAVED.test(file)) continue;
    const onlyIfUsed = dictionaries.has(file) || OTHER_LETTERS.test(file);
    files.push(onlyIfUsed ? [`./${file}`, integrityOf(data), 1] : [`./${file}`, integrityOf(data)]);
  }
  return files;
}

export async function serviceWorker(mode: typeof OFFLINE_COPY, files: SavedFile[]): Promise<string> {
  if (mode === "off") {
    return minify(source("sw-off.js").replace("__PREFIX__", SAVED_COPY_PREFIX), "sw-off.js", "es2020");
  }
  const list = JSON.stringify(files);
  return minify(
    source("sw.js")
      .replace("__PREFIX__", SAVED_COPY_PREFIX)
      .replace("__RELEASE__", sha256(list).digest("hex").slice(0, 12))
      .replace("__FILES__", () => list),
    "sw.js",
    "es2020",
  );
}

/** The files of a build, by address. Without firmware, which nothing here needs. */
export function readRelease(outDir: string): Map<string, Uint8Array> {
  const names = fs.readdirSync(outDir, { recursive: true, withFileTypes: true });
  return new Map(
    names
      .filter((entry) => entry.isFile())
      .map((entry) => path.join(entry.parentPath, entry.name))
      .map((file): [string, string] => [path.relative(outDir, file).split(path.sep).join("/"), file])
      .filter(([name]) => !name.startsWith("firmware/"))
      .sort(([a], [b]) => (a < b ? -1 : 1))
      .map(([name, file]) => [name, fs.readFileSync(file)]),
  );
}

/** Files index.html asks for that the build doesn't have: a blank page for everyone. */
export function missingFiles(html: string, release: Map<string, Uint8Array>): string[] {
  return Array.from(html.matchAll(/(?:src|href)="\.\/([^"?#]+)/g), (m) => m[1]).filter((file) => !release.has(file));
}

export function studioPlatform(app: { version: string; commit: string | null }): Plugin[] {
  return [splitTexts(readTexts), aroundTheApp(app)];
}

function aroundTheApp(app: { version: string; commit: string | null }): Plugin {
  let outDir = "dist";
  return {
    name: "studio-platform",
    configResolved(config) {
      outDir = path.resolve(config.root, config.build.outDir);
    },
    transformIndexHtml: {
      order: "pre",
      handler: (html, ctx) => fillIndexHtml(html, ctx.server),
    },
    generateBundle: {
      // After Vite has written index.html into the bundle.
      order: "post",
      handler(_, bundle) {
        const page = bundle["index.html"];
        if (page?.type !== "asset") return;
        const html = String(page.source);
        const build = buildId(bundle, html);
        page.source = html.replace(
          'name="studio-version" content="dev"',
          `name="studio-version" content="${[app.version, app.commit ?? "-", build].join(" ")}"`,
        );
        this.emitFile({ type: "asset", fileName: "version.json", source: JSON.stringify({ ...app, build }) });
      },
    },
    writeBundle: {
      order: "post",
      async handler(_, bundle) {
        const release = readRelease(outDir);
        const html = new TextDecoder().decode(release.get("index.html"));
        const missing = missingFiles(html, release);
        if (missing.length) this.error(`index.html needs files that are not in the build: ${missing.join(", ")}`);

        const inline = Array.from(html.matchAll(/<script>([\s\S]*?)<\/script>/g), (m) => `'${integrityOf(m[1])}'`);
        const headers = new TextDecoder().decode(release.get("_headers"));
        fs.writeFileSync(path.join(outDir, "_headers"), headers.replace("'inline-scripts'", inline.join(" ")));

        const dictionaries = new Set(
          Object.values(bundle)
            .filter((f) => f.type === "chunk" && !f.isEntry && isOtherLanguage(f.facadeModuleId))
            .map((f) => f.fileName),
        );
        const worker = await serviceWorker(OFFLINE_COPY, savedFiles(release, dictionaries));
        fs.writeFileSync(path.join(outDir, "sw.js"), worker);
      },
    },
  };
}
