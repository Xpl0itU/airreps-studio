import { afterAll, beforeAll, describe, expect, it } from "vitest";
import type { Page } from "playwright-core";
import { encodeSetup } from "../src/setups/code";
import { connected, openStudio, startBrowser, stopBrowser, type OpenOptions } from "./harness";

/** What the owner keeps in the browser: with Studio open twice, and where the browser keeps nothing. */
beforeAll(startBrowser);
afterAll(stopBrowser);

const sheet = (page: Page) => page.locator("[role=dialog][data-open=true]");
const moreFor = (page: Page) =>
  page.getByRole("button", { name: /^More for/ }).evaluateAll((all) => all.map((el) => el.getAttribute("aria-label")!.replace("More for ", "")));
const toast = (page: Page, text: string) => page.locator(".toasts").getByText(text).waitFor();

/** Studio once more, in another tab of the same browser. */
async function anotherTab(page: Page, query: string): Promise<Page> {
  const other = await page.context().newPage();
  await other.goto(`${new URL(page.url()).origin}/?${query}`, { waitUntil: "load" });
  return other;
}

/** Makes a curve of one's own and keeps it. */
async function keepCurve(page: Page, slider: string): Promise<void> {
  await page.getByRole("slider", { name: slider }).focus();
  await page.keyboard.press("ArrowRight");
  await page.getByRole("button", { name: "Keep in My sounds" }).click();
}

/** As when the storage is full: what is there stays, and nothing more goes in. */
const full: OpenOptions["init"] = (context) =>
  context.addInitScript(() => {
    Storage.prototype.setItem = () => {
      throw new DOMException("The quota has been exceeded.", "QuotaExceededError");
    };
  });

describe("Studio open in two tabs", () => {
  it("shows a sound kept in the other tab, and both tabs keep theirs", async () => {
    const { page, errors, close } = await openStudio({ tab: "eq" });
    await keepCurve(page, "Voices");
    await page.getByRole("button", { name: /^My sounds/ }).click();
    expect(await moreFor(page)).toEqual(["My Balanced"]);

    const other = await anotherTab(page, "tab=eq");
    await keepCurve(other, "Bass");
    await expect.poll(() => moreFor(page)).toEqual(["My Balanced 2", "My Balanced"]);

    // The first tab changes its list once more, and nothing of the other one is lost.
    await page.getByRole("button", { name: "More for My Balanced", exact: true }).click();
    await page.getByRole("menuitem", { name: "Duplicate" }).click();
    await expect.poll(() => moreFor(page)).toHaveLength(3);
    await other.reload({ waitUntil: "load" });
    await other.getByRole("button", { name: /^My sounds/ }).click();
    expect(await moreFor(other)).toEqual(await moreFor(page));
    expect(errors).toEqual([]);
    await close();
  });

  it("keeps the setup of a link next to those of the first tab", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/setups" });
    const save = async () => {
      await page.getByRole("button", { name: "Save my settings" }).click();
      await page.getByRole("dialog").getByRole("button", { name: "Save setup" }).click();
    };
    await save();
    await expect.poll(() => moreFor(page)).toEqual(["My usual setup"]);
    const other = await anotherTab(page, `demo=tb#setup=${encodeSetup({ name: "From a friend", values: { siri: [true] } })}`);
    await connected(other).waitFor({ timeout: 20_000 });
    await sheet(other).getByRole("button", { name: "Keep in My setups" }).click();
    await expect.poll(() => moreFor(page)).toEqual(["From a friend", "My usual setup"]);
    await save();
    const all = ["My usual setup 2", "From a friend", "My usual setup"];
    await expect.poll(() => moreFor(page)).toEqual(all);
    await page.reload({ waitUntil: "load" });
    await expect.poll(() => moreFor(page)).toEqual(all);

    // Open here and deleted there: no empty sheet stays behind.
    await page.locator("main").getByRole("button", { name: /^From a friend/ }).click();
    await sheet(page).getByText("From a friend").waitFor();
    await other.goto(`${new URL(page.url()).origin}/?demo=tb&tab=controls&section=setups`, { waitUntil: "load" });
    await other.getByRole("button", { name: "More for From a friend" }).click();
    await other.getByRole("menuitem", { name: "Delete" }).click();
    await sheet(page).waitFor({ state: "detached" });
    expect(await moreFor(page)).toEqual(["My usual setup 2", "My usual setup"]);
    await close();
  });
});

describe("a browser that stores nothing", () => {
  it("is not said to have kept a sound", async () => {
    const { page, close } = await openStudio({ tab: "eq", init: full });
    await keepCurve(page, "Voices");
    await toast(page, "Your browser did not save it");
    expect(await page.getByRole("button", { name: "Keep in My sounds" }).count()).toBe(1);
    await close();
  });

  it("changes nothing on the earbuds before the owner gives up the way back", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "controls/setups", width: 390, height: 844, init: full });
    await page.locator("main button.list-row").filter({ hasText: "Sleep" }).click();
    const box = sheet(page).getByRole("checkbox", { name: /^Save my settings first/ });
    const apply = sheet(page).getByRole("button", { name: "Apply" });
    await box.waitFor();
    await apply.click();
    const warning = sheet(page).getByRole("alert");
    await warning.getByText(/could not be saved, so nothing was changed/).waitFor();
    expect(await apply.isEnabled()).toBe(true);
    expect(await sheet(page).locator("li[data-state]").count()).toBe(0);

    await box.uncheck();
    expect(await warning.count()).toBe(0);
    await apply.click();
    await sheet(page).getByText("Your earbuds have the new settings").waitFor();
    expect(await sheet(page).getByText(/has your settings from before/).count()).toBe(0);
    await sheet(page).getByRole("button", { name: "Done" }).click();

    await page.getByRole("button", { name: "Save my settings" }).click();
    await page.getByRole("dialog").getByRole("button", { name: "Save setup" }).click();
    await toast(page, "Your browser did not save it");
    expect(await moreFor(page)).toEqual([]);
    expect(errors).toEqual([]);
    await close();
  });
});
