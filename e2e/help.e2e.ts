import type { Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { SUPPORTED_MODELS } from "../src/lib/models";
import { openStudio, startBrowser, stopBrowser, type Demo } from "./harness";

beforeAll(startBrowser);
afterAll(stopBrowser);

const PHONE = { width: 390, height: 844, touch: true };

const IPHONE =
  "Mozilla/5.0 (iPhone; CPU iPhone OS 26_1 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/26.1 Mobile/15E148 Safari/604.1";

const query = (page: Page) => new URL(page.url()).searchParams;
const place = (page: Page) => [query(page).get("tab"), query(page).get("section")].filter(Boolean).join("/");
const hint = (page: Page) => page.getByTestId("goal-hint");
const answer = (page: Page) => page.locator("[data-verdict]");

/** Text that is wider than its box or runs out of the window. */
const cutOff = (page: Page) =>
  page.evaluate(() => {
    const width = document.documentElement.clientWidth;
    const found = document.documentElement.scrollWidth > width ? ["the page scrolls sideways"] : [];
    for (const el of document.querySelectorAll<HTMLElement>("main *")) {
      const text = [...el.childNodes].some((n) => n.nodeType === Node.TEXT_NODE && n.textContent?.trim());
      if (!text || !el.checkVisibility()) continue;
      const { left, right } = el.getBoundingClientRect();
      const clipped = el.scrollWidth > el.clientWidth + 1 && getComputedStyle(el).overflowX !== "visible";
      if (clipped || left < -1 || right > width + 1) found.push(el.textContent!.trim().slice(0, 60));
    }
    return found;
  });

const GOALS: Array<{ goal: string; tile: RegExp; page?: string; landing: string; hint: RegExp | null }> = [
  { goal: "pair", tile: /won’t pair with them/, page: "help/iphone", landing: "help/iphone", hint: null },
  { goal: "sound", tile: /Better sound/, landing: "eq", hint: /ready-made sound/ },
  { goal: "taps", tile: /Change what taps do/, landing: "controls/touch", hint: /Choose a press/ },
  { goal: "update", tile: /Update them/, landing: "firmware", hint: /fits your pair/ },
  { goal: "broken", tile: /Something is wrong/, page: "help/problems", landing: "identity/check", hint: /Start with the check/ },
];

describe("goals", () => {
  it.each(GOALS)("$goal: from the tile to the right section", async ({ goal, tile, page: ownPage, landing, hint: line }) => {
    const start = await openStudio(PHONE);
    await start.page.getByRole("button", { name: tile }).tap();
    await expect.poll(() => query(start.page).get("goal")).toBe(goal);
    if (ownPage) {
      await expect.poll(() => place(start.page)).toBe(ownPage);
    } else {
      // The Connect button is what they need now, so it has to be on the screen.
      await expect.poll(() => start.page.locator(".studio-actions .btn").first().evaluate((el) => {
        const { top, bottom } = el.getBoundingClientRect();
        return top >= 0 && bottom <= window.innerHeight;
      })).toBe(true);
    }
    expect(start.errors).toEqual([]);
    await start.close();

    // Earbuds connect while the goal waits, here through the link the address turned into.
    const { page, errors, close } = await openStudio({ ...PHONE, demo: "tb", query: `goal=${goal}` });
    await expect.poll(() => place(page)).toBe(landing);
    expect(query(page).has("goal")).toBe(false);
    if (line) expect(await hint(page).innerText()).toMatch(line);
    else expect(await hint(page).count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });

  it("drops the hint with the section and doesn't bring it back", async () => {
    const { page, close } = await openStudio({ demo: "tb", query: "goal=sound" });
    await hint(page).waitFor();
    await page.getByRole("tab").filter({ hasText: "Firmware" }).first().click();
    await expect.poll(() => hint(page).count()).toBe(0);
    await page.goBack();
    await expect.poll(() => place(page)).toBe("eq");
    expect(await hint(page).count()).toBe(0);
    await close();
  });

  it.each<[Demo, string, string, RegExp]>([
    ["bluetrum", "goal=taps", "controls", /Studio can’t change/],
    ["hr", "goal=sound", "eq", /built into your earbuds/],
  ])("%s with %s: says what isn't possible", async (demo, link, landing, line) => {
    const { page, close } = await openStudio({ demo, query: link });
    await expect.poll(() => place(page)).toBe(landing);
    expect(await hint(page).innerText()).toMatch(line);
    await close();
  });

  it("brings the keyboard along to the Connect button", async () => {
    const { page, close } = await openStudio();
    await page.getByRole("button", { name: /Change what taps do/ }).focus();
    await page.keyboard.press("Enter");
    const note = page.getByTestId("goal-note");
    await expect.poll(() => note.evaluate((el) => el === document.activeElement)).toBe(true);
    await page.keyboard.press("Tab");
    expect(await page.evaluate(() => document.activeElement?.getAttribute("aria-label"))).toBe("Dismiss");
    await page.keyboard.press("Tab");
    expect(await page.evaluate(() => document.activeElement?.textContent)).toBe("Connect earbuds");
    await close();
  });

  it("tells people on an iPhone what they need a computer for", async () => {
    const { page, close } = await openStudio(PHONE);
    await page.addInitScript((agent) => Object.defineProperty(navigator, "userAgent", { get: () => agent }), IPHONE);
    const go = (link: string) => page.goto(new URL(`?${link}`, page.url()).href, { waitUntil: "load" });
    const send = page.getByRole("button", { name: "Send this page to my computer" });
    await go("goal=update");
    await page.getByTestId("goal-note").getByText(/can’t update earbuds/).waitFor();
    for (const link of ["goal=pair", "tab=help&section=iphone&for=152.6.23.41", "tab=help&section=iphone&for=max-v3-tb"]) {
      await go(link);
      await send.waitFor();
      expect(await page.getByRole("button", { name: /Connect/ }).count(), link).toBe(0);
    }
    await close();
  });

  it("opens a goal's page from a link, and forgets the goal when somebody goes elsewhere", async () => {
    const { page, close } = await openStudio({ query: "goal=broken" });
    await expect.poll(() => place(page)).toBe("help/problems");
    await page.getByRole("tab").filter({ hasText: "Sound" }).first().click();
    await expect.poll(() => query(page).has("goal")).toBe(false);
    await close();
  });
});

describe("iOS 26 and 27", () => {
  it("answers for every model in the catalog", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, tab: "help/iphone" });
    expect(await answer(page).count()).toBe(0);
    for (const model of SUPPORTED_MODELS) {
      await page.locator("main button").filter({ hasText: model.name }).tap();
      await expect.poll(() => answer(page).innerText(), { message: model.name }).toContain(model.name);
      const asks = model.category === "max" || model.chipset === "airoha-hr";
      expect(await answer(page).getAttribute("data-verdict"), model.name).toBe(asks ? "depends" : "fine");
      expect(await answer(page).innerText(), model.name).toMatch(/Last checked on \w+ \d+, 20\d\d/);
    }
    expect(errors).toEqual([]);
    await close();
  });

  it("leads from a Max to its exact number, and the link shows somebody else the same answer", async () => {
    const { page, close } = await openStudio({ ...PHONE, tab: "help/iphone" });
    await page.locator("main button").filter({ hasText: "AirPods Max" }).tap();
    await page.getByRole("button", { name: "152.6.22.31", exact: true }).tap();
    await expect.poll(() => answer(page).getAttribute("data-verdict")).toBe("test");
    // A tester build never reads like a finished one.
    expect(await answer(page).innerText()).toMatch(/test build, not a finished fix[\s\S]*Experimental/i);
    const shared = page.url().split("?")[1];
    await close();

    const other = await openStudio({ query: shared });
    expect(await answer(other.page).getAttribute("data-verdict")).toBe("test");
    expect(await other.page.getByLabel("Firmware number").inputValue()).toBe("152.6.22.31");
    await other.close();
  });

  it.each([
    ["152.6.23.41", "fix"],
    ["152.6.23.45", "maker"],
    ["152.6.230.5", "included"],
    ["152.6.22.33", "none"],
    ["31.6.305.162", "none"],
    ["A5G_BY_G23_M05_ST_007_20260122_R", "fix"],
  ])("%s: %s", async (number, verdict) => {
    const { page, close } = await openStudio({ tab: "help/iphone" });
    await page.getByLabel("Firmware number").fill(number);
    await expect.poll(() => answer(page).getAttribute("data-verdict")).toBe(verdict);
    await close();
  });

  it("answers about the connected pair first", async () => {
    const { page, close } = await openStudio({ demo: "tb", query: "goal=pair" });
    await expect.poll(() => answer(page).innerText()).toMatch(/Connected now[\s\S]*310\.1\.865/);
    await close();
  });
});

