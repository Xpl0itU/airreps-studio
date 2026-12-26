import fs from "node:fs";
import vm from "node:vm";
import { describe, expect, it } from "vitest";
import { LOCALE_STORAGE_KEY, detectInitialLocale } from "../i18n";
import { LOCALE_IDS, localeInfo } from "../i18n/locales";

const SOURCE = fs.readFileSync("src/platform/boot.js", "utf8");

/** Runs the start-up script in a made-up browser. */
function boot(browser: Record<string, unknown>): void {
  const byId = (value: (id: (typeof LOCALE_IDS)[number]) => unknown) =>
    JSON.stringify(Object.fromEntries(LOCALE_IDS.map((id) => [id, value(id)])));
  const code = SOURCE.replace("__BOOT_TEXTS__", byId(() => ({})))
    .replace("__BOOT_HTML_LANG__", byId((id) => localeInfo(id).htmlLang))
    .replace("__BOOT_AUTO__", "true");
  vm.runInNewContext(code, {
    location: { search: "" },
    navigator: { language: "en", languages: ["en"] },
    localStorage: { getItem: () => null },
    sessionStorage: { getItem: () => null },
    setTimeout: () => 0,
    ...browser,
  });
}

function bootLanguage(saved: string | null, languages: string[]): string {
  const window = { addEventListener: () => {}, studioBoot: undefined as unknown as { paint(): void } };
  const document = { documentElement: { lang: "" }, querySelectorAll: () => [] };
  boot({
    window,
    document,
    navigator: { language: languages[0], languages },
    localStorage: { getItem: (key: string) => (key === LOCALE_STORAGE_KEY ? saved : null) },
  });
  window.studioBoot.paint();
  return document.documentElement.lang;
}

describe("the start-up script", () => {
  it.each([
    [null, ["en-US"]],
    [null, ["zh-Hans-SG", "en"]],
    [null, ["da", "zh-TW", "en"]],
    [null, ["da", "xx"]],
    ["zh", ["en-US"]],
    ["en", ["zh-CN"]],
    ["klingon", ["zh-CN"]],
    // Not a language: a name every object has.
    ["toString", ["zh-CN"]],
  ])("picks the same language as the app (saved %s, browser %j)", (saved, languages) => {
    const app = detectInitialLocale({
      storage: { getItem: () => saved },
      navigatorLanguage: languages[0],
      navigatorLanguages: languages,
    });
    expect(bootLanguage(saved, languages)).toBe(localeInfo(app).htmlLang);
  });
});

describe("fetching parts again", () => {
  /** The page has two scripts. `stored` is what the browser keeps under a name, and it lets nothing else through. */
  function browserWith(stored: Record<string, "script" | "page" | "missing">) {
    const asked: string[] = [];
    const window = { addEventListener: () => {}, studioBoot: undefined as unknown as StudioBoot };
    boot({
      window,
      document: { querySelectorAll: () => [{ src: "main.js" }, { href: "react.js" }] },
      fetch: async (url: string, { cache }: { cache: string }) => {
        asked.push(`${cache} ${url}`);
        const answer = cache === "reload" ? "script" : stored[url];
        return {
          ok: answer !== "missing",
          headers: { get: () => (answer === "script" ? "text/javascript" : "text/html") },
          arrayBuffer: async () => new ArrayBuffer(0),
        };
      },
    });
    return { asked, refetch: (failed: string[]) => window.studioBoot.refetch(failed) };
  }

  it("downloads each file once when many parts fail together", async () => {
    const { asked, refetch } = browserWith({ "main.js": "script", "react.js": "script" });
    await Promise.all([refetch(["eq.js"]), refetch(["eq.js"]), refetch(["controls.js"]), refetch([])]);
    // Not the two that are fine: "force-cache" takes those from the browser.
    expect(asked.sort()).toEqual(["force-cache main.js", "force-cache react.js", "reload controls.js", "reload eq.js"]);
  });

  it("replaces a page that was stored under a script's name, and what is missing", async () => {
    const { asked, refetch } = browserWith({ "main.js": "page", "react.js": "missing" });
    await refetch([]);
    expect(asked).toContain("reload main.js");
    expect(asked).toContain("reload react.js");
  });

  it("asks again the next time", async () => {
    const { asked, refetch } = browserWith({ "main.js": "script", "react.js": "script" });
    await refetch(["eq.js"]);
    await refetch(["eq.js"]);
    expect(asked.filter((a) => a === "reload eq.js")).toHaveLength(2);
  });
});
