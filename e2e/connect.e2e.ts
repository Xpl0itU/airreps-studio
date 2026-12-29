import type { Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { fake, withBluetooth } from "./bluetooth";
import { openStudio, startBrowser, stopBrowser } from "./harness";

beforeAll(startBrowser);
afterAll(stopBrowser);

const press = (page: Page, name: string) => page.getByRole("button", { name, exact: true }).first().click();
const heading = (page: Page, name: string) => page.getByRole("heading", { name, exact: true });
const PHONE = { width: 390, height: 844, touch: true };
const start = (page: Page) => page.locator(".studio-start");
const connectButton = (page: Page) => page.locator("[data-connect]");
const focused = (page: Page) => page.evaluate(() => document.activeElement?.textContent?.trim() ?? "");
const section = (page: Page) => new URL(page.url()).searchParams.get("tab") ?? "home";
/** A phone's bottom bar or the tabs in the header, whichever is there. */
const open = (page: Page, tab: string) =>
  page.locator(".mobile-tabbar button, header [role=tab]").filter({ hasText: tab, visible: true }).click();
/** Home shows the earbuds instead of the start page. */
const connected = (page: Page) => start(page).waitFor({ state: "detached", timeout: 30_000 });
const reconnecting = (page: Page) => page.locator("header").getByText("Reconnecting", { exact: true });
/** Past this step, and past the moment in which another tap would count as the second half of a double tap. */
const skipStep = async (page: Page) => {
  await press(page, "I already did that");
  await page.waitForTimeout(450);
};
const disconnect = async (page: Page) => {
  await press(page, "More");
  await page.getByRole("menuitem", { name: "Disconnect" }).click();
  await start(page).waitFor();
};

describe("the start page", () => {
  it("puts what decides whether connecting works right under the button on a phone", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "android" }) });
    const top = async (locator: ReturnType<Page["locator"]>) => (await locator.boundingBox())!.y;
    const button = await top(page.getByRole("button", { name: "Connect earbuds" }));
    const prep = await top(heading(page, "Before you connect"));
    const goals = await top(heading(page, "What do you want to do?"));
    const picture = await top(page.locator(".studio-art img"));
    expect([button, prep, goals, picture]).toEqual([button, prep, goals, picture].sort((a, b) => a - b));
    // All three lines are on the first screen.
    const last = (await page.locator(".studio-prep li").last().boundingBox())!;
    expect(last.y + last.height).toBeLessThan(844);
    expect(errors).toEqual([]);
    await close();
  });

  it.each([320, 360, 768, 1024, 1440])("fits a window %i px wide", async (width) => {
    const { page, close } = await openStudio({ width, ...withBluetooth({ device: "windows", list: "close" }) });
    await press(page, "Connect earbuds");
    await heading(page, "Were your earbuds in the list?").waitFor();
    await press(page, "No, they were missing");
    expect(await page.evaluate(() => document.documentElement.scrollWidth)).toBeLessThanOrEqual(width);
    await close();
  });

  it.each(["en-US", "zh-CN"])("names the makers in one row on a phone (%s)", async (locale) => {
    const { page, close } = await openStudio({ width: 360, height: 740, touch: true, locale });
    const names = page.locator(".studio-chip-names > span").filter({ visible: true });
    await names.first().waitFor();
    for (const width of [320, 360, 390]) {
      await page.setViewportSize({ width, height: 740 });
      const rows = await names.evaluateAll((all) => new Set(all.map((el) => Math.round(el.getBoundingClientRect().top))).size);
      expect(rows, `${width}`).toBe(1);
    }
    await close();
  });

  it("only promises that nothing has to be installed where that is true", async () => {
    const promise = /Nothing to install/;
    for (const [device, promised] of [["windows", true], ["android", true], ["mac", false], ["iphoneSafari", false]] as const) {
      const { page, close } = await openStudio(withBluetooth({ device }));
      await connectButton(page).waitFor();
      expect(await start(page).getByText(promise).count(), device).toBe(promised ? 1 : 0);
      await close();
    }
  });

  it("sends people in Firefox to a browser that works, whatever this one lacks", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "firefox" }));
    await start(page).getByText(/open Studio in Chrome or Edge/).waitFor();
    expect(await page.getByText(/Web Serial/).count()).toBe(0);
    await close();
  });

  it.each([320, 390, 640, 768, 1024, 1280, 1440])("keeps the Chinese headline on two lines at %i px", async (width) => {
    const { page, close } = await openStudio({ width, locale: "zh-CN", ...withBluetooth({ device: "windows" }) });
    const lines = await page.locator("#studio-headline").evaluate((h1) => {
      const range = document.createRange();
      range.selectNodeContents(h1);
      return new Set([...range.getClientRects()].map((r) => Math.round(r.bottom / 10))).size;
    });
    expect(lines).toBe(2);
    await close();
  });
});