describe("Which AirReps do I have?", () => {
  it("names model and maker for the numbers owners paste", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, tab: "help/which" });
    const field = page.getByLabel("Firmware number");
    const main = page.locator("main");
    const numbers: Array<[string, string, string]> = [
      ["V310.1.865.10", "AirPods Pro 3 V7 TB", "TigerBuilder"],
      ["310.1.865.10.ULTRA.v1.7.0", "AirPods Pro 3 V7 TB", "TigerBuilder"],
      ["310.1.705.59", "AirPods Pro 2 V5.3 TB", "TigerBuilder"],
      ["31.6.505.190", "AirPods Pro 2 V5.2 TB", "TigerBuilder"],
      ["31.6.62.17", "AirPods 4 V3 / V2 TB", "TigerBuilder"],
      ["31.6.82.8", "AirPods Pro 3 V6 TB", "TigerBuilder"],
      ["152.6.23.50", "AirPods Max V3 / V2 TB", "TigerBuilder"],
      ["45.153", "AirPods 3 V1E TB", "TigerBuilder"],
      ["A5G_BY_G23_M05_ST_007_20260122_L", "AirPods Pro 2 V5.3 / V5.2 HR", "HR"],
      ["2312191611", "AirPods Pro 2 V5.4 / V5.3 Huilian", "Huilian"],
    ];
    for (const [number, model, maker] of numbers) {
      await field.fill("");
      await field.fill(number);
      await expect.poll(() => main.innerText(), { message: number }).toContain(model);
      expect(await main.innerText(), number).toContain(`Made by ${maker}`);
    }
    expect(errors).toEqual([]);
    await close();
  });

  it("says so when it is the number of the imitated AirPods, or none at all", async () => {
    const { page, close } = await openStudio({ tab: "help/which" });
    const field = page.getByLabel("Firmware number");
    await field.fill("8B40");
    await expect.poll(() => page.getByRole("status").allInnerTexts()).toContainEqual(expect.stringMatching(/imitates/));
    await field.fill("hello there");
    await expect.poll(() => page.getByRole("status").allInnerTexts()).toContainEqual(expect.stringMatching(/doesn’t know/));
    await close();
  });

  it("takes the number along to the iPhone answer and back", async () => {
    const { page, close } = await openStudio({ tab: "help/which" });
    await page.getByLabel("Firmware number").fill("152.6.23.41");
    await page.getByRole("button", { name: /Pairing with iOS/ }).click();
    await expect.poll(() => answer(page).getAttribute("data-verdict")).toBe("fix");
    await page.goBack();
    await expect.poll(() => place(page)).toBe("help/which");
    expect(await page.getByLabel("Firmware number").inputValue()).toBe("152.6.23.41");
    await page.getByRole("tab").filter({ hasText: "Home" }).first().click();
    await expect.poll(() => page.url()).not.toContain("for=");
    await close();
  });
});

