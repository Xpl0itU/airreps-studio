import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { connected, openStudio, startBrowser, stopBrowser, swipe } from "./harness";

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
});