describe("connecting from another section", () => {
  it("opens the list right there and stays, also when it is closed", async () => {
    const { page, errors, close } = await openStudio({
      ...PHONE,
      tab: "firmware",
      ...withBluetooth({ device: "android", list: "close" }),
    });
    await press(page, "Connect earbuds");
    await page.getByText("No earbuds were picked", { exact: true }).waitFor();
    expect(await fake.lists(page)).toBe(1);
    expect(section(page)).toBe("firmware");
    await expect.poll(() => focused(page)).toBe("Connect earbuds");
    // The help is one press away, and the way back is remembered.
    await press(page, "What to try");
    await heading(page, "Were your earbuds in the list?").waitFor();
    await fake.set(page, { list: "pick" });
    await press(page, "Open the list again");
    await page.getByText(/^Connected to /).waitFor({ timeout: 30_000 });
    expect(section(page)).toBe("firmware");
    expect(errors).toEqual([]);
    await close();
  });

  it("asks the Mac question on the start page and returns afterwards", async () => {
    const { page, close } = await openStudio({ tab: "eq", ...withBluetooth({ device: "mac" }) });
    await press(page, "Connect earbuds");
    await expect.poll(() => focused(page)).toBe("Which ones look like yours?");
    await press(page, "AirPods Pro");
    await page.getByText(/^Connected to /).waitFor({ timeout: 30_000 });
    expect(section(page)).toBe("eq");
    await close();
  });

  it("connects from the bar under the sound curve too", async () => {
    const { page, close } = await openStudio({ ...PHONE, tab: "eq", ...withBluetooth({ device: "android" }) });
    await press(page, "Connect to save");
    await page.getByText(/^Connected to /).waitFor({ timeout: 30_000 });
    expect(section(page)).toBe("eq");
    await close();
  });

  it("leads to Bluefy in Safari on an iPhone", async () => {
    const { page, close } = await openStudio({ ...PHONE, tab: "controls", ...withBluetooth({ device: "iphoneSafari" }) });
    await press(page, "Connect earbuds");
    await expect.poll(() => focused(page)).toBe("Get Bluefy for free");
    await close();
  });

  it("stays put after Cancel, and after a failure the owner has walked away from", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    await disconnect(page);
    await fake.set(page, { openMs: 1_500, here: false });
    await open(page, "Sound");
    await press(page, "Connect again");
    await press(page, "Cancel");
    await expect.poll(() => focused(page)).toBe("Connect again");
    expect(section(page)).toBe("eq");
    await press(page, "Connect again");
    await open(page, "Firmware");
    await page.getByText("Couldn’t connect", { exact: true }).waitFor({ timeout: 20_000 });
    expect(section(page)).toBe("firmware");
    await press(page, "What to try");
    await page.getByText("Your earbuds are not connected to this device").waitFor();
    await close();
  });

  it("brings Back to Home first, and only then warns before leaving", async () => {
    const { page, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "android" }) });
    await page.waitForFunction(() => history.state?.studio);
    await press(page, "Browse firmware");
    await press(page, "Connect earbuds");
    await page.getByText(/^Connected to /).waitFor({ timeout: 30_000 });
    const home = page.locator("#panel-home");
    await page.evaluate(() => history.back());
    await home.waitFor();
    expect(await page.getByText("Press Back again to leave").count()).toBe(0);
    await page.waitForFunction(() => history.state?.index === 1);
    await page.evaluate(() => history.back());
    await page.getByText("Press Back again to leave").waitFor();
    expect(await home.isVisible()).toBe(true);
    expect(await start(page).count()).toBe(0);
    await close();
  });
});

