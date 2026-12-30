import { afterAll, beforeAll, describe, expect, it } from "vitest";
import type { Page } from "playwright-core";
import { LOCALE_IDS, localeInfo } from "../src/i18n/locales";
import { eachControlsPage, openStudio, startBrowser, stopBrowser, type Demo } from "./harness";
import { atRest, brokenWords } from "./layout";

beforeAll(startBrowser);
afterAll(stopBrowser);

const DEMOS = ["tb", "505", "huilian", "hr", "bluetrum"] as const satisfies readonly Demo[];
/** Phones, the smallest last: it is the one to start the next page on. */
const WIDTHS = [390, 360, 320];

/** Pages to read without earbuds. */
const PAGES = [
  "",
  "section=connect",
  "tab=eq",
  "tab=firmware",
  "tab=help",
  "tab=help&section=problems",
  "tab=help&section=which",
  "tab=help&section=iphone&for=max-v3-tb",
];

/** Collects the broken words of every page it is shown, each once. `lang` is the language it must be in. */
function reader(page: Page, lang: string) {
  const found = new Map<string, string>();
  const look = async (name: string) => {
    for (const width of WIDTHS) {
      await page.setViewportSize({ width, height: 740 });
      // Studio starts in English when the texts are late, and there it would find nothing.
      await page.waitForFunction((want) => document.documentElement.lang === want, lang, { timeout: 20_000 });
      await atRest(page);
      for (const words of await brokenWords(page)) if (!found.has(words)) found.set(words, `${name}, ${width} px`);
    }
  };
  return { look, found: () => Object.fromEntries(found) };
}

// A new language is in here by itself. Each test has its own browser window, so they run side by side.
describe.concurrent.each(LOCALE_IDS)("no word breaks without a hyphen on a phone in %s", (id) => {
  const phone = { width: WIDTHS.at(-1), height: 740, touch: true, locale: localeInfo(id).htmlLang };

  it("without earbuds", { timeout: 120_000 }, async () => {
    const { page, close } = await openStudio(phone);
    const { look, found } = reader(page, phone.locale);
    for (const link of PAGES) {
      await page.goto(new URL(`?${link}`, page.url()).href, { waitUntil: "load" });
      await page.locator("main h1, main h2").first().waitFor();
      await page.evaluate(() => document.querySelectorAll("main details").forEach((d) => d.setAttribute("open", "")));
      await look(link || "start");
    }
    expect(found()).toEqual({});
    await close();
  });

  it.each(DEMOS)("with %s earbuds", { timeout: 120_000 }, async (demo) => {
    const { page, close } = await openStudio({ ...phone, demo });
    const { look, found } = reader(page, phone.locale);
    const tab = (at: number) => page.locator(".mobile-tabbar button").nth(at).click();
    await page.locator("main .stage").waitFor();
    await look("home");
    await tab(1);
    await page.locator("main [role=search]").waitFor();
    await look("controls");
    await eachControlsPage(page, (name) => look(`controls/${name}`));

    await tab(2);
    // The chosen sound has a tick next to its name, and less room for it.
    const styles = page.locator("main [role=radiogroup] [role=radio]");
    await styles.first().waitFor();
    for (let i = 0; i < (await styles.count()); i++) {
      if (await styles.nth(i).isVisible()) await styles.nth(i).click();
      await look("sound");
    }
    for (const [at, name] of [[3, "firmware"], [4, "device"]] as const) {
      await tab(at);
      await page.locator("main").getByRole("heading").first().waitFor();
      await look(name);
    }
    expect(found()).toEqual({});
    await close();
  });
});
