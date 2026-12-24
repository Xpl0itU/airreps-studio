import fs from "node:fs";
import vm from "node:vm";
import { describe, expect, it } from "vitest";
import { LOCALE_STORAGE_KEY, detectInitialLocale } from "../i18n";
import { LOCALE_IDS, localeInfo } from "../i18n/locales";

const SOURCE = fs.readFileSync("src/platform/boot.js", "utf8");

/** Runs the start-up script in a made-up browser and returns the language it picked. */
function bootLanguage(saved: string | null, languages: string[]): string {
  const byId = (value: (id: (typeof LOCALE_IDS)[number]) => unknown) =>
    JSON.stringify(Object.fromEntries(LOCALE_IDS.map((id) => [id, value(id)])));
  const code = SOURCE.replace("__BOOT_TEXTS__", byId(() => ({})))
    .replace("__BOOT_HTML_LANG__", byId((id) => localeInfo(id).htmlLang))
    .replace("__BOOT_AUTO__", "true");
  const window = { addEventListener: () => {}, studioBoot: undefined as unknown as { paint(): void } };
  const document = { documentElement: { lang: "" }, querySelectorAll: () => [] };
  vm.runInNewContext(code, {
    window,
    document,
    location: { search: "" },
    navigator: { language: languages[0], languages },
    localStorage: { getItem: (key: string) => (key === LOCALE_STORAGE_KEY ? saved : null) },
    sessionStorage: { getItem: () => null },
    setTimeout: () => 0,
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
