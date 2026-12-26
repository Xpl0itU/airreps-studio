import { afterAll, beforeAll, describe, expect, it } from "vitest";
import type { Page } from "playwright-core";
import { stableDeviceKeyFrom } from "../src/lib/deviceKey";
import { DemoTransport } from "../src/lib/demo/airoha";
import { HrDemoTransport } from "../src/lib/demo/hr";
import { createDefaultBands } from "../src/lib/peq";
import { emptyThresholds, tuningStorageKey, type StoredTuning } from "../src/lib/personalTuning";
import { encodeSetup } from "../src/setups/code";
import { fake, withBluetooth } from "./bluetooth";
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

/** What the page says about its curve. */
const state = (page: Page) => page.getByRole("region", { name: "Your curve" }).getByRole("status").first();
const says = (page: Page, text: string) => expect.poll(() => state(page).textContent()).toBe(text);

/**
 * Options for simulated earbuds that Studio takes for real ones, TigerBuilder ones if nothing else
 * is asked for. They run out here, so every tab of the browser is connected to the same pair.
 */
function realPair<T extends DemoTransport | HrDemoTransport = DemoTransport>(
  buds = new DemoTransport("865.10-ultra") as T,
) {
  let turn = Promise.resolve<number[][]>([]);
  const answer = (bytes: number[]) =>
    (turn = turn.then(async () => {
      const replies: number[][] = [];
      const quiet = buds.onData((reply) => replies.push([...reply]));
      await buds.write(Uint8Array.from(bytes));
      await expect.poll(() => replies.length, { interval: 5, timeout: 500 }).toBeGreaterThan(0).catch(() => {});
      quiet();
      return replies;
    }));
  const bluetooth = withBluetooth({ device: "windows", earbuds: "pair", wholePair: true });
  const options: OpenOptions = {
    ...bluetooth,
    init: async (context) => {
      await context.exposeFunction("pair", answer);
      await bluetooth.init(context);
    },
  };
  return { buds, options };
}

async function connect(page: Page): Promise<void> {
  await fake.set(page, { listMs: 0 });
  await page.getByRole("button", { name: /^Connect (earbuds|again)$/ }).first().click();
  // Reading a pair for the first time takes a while.
  await page.getByText(/^Connected to /).waitFor({ timeout: 40_000 });
}

/** A result of "Tune to my hearing" that was heard with this pair. */
function heardWith(buds: DemoTransport): Record<string, string> {
  const serial = new TextDecoder().decode(buds.nvkeys.get(0xfb01));
  const curve = createDefaultBands().map((_, i) => i / 2);
  const result: StoredTuning = { v: 1, measuredAt: 1, thresholds: emptyThresholds(), curve, enabled: true, amount: 1 };
  return { [tuningStorageKey(stableDeviceKeyFrom({ chipset: "yfy", isDemo: false, serial })!)]: JSON.stringify(result) };
}

async function renameSlot1(page: Page, from: string, to: string): Promise<void> {
  // At the keyboard: a click on the same spot right after a dialog closed counts as a double tap.
  await page.getByRole("button", { name: `More for ${from}` }).press("Enter");
  await page.getByRole("menuitem", { name: "Rename" }).press("Enter");
  await page.getByRole("textbox", { name: "Name" }).fill(to);
  await page.keyboard.press("Enter");
  await page.getByRole("button", { name: `Play slot 1: ${to}` }).waitFor();
}

