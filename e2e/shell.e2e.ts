import type { Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { connected, openStudio, startBrowser, stopBrowser, swipe } from "./harness";

/** What in the header lies on top of something else, sticks out of it or breaks into a second line. */
const headerProblems = (page: Page) =>
  page.evaluate(() => {
    const row = document.querySelector("header")!.firstElementChild!;
    const parts = Array.from(row.querySelectorAll("button, h1, div > .truncate, .device-pill > *"))
      .filter((el) => el.checkVisibility() && el.getBoundingClientRect().width > 0)
      .map((el) => {
        const words = document.createRange();
        words.selectNodeContents(el);
        const box = el.getBoundingClientRect();
        // Words that a "…" cuts short end at their box.
        const right = el.closest(".truncate") || el.querySelector(".truncate") ? box.right : Math.max(box.right, words.getBoundingClientRect().right);
        return { el, left: box.left, right, top: box.top, bottom: Math.max(box.bottom, words.getBoundingClientRect().bottom) };
      });
    const found = parts
      .filter((a) => a.right > innerWidth || a.bottom > row.getBoundingClientRect().bottom)
      .map((a) => `"${a.el.textContent}" sticks out`);
    for (const a of parts) {
      for (const b of parts) {
        if (a === b || a.el.contains(b.el) || b.el.contains(a.el)) continue;
        if (a.left < b.right - 1 && b.left < a.right - 1 && a.top < b.bottom - 1 && b.top < a.bottom - 1) {
          found.push(`"${a.el.textContent}" lies on "${b.el.textContent}"`);
        }
      }
    }
    return found;
  });

/** About as long as it gets. */
const RUSSIAN = {
  Home: "Главная", Controls: "Управление", Sound: "Звук", Firmware: "Прошивка", Device: "Устройство",
  "Report a problem": "Сообщить о проблеме", Demo: "Демо",
};

/** Puts other words into the header, as a long name or another language would. */
const sayInHeader = (page: Page, words: Record<string, string>) =>
  page.evaluate((words) => {
    const walk = document.createTreeWalker(document.querySelector("header")!, NodeFilter.SHOW_TEXT);
    while (walk.nextNode()) {
      const other = words[walk.currentNode.textContent!];
      if (other) walk.currentNode.textContent = other;
    }
  }, words);

beforeAll(startBrowser);
afterAll(stopBrowser);

describe("shell", () => {
  it("walks Back through sections and keeps the earbuds connected", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb" });
    const sections = page.getByRole("tab");
    await sections.filter({ hasText: "Controls" }).first().click();
    await sections.filter({ hasText: "Firmware" }).first().click();
    expect(page.url()).toContain("tab=firmware");
    await page.goBack();
    expect(page.url()).toContain("tab=controls");
    await page.goBack();
    expect(page.url()).not.toContain("tab=");
    expect(await connected(page).isVisible()).toBe(true);
    expect(errors).toEqual([]);
    await close();
  });

  it("changes the language in a row of the menu like the others, and the title of the page with it", async () => {
    const { page, close } = await openStudio({ width: 320, height: 640, touch: true, locale: "zh-CN" });
    await expect.poll(() => page.title()).toMatch(/耳机/);
    await page.locator("header [aria-haspopup]").last().tap();
    const language = page.locator(".menu select");
    for (const [id, title] of [["en", /^AirReps Studio: Firmware/], ["zh", /耳机/]] as const) {
      await language.selectOption(id);
      await expect.poll(() => page.title()).toMatch(title);
      // The words may still be on their way, or the font.
      const heights = () =>
        page.locator(".menu .menu-item").evaluateAll((all) => [...new Set(all.map((el) => Math.round(el.getBoundingClientRect().height)))]);
      await expect.poll(heights).toHaveLength(1);
    }
    await close();
  });

  it("closes an open dialog with Back instead of changing the section", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await page.getByRole("button", { name: /Share or load a sound/ }).click();
    const dialog = page.getByRole("dialog");
    await dialog.locator("textarea").click();
    // Typing lands in the dialog, also after unrelated updates of the page behind it.
    await page.keyboard.type("Preamp: -3 dB", { delay: 40 });
    expect(await dialog.locator("textarea").inputValue()).toBe("Preamp: -3 dB");
    for (let i = 0; i < 12; i++) await page.keyboard.press("Tab");
    expect(await dialog.evaluate((el) => el.contains(document.activeElement))).toBe(true);
    await page.goBack().catch(() => {});
    await expect.poll(() => dialog.count()).toBe(0);
    expect(page.url()).toContain("tab=eq");
    await close();
  });

  it("lets a phone scroll across a slider without changing the setting", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/touch", width: 390, height: 844, touch: true });
    const slider = page.locator("input[type=range]").first();
    await slider.scrollIntoViewIfNeeded();
    const before = await slider.inputValue();
    const box = (await slider.boundingBox())!;
    await swipe(page, { x: box.x + box.width * 0.3, y: box.y + box.height / 2 }, 0, -180);
    await page.waitForTimeout(700);
    expect(await slider.inputValue()).toBe(before);
    await close();
  });

  it("keeps the keyboard focus on a setting while it is being written", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls" });
    const toggle = page.getByRole("switch").first();
    await toggle.focus();
    await page.keyboard.press("Space");
    await page.waitForTimeout(300);
    expect(await toggle.evaluate((el) => el === document.activeElement)).toBe(true);
    await close();
  });

  it("keeps name, battery and menu in the header apart, however long the words are", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls" });
    const inEveryWidth = async (words: string) => {
      for (const width of [320, 360, 390, 768, 1024, 1200, 1280, 1440]) {
        await page.setViewportSize({ width, height: 800 });
        expect(await headerProblems(page), `${words} at ${width} px`).toEqual([]);
        const battery = await page
          .locator("header [translate=no]")
          .filter({ hasText: "84", visible: true })
          .evaluateAll((all) => all.map((el) => ({ high: el.clientHeight, cut: el.scrollWidth > el.clientWidth + 1 })));
        // In full on one line, or not at all where a long name needs the room.
        for (const { high, cut } of battery) expect({ words, width, twoLines: high > 24, cut }).toEqual({ words, width, twoLines: false, cut: false });
        if (words === "English") expect(battery, `battery at ${width} px`).toHaveLength(1);
      }
    };
    await inEveryWidth("English");
    await sayInHeader(page, RUSSIAN);
    await inEveryWidth("Russian");
    const latin = "Wmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm";
    await sayInHeader(page, { "AirPods Pro 3": latin });
    await inEveryWidth("a long name");
    await sayInHeader(page, { [latin]: "我的耳机名字非常长一共有三十二个汉字用来测试标题栏会不会溢出来喔" });
    await inEveryWidth("a long Chinese name");
    await close();

    const without = await openStudio({ tab: "eq" });
    await sayInHeader(without.page, RUSSIAN);
    for (const width of [320, 1024, 1200, 1280]) {
      await without.page.setViewportSize({ width, height: 800 });
      expect(await headerProblems(without.page), `without earbuds at ${width} px`).toEqual([]);
    }
    await without.close();
  });

  it("keeps a long name of its own inside the page", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "identity/name", width: 320, height: 700 });
    const name = "Wmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm";
    await page.locator("form input").fill(name);
    await page.locator("form button[type=submit]").click();
    const saved = page.getByRole("status").filter({ hasText: name });
    await saved.waitFor();
    expect(await saved.evaluate((el) => el.scrollWidth <= el.clientWidth)).toBe(true);
    await page.locator("main").getByRole("button", { name: "Back", exact: true }).click();
    const shown = page.getByText(name, { exact: true });
    await shown.waitFor();
    expect(await shown.evaluate((el) => el.scrollWidth <= el.clientWidth && el.getBoundingClientRect().left > 100)).toBe(true);
    await close();
  });
});