describe("the step-by-step help", () => {
  it("goes one step at a time on Windows, and ends in a report", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows", list: "close" }));
    await press(page, "Connect earbuds");
    await heading(page, "Were your earbuds in the list?").waitFor();
    await press(page, "No, they were missing");
    // The new card takes the focus from the button that is gone.
    const first = heading(page, "Connect them in the Bluetooth settings");
    await first.waitFor();
    expect(await first.evaluate((el) => el === document.activeElement)).toBe(true);
    expect(await page.getByText("Step 1 of 4").isVisible()).toBe(true);

    // The next failure goes on where this one left off, and does not ask again.
    await press(page, "Done, connect again");
    await heading(page, "Forget them and pair again").waitFor();
    expect(await fake.lists(page)).toBe(2);

    // The step is to close the browser, and a new tab goes on from there as well.
    const later = await page.context().newPage();
    await later.goto(page.url());
    await press(later, "Connect earbuds");
    await heading(later, "Forget them and pair again").waitFor();
    await later.close();

    await press(page, "Previous step");
    await first.waitFor();
    // The second tap of a double tap is not an answer to the step that has just appeared.
    await page.getByRole("button", { name: "I already did that" }).dblclick();
    await heading(page, "Forget them and pair again").waitFor();
    await page.waitForTimeout(450);
    await skipStep(page);
    // One old device can empty the whole list there (#104).
    await heading(page, "Remove devices you no longer use").waitFor();
    await skipStep(page);
    await skipStep(page);
    await heading(page, "Those were all the steps for this device").waitFor();
    await press(page, "Send the details");
    await page.getByRole("dialog").waitFor();
    expect(errors).toEqual([]);
    await close();
  });

  it("goes on after the step that stops the browser on Android, and does not ask for it twice", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "android", list: "close" }) });
    await press(page, "Connect earbuds");
    await press(page, "No, they were missing");
    await heading(page, "Connect them in the Bluetooth settings").waitFor();
    await press(page, "Done, connect again");
    await heading(page, "Forget them and pair again").waitFor();
    await press(page, "Done, connect again");
    await heading(page, "Force-stop your browser").waitFor();
    const later = await page.context().newPage();
    await page.close();
    await later.goto(page.url());
    await press(later, "Connect earbuds");
    await heading(later, "Close the maker’s app on your phone").waitFor();
    expect(await later.getByText("Step 4 of 4").isVisible()).toBe(true);
    expect(errors).toEqual([]);
    await close();
  });

  it("does not say they were missing before the owner does", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows", list: "close" }));
    await press(page, "Connect earbuds");
    await press(page, "Yes, they were there");
    await heading(page, "Pick the right entry").waitFor();
    expect(await page.getByText("No earbuds were picked").isVisible()).toBe(true);
    expect(await page.getByText("Earbuds not in the list?").count()).toBe(0);
    await close();
  });

  it("sends most Mac owners to the Bridge, by what their earbuds look like", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "mac" }));
    await press(page, "Connect earbuds");
    await heading(page, "Which ones look like yours?").waitFor();
    expect(await fake.lists(page)).toBe(0);
    await press(page, "Other AirPods");
    await heading(page, "Start the AirReps macOS Bridge").waitFor({ timeout: 15_000 });
    expect(await fake.lists(page)).toBe(0);
    expect(await page.getByRole("button", { name: "Copy command" }).first().isVisible()).toBe(true);
    // Copied by hand it has to be the same command: two spaces used to become one (AR-TCQ58B).
    const [shown, byHand] = await page.locator("code", { hasText: "shasum" }).first().evaluate((el) => {
      getSelection()?.selectAllChildren(el);
      return [el.textContent, getSelection()?.toString()];
    });
    expect(byHand).toBe(shown);
    await close();
  });

  it("says that Bluefy, not the earbuds, is the problem, and offers another device after two tries", async () => {
    const { page, errors, close } = await openStudio({
      ...PHONE,
      ...withBluetooth({ device: "iphone", list: "never-opens" }),
    });
    await press(page, "Find my earbuds");
    await page.getByText("Bluefy did not open its list").waitFor();
    expect(await heading(page, "Use another device").count()).toBe(0);
    // The step is to reload, and that is remembered.
    await Promise.all([page.waitForEvent("load"), press(page, "Reload this page")]);
    await press(page, "Find my earbuds");
    await heading(page, "Allow Bluetooth for Bluefy").waitFor();
    expect(await heading(page, "Use another device").isVisible()).toBe(true);
    expect(errors).toEqual([]);
    await close();
  });

  it("says when earbuds most likely can't work, but not before the usual causes are out of the way", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows", entry: "spp", silent: true }));
    const verdict = heading(page, "These earbuds most likely do not work with Studio");
    await press(page, "Connect earbuds");
    await heading(page, "Try the other entry").waitFor({ timeout: 45_000 });
    // Long enough to have looked at the list.
    await fake.set(page, { list: "close", listMs: 1_600 });
    await press(page, "Show TigerBuilder only");
    const pair = heading(page, "Connect them in the Bluetooth settings");
    await pair.waitFor();
    // Asleep, or in the hands of the phone app: that looks the same so far.
    expect(await verdict.count()).toBe(0);
    await fake.set(page, { list: "pick", listMs: 0 });
    await page.locator(".helper").getByRole("button", { name: "Connect earbuds" }).click();
    await heading(page, "Take both earbuds out").waitFor({ timeout: 45_000 });
    expect(await verdict.count()).toBe(0);
    await skipStep(page);
    await heading(page, "Close the maker’s app on your phone").waitFor();
    await skipStep(page);
    await verdict.waitFor();
    // The verdict stands alone, without what this one try said.
    expect(await page.getByText("Couldn’t connect").count()).toBe(0);
    await press(page, "Keep trying");
    await verdict.waitFor({ state: "detached" });
    await close();
  }, 120_000);
});

