import type { Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { openStudio, startBrowser, stopBrowser, type Demo, type OpenOptions } from "./harness";

beforeAll(startBrowser);
afterAll(stopBrowser);

/** Demo earbuds take their time, and a busy computer takes more. */
const TIMEOUT = 120_000;

const PHONE = { width: 390, height: 844, touch: true };
const COMPUTER = { width: 1440, height: 900 };
/** Words of the protocols, which only show with "technical names" on. */
const PROTOCOL = /0x[0-9A-F]{2,}|NVKEY|AT\+|RACE|[Ss]ettings? \d/;

/** Without motion, so that a page is not measured while it slides in. */
async function open(options: OpenOptions) {
  const studio = await openStudio({ ...options, tab: "firmware" });
  await studio.page.emulateMedia({ reducedMotion: "reduce" });
  return studio;
}

const layer = (page: Page, phase?: string) => page.locator(phase ? `[data-update="${phase}"]` : "[data-update]");
const button = (page: Page, name: string | RegExp) => page.getByRole("button", { name, exact: typeof name === "string" });

async function expectPlainScreen(page: Page) {
  const seen = await page.evaluate(() => {
    const root = document.querySelector("[data-update]") ?? document.querySelector("main")!;
    const wide = [...root.querySelectorAll("*")].filter((e) => {
      const box = e.getBoundingClientRect();
      return box.width > 1 && box.right > innerWidth + 1;
    });
    return { text: (root as HTMLElement).innerText, height: root.scrollHeight, wide: wide.map((e) => e.outerHTML.slice(0, 120)) };
  });
  expect(seen.text).not.toMatch(PROTOCOL);
  expect(seen.wide).toEqual([]);
  expect(seen.height).toBeLessThanOrEqual(1700);
}

/** Notes warnings, and any moment without the update on screen, until the receipt is closed. */
async function watchUpdate(page: Page) {
  await page.evaluate(() => {
    const seen: string[] = [];
    Object.assign(window, { seen });
    const look = () => {
      const toast = document.querySelector(".fixed[aria-live] .text-warn, .fixed[aria-live] .text-bad");
      if (toast) seen.push(`toast: ${toast.parentElement?.textContent}`);
      if (!document.querySelector("[data-update]")) seen.push("the update left the screen");
    };
    new MutationObserver(look).observe(document.body, { childList: true, subtree: true });
  });
}
const noticed = (page: Page) => page.evaluate(() => (window as unknown as { seen: string[] }).seen);

/** From the page of a section to the checks, with the small file made for the demo. */
async function openDemoFile(page: Page) {
  await button(page, /Use my own file/).click();
  // The next button is at the same spot, and Studio ignores the second tap of a double tap.
  await page.waitForTimeout(500);
  await button(page, "Use a demo file").click();
  await page.getByRole("heading", { level: 1, name: /^Install / }).waitFor();
}

async function install(page: Page) {
  const start = button(page, "Install now");
  expect(await start.isDisabled()).toBe(true);
  for (const box of await page.locator("main input[type=checkbox]").all()) await box.check();
  await start.click();
  await layer(page).waitFor();
}

const written = (page: Page, percent: number) =>
  expect
    .poll(async () => Number(await page.getByRole("progressbar").getAttribute("aria-valuenow")), { timeout: 30_000 })
    .toBeGreaterThan(percent);

async function reconnect(page: Page) {
  await layer(page, "restarting").waitFor({ timeout: 40_000 });
  await expectPlainScreen(page);
  await button(page, "Connect again").click();
  await layer(page, "back").waitFor();
}

describe("firmware update", () => {
  it.each([
    ["a phone", PHONE],
    ["a computer", COMPUTER],
  ])("goes from the status page to the receipt on %s", async (_, view) => {
    const { page, errors, close } = await open({ demo: "tb", ...view });
    await button(page, "Get this update").waitFor();
    await expectPlainScreen(page);
    await openDemoFile(page);
    await page.getByText("4 checks passed").waitFor();
    await expectPlainScreen(page);

    await install(page);
    await watchUpdate(page);
    await written(page, 20);
    expect(await page.title()).toMatch(/^\d+% · Installing 865\.10/);
    expect(await layer(page).evaluate((el) => el.contains(document.activeElement))).toBe(true);
    await expectPlainScreen(page);
    // Neither Back nor Escape gets out of it while firmware is written.
    await page.goBack().catch(() => {});
    await page.keyboard.press("Escape");
    expect(await layer(page, "writing").isVisible()).toBe(true);

    await reconnect(page);
    expect(await page.title()).not.toMatch(/%/);
    await page.getByRole("heading", { name: "Update finished" }).waitFor();
    await expectPlainScreen(page);
    expect(await noticed(page)).toEqual([]);
    await button(page, "Done").click();
    await button(page, "Get this update").waitFor();
    expect(await layer(page).count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  }, TIMEOUT);

  it("stops the recommended update on request and goes on from there", async () => {
    const { page, errors, close } = await open({ demo: "tb", ...PHONE });
    await button(page, "Get this update").click();
    await page.getByRole("heading", { name: "Install ULTRA 1.7.0" }).waitFor();
    await install(page);
    await page.getByRole("heading", { name: "Installing ULTRA 1.7.0" }).waitFor();
    await written(page, 8);
    await button(page, "Stop the update").click();
    await layer(page, "failed").waitFor();
    await page.getByRole("heading", { name: "You stopped the update" }).waitFor();
    expect(await page.locator("[data-aftermath=old-version-runs]").isVisible()).toBe(true);
    await expectPlainScreen(page);
    // Put aside it waits on the status page, and leads back to the same file.
    await button(page, "Close").click();
    await button(page, "Continue").click();
    await layer(page, "failed").getByRole("button", { name: /^(Continue|Try again)$/ }).click();
    await page.getByRole("heading", { name: "Install ULTRA 1.7.0" }).waitFor();
    expect(errors).toEqual([]);
    await close();
  }, TIMEOUT);

  it.each<[Demo, OpenOptions]>([
    ["hr", PHONE],
    ["bluetrum", COMPUTER],
  ])("does the same on %s earbuds", async (demo, view) => {
    const { page, errors, close } = await open({ demo, ...view });
    await openDemoFile(page);
    if (demo === "hr") await button(page, "Open the connection").click();
    else await button(page, "Check my earbuds").click();
    await page.getByText(/^\d checks passed$/).waitFor();
    await expectPlainScreen(page);
    await install(page);
    await watchUpdate(page);
    await expectPlainScreen(page);
    await reconnect(page);
    // The demo earbuds report the same version as before, so nothing more is claimed.
    await page.getByRole("heading", { name: "Your earbuds are back" }).waitFor();
    expect(await noticed(page)).toEqual([]);
    expect(errors).toEqual([]);
    await close();
  }, TIMEOUT);

  it("asks before it stops a Huilian update, which has no second copy", async () => {
    const { page, errors, close } = await open({ demo: "huilian", ...PHONE });
    await openDemoFile(page);
    await install(page);
    await written(page, 6);
    await button(page, "Stop the update").click();
    await button(page, "Keep going").click();
    expect(await layer(page, "writing").isVisible()).toBe(true);
    await button(page, "Stop the update").click();
    await button(page, "Stop anyway").click();
    await layer(page, "failed").waitFor();
    expect(await page.locator("[data-aftermath=partly-written]").isVisible()).toBe(true);
    await button(page, "Close").click();
    await button(page, "Dismiss").first().click();
    // Remembered beyond the page: this earbud has to be finished.
    await page.reload();
    await page.locator("[data-half-done=cut-off]").waitFor({ timeout: 20_000 });
    expect(errors).toEqual([]);
    await close();
  }, TIMEOUT);

  it("shows an update of the maker that would erase the sounds, but does not fetch it", async () => {
    const { page, errors, close } = await open({ demo: "tb", ...PHONE });
    const side = (role: string) => ({ role, filename: `${role}.bin`, proxyPath: `/${role}.bin` });
    await page.route("**/flycc/check?*", (route) =>
      route.fulfill({
        headers: { "access-control-allow-origin": "*" },
        json: {
          ok: true,
          project: "S865",
          latestVersion: "V310.1.865.11",
          isUpdateAvailable: true,
          mode: "dual-lr",
          files: [side("left"), side("right"), side("filesystem")],
        },
      }),
    );
    await button(page, /Check the maker’s server/).click();
    await button(page, "Check for updates").click();
    await page.getByText(/An update erases the chimes/).waitFor();
    expect(await page.getByText("865.11", { exact: true }).isVisible()).toBe(true);
    expect(await button(page, "Get this version").count()).toBe(0);
    await expectPlainScreen(page);
    expect(errors).toEqual([]);
    await close();
  }, TIMEOUT);

  it("asks for the model before it shows versions, without earbuds", async () => {
    const { page, close } = await open(PHONE);
    await page.getByRole("heading", { name: "Which earbuds do you have?" }).waitFor();
    await expectPlainScreen(page);
    await button(page, "AirPods Pro 3 V7 TB").click();
    await page.getByRole("heading", { name: "AirPods Pro 3 V7 TB" }).waitFor();
    expect(await button(page, "Choose").count()).toBe(0);
    await page.goBack();
    await page.getByRole("heading", { name: "Which earbuds do you have?" }).waitFor();
    await close();
  }, TIMEOUT);
});