describe("HR earbuds after an update that reset them", () => {
  it("get their name back from Home, or from the page of the name", async () => {
    const before = { btName: "Night pods", serial: "TESTCASE000A", serialLeft: "", serialRight: "", iconId: null, eqEnable: null };
    const { buds, options } = realPair(new HrDemoTransport());
    const record = { savedAt: Date.now() - 1000, deviceType: "03E_HR_V53_1_1", before };
    const { page, errors, close } = await openStudio({
      ...options,
      width: 390,
      height: 844,
      // Also what Studio knows from the last visit: it asks for this kind of earbuds first.
      storage: { "airreps.chipset": "hr", "airreps.hrOtaRecovery.v2": JSON.stringify([record]) },
    });
    await fake.set(page, { listMs: 0 });
    await page.getByRole("button", { name: /^Connect (earbuds|again)$/ }).first().click();
    // Nothing but the owner can tell that these are the ones.
    await page.locator("[data-same-pair]").getByText(/Night pods/).waitFor({ timeout: 40_000 });
    await page.getByRole("button", { name: "Yes, the same earbuds" }).click();
    const restore = page.getByRole("button", { name: "Restore your settings" });
    await restore.waitFor();
    await page.locator(".mobile-tabbar").getByText("Device", { exact: true }).click();
    await page.locator("#device-name").click();
    await restore.click();
    await page.locator("main").getByText("Night pods", { exact: true }).waitFor();
    expect(await restore.count()).toBe(0);
    expect(buds.state.ca).toBe("Night pods");
    expect(errors).toEqual([]);
    await close();
  }, 120_000);
});

describe("one pair in two tabs", () => {
  it("plays what the owner sends, and nothing because of a change in the other tab", async () => {
    const { buds, options } = realPair();
    const { page, errors, close } = await openStudio({ ...options, tab: "eq", storage: heardWith(buds) });
    await connect(page);
    const tryIt = async () => {
      await page.getByRole("button", { name: "Try on earbuds" }).click();
      await says(page, "Trying it out");
      return buds.livePeq;
    };
    const louderBass = async () => {
      await page.getByRole("slider", { name: "Bass" }).focus();
      await page.keyboard.press("ArrowRight");
    };
    await page.getByRole("button", { name: "Save to slot 1" }).click();
    await says(page, "On your earbuds");

    // A new name is no reason to stop: the next change still plays by itself.
    const other = await anotherTab(page, "tab=eq");
    await connect(other);
    await renameSlot1(other, "Balanced", "Gym");
    await page.getByRole("button", { name: "Play slot 1: Gym" }).waitFor();
    await louderBass();
    await expect.poll(() => buds.livePeq !== null).toBe(true);
    await says(page, "Trying it out");
    let playing = buds.livePeq;

    await other.getByRole("button", { name: /^Tune to my hearing/ }).click();
    const hearing = other.getByRole("switch", { name: "Use my result" });
    await hearing.click();
    await says(page, "Not on your earbuds");
    await louderBass();
    await says(page, "Not on your earbuds");
    expect(buds.livePeq === playing).toBe(true);

    // The same while another page is open in this tab.
    playing = await tryIt();
    const goTo = (section: string) => page.getByRole("tab").filter({ hasText: section }).first().click();
    await goTo("Home");
    await hearing.click();
    await goTo("Sound");
    await says(page, "Not on your earbuds");
    expect(buds.livePeq === playing).toBe(true);

    // And when the other tab plays one of the maker's sounds, which the curve is added to.
    await tryIt();
    await other.keyboard.press("Escape");
    await other.getByRole("button", { name: "Built-in 3" }).click();
    await says(page, "Not on your earbuds");
    expect(buds.livePeq === null).toBe(true);
    expect(errors).toEqual([]);
    await close();
  }, 120_000);
});

describe("a browser that stores nothing", () => {
  it("is not said to have kept a sound", async () => {
    const { page, close } = await openStudio({ tab: "eq", init: full });
    await keepCurve(page, "Voices");
    await toast(page, "Your browser did not save it");
    expect(await page.getByRole("button", { name: "Keep in My sounds" }).count()).toBe(1);
    await close();
  });

  it("is not said to have kept the name of a sound on the earbuds", async () => {
    const { page, close } = await openStudio({ ...realPair().options, tab: "eq" });
    await connect(page);
    await page.getByRole("button", { name: "Save to slot 1" }).click();
    await renameSlot1(page, "Balanced", "Evening");
    const warning = page.locator(".toasts").getByText("Your browser did not save it");
    expect(await warning.count()).toBe(0);
    await page.evaluate(() => {
      Storage.prototype.setItem = () => {
        throw new DOMException("The quota has been exceeded.", "QuotaExceededError");
      };
    });
    await renameSlot1(page, "Evening", "Gym");
    await warning.waitFor();
    await close();
  }, 90_000);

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