describe("a Mac with the Bridge", () => {
  it("goes through it when it runs, and on to the other channel when the first one fails", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "mac", bridge: true, localAccess: "granted" }));
    await page.getByText("Ready. The Bridge is running on this Mac.").waitFor();
    await press(page, "Connect earbuds");
    await heading(page, "Try the other channel").waitFor();
    await press(page, "Try the other channel");
    await connected(page);
    expect(await fake.lists(page)).toBe(0);
    // The channel that works comes first from now on.
    const opens = await fake.opens(page);
    await disconnect(page);
    await press(page, "Connect again");
    await connected(page);
    expect(await fake.opens(page)).toBe(opens + 1);
    expect(errors).toEqual([]);
    await close();
  });

  it("tries the other channel by itself when nothing answers on the first one", async () => {
    const { page, errors, close } = await openStudio(
      withBluetooth({ device: "mac", bridge: true, mute: true, localAccess: "granted" }),
    );
    await page.getByText("Ready. The Bridge is running on this Mac.").waitFor();
    await press(page, "Connect earbuds");
    await connected(page);
    const tried = await fake.bridged(page);
    expect(new Set(tried).size).toBe(2);
    // And only the one that answered from now on.
    await disconnect(page);
    await press(page, "Connect again");
    await connected(page);
    expect(await fake.bridged(page)).toEqual([...tried, tried[1]]);
    expect(errors).toEqual([]);
    await close();
  });

  it("asks which earbuds are meant when there are two pairs", async () => {
    const { page, close } = await openStudio(
      withBluetooth({ device: "mac", bridge: true, twoPairs: true, localAccess: "granted" }),
    );
    await page.getByText("Ready. The Bridge is running on this Mac.").waitFor();
    await press(page, "Connect earbuds");
    const question = heading(page, "Which earbuds do you want to connect?");
    await question.waitFor();
    expect(await question.evaluate((el) => el === document.activeElement)).toBe(true);
    expect(await fake.opens(page)).toBe(0);
    await press(page, "Office earbuds");
    await connected(page);
    // They drop, and the Bridge only lists the other pair. That one is none of Studio's business.
    const office = await fake.bridged(page);
    await fake.set(page, { gone: "Office earbuds" });
    await fake.drop(page);
    await reconnecting(page).waitFor();
    await page.waitForTimeout(6_000);
    expect(await fake.bridged(page)).toEqual(office);
    await press(page, "Connect again");
    await page.getByText("Your earbuds are not connected to this device").waitFor();
    expect(await fake.bridged(page)).toEqual(office);
    await fake.set(page, { gone: "" });
    await press(page, "Done, connect again");
    await connected(page);
    expect(await fake.bridged(page)).toEqual([...office, ...office]);
    await close();
  });

  it("notices when it has been started in the meantime", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "mac", localAccess: "granted" }));
    await press(page, "Connect earbuds");
    await press(page, "AirPods Max");
    await heading(page, "Start the AirReps macOS Bridge").waitFor({ timeout: 15_000 });
    await fake.set(page, { bridge: true });
    // Back from Terminal.
    await page.evaluate(() => window.dispatchEvent(new Event("focus")));
    await page.getByText("The Bridge is running now", { exact: true }).waitFor();
    expect(await page.getByRole("button", { name: "Copy command" }).count()).toBe(0);
    await close();
  });

  it("says when the browser blocks the way to it", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "mac", bridge: true, localAccess: "denied" }));
    await press(page, "Connect earbuds");
    await press(page, "AirPods Max");
    await page.getByText("Your browser blocks the way to the Bridge", { exact: true }).waitFor({ timeout: 15_000 });
    expect(await page.getByRole("button", { name: "Copy command" }).count()).toBe(0);
    await close();
  });
});