describe("questions", () => {
  it("has ten, and a link opens one of them", async () => {
    const { page, close } = await openStudio({ ...PHONE, tab: "help/app" });
    const entries = page.locator("main details");
    await expect.poll(() => entries.count()).toBe(10);
    const linked = page.locator("#q-app");
    expect(await linked.evaluate((el) => (el as HTMLDetailsElement).open)).toBe(true);
    expect(await entries.evaluateAll((all) => all.filter((el) => (el as HTMLDetailsElement).open).length)).toBe(1);
    await expect.poll(() => linked.evaluate((el) => el.getBoundingClientRect().top < window.innerHeight)).toBe(true);
    await close();
  });

  it("works with the keyboard alone", async () => {
    const { page, close } = await openStudio({ tab: "help" });
    await page.locator("#q-app summary").focus();
    await page.keyboard.press("Enter");
    await page.keyboard.press("Tab");
    await page.keyboard.press("Enter");
    await expect.poll(() => place(page)).toBe("help/which");
    await close();
  });
});

describe("an answer that leads to a setting", () => {
  const CASE = { summary: "#q-case-sounds summary", button: "Open Controls", place: "controls/wear" };

  it("waits on the start page until earbuds are connected", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, tab: "help" });
    await page.locator(CASE.summary).tap();
    await page.getByRole("button", { name: CASE.button }).tap();
    await expect.poll(() => place(page)).toBe("");
    expect(await page.getByTestId("goal-note").innerText()).toMatch(/takes you to the right place/);
    // Going elsewhere means the owner changed their mind.
    await page.getByRole("button", { name: "Browse firmware" }).tap();
    await page.getByRole("navigation").getByRole("button", { name: "Home" }).tap();
    await expect.poll(() => page.getByTestId("goal-note").count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });

  it("opens it right away with earbuds connected", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "help" });
    await page.locator(CASE.summary).click();
    await page.getByRole("button", { name: CASE.button }).click();
    await expect.poll(() => place(page)).toBe(CASE.place);
    await close();
  });

  it("starts the guided check from Something is wrong", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "help/problems" });
    await page.getByRole("button", { name: "Start the check" }).first().click();
    await expect.poll(() => place(page)).toBe("identity/check");
    await close();
  });
});

describe("layout", () => {
  const PAGES = [
    "",
    "goal=sound",
    "tab=help",
    "tab=help&section=problems",
    "tab=help&section=which&for=A5G_BY_G23_M05_ST_007",
    "tab=help&section=iphone&for=152.6.23.41",
    "tab=help&section=iphone&for=max-v3-tb",
    "tab=help&section=iphone&for=pro2-v53-hr",
  ];
  it.each([
    [320, "en-US", "ltr"],
    [390, "en-US", "ltr"],
    [1440, "en-US", "ltr"],
    [320, "zh-CN", "ltr"],
    [390, "en-US", "rtl"],
  ])("cuts off nothing at %i (%s, %s)", async (width, locale, dir) => {
    const { page, errors, close } = await openStudio({ width, height: 844, touch: width < 700, locale });
    for (const link of PAGES) {
      await page.goto(new URL(`?${link}`, page.url()).href, { waitUntil: "load" });
      await page.evaluate((d) => void (document.documentElement.dir = d), dir);
      await page.locator("main h1, main h2").first().waitFor();
      await page.evaluate(() => document.querySelectorAll("main details").forEach((d) => d.setAttribute("open", "")));
      // Pages slide in, so the first look can be too early.
      await expect.poll(() => cutOff(page), { message: `${link} at ${width}` }).toEqual([]);
    }
    expect(errors).toEqual([]);
    await close();
  }, 120_000);
});