describe("an iPhone", () => {
  it("shows the earbuds from the top after a connection that started in the help", async () => {
    const { page, close } = await openStudio({
      width: 360,
      height: 640,
      touch: true,
      ...withBluetooth({ device: "iphone", list: "close" }),
    });
    await press(page, "Find my earbuds");
    await press(page, "No, they were missing");
    await fake.set(page, { list: "pick", gatt: "answers" });
    await press(page, "Done, connect again");
    await connected(page);
    await page.waitForFunction(() => window.scrollY === 0);
    await close();
  });

  it.each([
    [844, 390],
    [390, 664],
  ])("keeps the progress and Cancel on the screen at %i x %i, also after another try", async (width, height) => {
    const { page, close } = await openStudio({ width, height, touch: true, ...withBluetooth({ device: "iphone", gatt: "refuses" }) });
    const inView = () => expect.poll(async () => {
      const box = await page.locator(".connect-progress").getByRole("button", { name: "Cancel" }).boundingBox();
      return box !== null && box.y > 0 && box.y + box.height <= height;
    }).toBe(true);
    await press(page, "Find my earbuds");
    await page.getByText("Couldn’t connect").waitFor();
    await fake.set(page, { gatt: "hangs" });
    // From the last of all the tips, further down the page.
    await page.getByText("All tips", { exact: true }).click();
    await page.getByRole("button", { name: /^(Done, connect again|Try again)$/ }).last().click();
    await inView();
    await page.reload({ waitUntil: "load" });
    await fake.set(page, { gatt: "hangs" });
    await press(page, "Find my earbuds");
    await inView();
    await close();
  });

  it.each(["controls", "eq", "firmware"])("shows what to do after a try from %s failed", async (tab) => {
    const { page, close } = await openStudio({
      width: 320,
      height: 568,
      touch: true,
      tab,
      ...withBluetooth({ device: "iphone", gatt: "refuses" }),
    });
    await press(page, "Connect earbuds");
    await page.getByText("Couldn’t connect").waitFor();
    const next = page.getByRole("button", { name: "Done, connect again" });
    await expect.poll(async () => {
      const { y, height } = (await next.boundingBox())!;
      return y > 0 && y + height <= 568;
    }).toBe(true);
    await close();
  });

  it("asks about HR first when the earbuds connect and say nothing", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "iphone", gatt: "answers", silent: true }) });
    await press(page, "Find my earbuds");
    await heading(page, "Are they HR earbuds?").waitFor();
    await page.getByText("So far that has happened with HR earbuds on an iPhone.").waitFor();
    await press(page, "Keep trying");
    await heading(page, "Pick the right row").waitFor();
    expect(errors).toEqual([]);
    await close();
  });

  it("goes on in the help when Bluefy never opens its list", async () => {
    const { page, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "iphone", list: "never-opens" }) });
    await press(page, "Find my earbuds");
    await expect.poll(() => focused(page)).toMatch(/^Bluefy did not open its list/);
    await close();
  });

  it("opens the list when there is no device to go back to", async () => {
    const { page, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "iphone", list: "breaks" }) });
    await press(page, "Find my earbuds");
    await press(page, "Done, connect again");
    await expect.poll(() => fake.lists(page)).toBe(2);
    await close();
  });

  it("tells a refusal after a cancelled try from silence, and asks what helped in the end", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "iphone", gatt: "hangs" }) });
    await press(page, "Find my earbuds");
    await page.getByText("Opening the connection", { exact: true }).waitFor();
    await press(page, "Cancel");
    await page.getByRole("button", { name: "Find my earbuds" }).waitFor();
    await fake.set(page, { gatt: "refuses" });
    await press(page, "Find my earbuds");
    await page.getByText("Bluefy refused the connection").waitFor();
    await fake.set(page, { gatt: "answers" });
    await skipStep(page);
    await press(page, "Done, connect again");
    await connected(page);
    await press(page, "Tell us");
    await page.getByRole("dialog").waitFor();
    expect(errors).toEqual([]);
    await close();
  });
});

describe("a lost connection", () => {
  it("is not called connected when it drops while the earbuds are read", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows", dropAt: 5 }));
    await press(page, "Connect earbuds");
    await page.getByText("The connection was lost", { exact: true }).waitFor({ timeout: 30_000 });
    expect(await start(page).count()).toBe(1);
    expect(await page.getByText(/did not answer/).filter({ visible: true }).count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });

  it("comes back by itself, without the device list", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    await fake.drop(page);
    await reconnecting(page).waitFor();
    // One drop, one message: the page itself says it.
    await page.getByRole("heading", { level: 1, name: /^Reconnecting to / }).waitFor();
    expect(await page.getByText(/^The connection to .+ was lost$/).count()).toBe(0);
    await connected(page);
    expect(await reconnecting(page).count()).toBe(0);
    expect(await fake.lists(page)).toBe(1);
    expect(errors).toEqual([]);
    await close();
  });

  it("says so once on Home, in place of the first-visit page", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "android" }) });
    await press(page, "Connect earbuds");
    await connected(page);
    await fake.set(page, { here: false });
    await fake.drop(page);
    await page.getByRole("heading", { level: 1, name: /^Reconnecting to / }).waitFor();
    expect(await page.getByText("What do you want to do?").count()).toBe(0);
    expect(await page.getByText("Before you connect").count()).toBe(0);
    expect(await page.getByRole("button", { name: "Stop", exact: true }).count()).toBe(1);
    const again = (await page.getByRole("button", { name: "Connect again" }).boundingBox())!;
    expect(again.y + again.height).toBeLessThan(700);
    expect(errors).toEqual([]);
    await close();
  });

  it("brings people back to where they were reading", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, height: 560, ...withBluetooth({ device: "android" }) });
    await press(page, "Connect earbuds");
    await connected(page);
    await open(page, "Controls");
    await page.getByRole("button", { name: /Listening and wearing/ }).click();
    await page.locator("#panel-controls .setting-item").first().waitFor();
    // A page that opens goes to its top a moment later. Nobody scrolls before that, but a test does.
    const scrolled = () =>
      page.evaluate(async () => {
        window.scrollTo(0, 400);
        await new Promise((resolve) => setTimeout(resolve, 150));
        return window.scrollY;
      });
    await expect.poll(scrolled).toBeGreaterThan(100);
    const place = await page.evaluate(() => window.scrollY);
    await fake.set(page, { here: false });
    await fake.drop(page);
    await page.locator("#panel-controls").getByText(/Studio is trying to get back/).waitFor();
    await page.waitForFunction(() => window.scrollY === 0);
    await fake.set(page, { here: true });
    await page.getByText(/connected again$/).waitFor({ timeout: 30_000 });
    await page.waitForFunction((y) => window.scrollY === y, place);
    expect(errors).toEqual([]);
    await close();
  });

  it("says when known earbuds are somewhere else, and gets them back without the list", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    await disconnect(page);
    await fake.set(page, { here: false });
    await press(page, "Connect again");
    await page.getByText("Your earbuds are not connected to this device").waitFor();
    await fake.set(page, { here: true });
    await press(page, "Connect again");
    await connected(page);
    expect(await fake.lists(page)).toBe(1);
    await close();
  });

  it("connects known earbuds where people are, and shows the help when that fails", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    await disconnect(page);
    await page.getByRole("tab", { name: "Sound" }).click();
    const sound = page.locator("#panel-eq");
    await sound.getByRole("button", { name: "Connect again" }).click();
    await page.getByText(/^Connected to /).waitFor({ timeout: 30_000 });
    expect(await sound.isVisible()).toBe(true);
    await press(page, "More");
    await page.getByRole("menuitem", { name: "Disconnect" }).click();
    await fake.set(page, { here: false });
    await page.getByRole("tab", { name: "Controls" }).click();
    await page.locator("#panel-controls").getByRole("button", { name: "Connect again" }).click();
    await page.getByText("Your earbuds are not connected to this device").waitFor();
    expect(await start(page).count()).toBe(1);
    expect(await fake.lists(page)).toBe(1);
    expect(errors).toEqual([]);
    await close();
  });

  it.each(["windows", "mac", "androidBle"] as const)("lets a press take over from a try that is still running (%s)", async (device) => {
    const { page, errors, close } = await openStudio(withBluetooth({ device, gatt: "answers" }));
    await connectButton(page).click();
    if (device === "mac") await press(page, "AirPods Pro");
    await connected(page);
    await fake.set(page, { openMs: 2_500, gatt: "hangs" });
    await fake.drop(page);
    await page.waitForFunction(() => (window as unknown as { fake: { trying: boolean } }).fake.trying);
    await fake.set(page, { gatt: "answers" });
    await press(page, "Connect again");
    await connected(page);
    expect(await fake.lists(page)).toBe(1);
    // Studio was in its own way, which says nothing about this Mac.
    if (device === "mac") expect(await page.evaluate(() => localStorage.getItem("airreps.macRoute"))).toBe("webserial");
    expect(errors).toEqual([]);
    await close();
  });

  it("connects right after Cancel, although the browser is still busy with the port", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    await disconnect(page);
    await fake.set(page, { openMs: 2_000 });
    await press(page, "Connect again");
    await press(page, "Cancel");
    await press(page, "Connect again");
    await connected(page);
    await close();
  });

  it("says so when it gives up", async () => {
    const { page, close } = await openStudio({
      ...withBluetooth({ device: "windows" }),
      storage: { "airreps.chipset": "yfy" },
    });
    await press(page, "Connect again");
    await connected(page);
    await fake.set(page, { here: false });
    await page.clock.install();
    await fake.drop(page);
    await reconnecting(page).waitFor();
    const line = page.getByText(/Studio could not get back to .+ then press “Connect again”\.$/);
    for (let i = 0; i < 12 && !(await line.isVisible()); i++) await page.clock.runFor(15_000);
    expect(await line.isVisible()).toBe(true);
    expect(await reconnecting(page).count()).toBe(0);
    for (const tab of ["Controls", "Sound"]) {
      await open(page, tab);
      expect(await line.isVisible(), tab).toBe(true);
    }
    await close();
  });

  it("keeps the keyboard at the Connect button after Stop and Disconnect", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    await fake.set(page, { here: false });
    await fake.drop(page);
    await press(page, "Stop");
    await expect.poll(() => focused(page)).toBe("Connect again");
    await fake.set(page, { here: true });
    await press(page, "Connect again");
    await connected(page);
    await disconnect(page);
    await expect.poll(() => focused(page)).toBe("Connect again");
    await close();
  });

  it("leaves earbuds alone that went somewhere else, and stops when told to", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    const opens = await fake.opens(page);
    await fake.set(page, { here: false });
    await fake.drop(page);
    await reconnecting(page).waitFor();
    await page.waitForTimeout(5_000);
    expect(await fake.opens(page)).toBe(opens);
    await page.getByRole("button", { name: "Stop reconnecting" }).click();
    expect(await reconnecting(page).count()).toBe(0);
    await close();
  });

  it("stays away when the owner disconnected, and one press brings the earbuds back later", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await connected(page);
    await disconnect(page);
    await page.getByRole("button", { name: "Connect again" }).waitFor();
    await page.waitForTimeout(3_000);
    expect(await reconnecting(page).count()).toBe(0);

    // Another visit: the name is there, and one press is enough.
    await page.reload({ waitUntil: "load" });
    await page.locator(".studio-known").getByText(/AirPods/).waitFor();
    await press(page, "Connect again");
    await connected(page);
    expect(await fake.lists(page)).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });
});
