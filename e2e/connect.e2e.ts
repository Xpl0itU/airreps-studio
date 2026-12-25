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
/** Home shows the earbuds instead of the start page. */
const connected = (page: Page) => start(page).waitFor({ state: "detached", timeout: 30_000 });
const reconnecting = (page: Page) => page.locator("header").getByText("Reconnecting", { exact: true });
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
    const picture = await top(page.locator(".studio-art img"));
    const goals = await top(page.locator(".studio-pillars"));
    expect([button, prep, picture, goals]).toEqual([button, prep, picture, goals].sort((a, b) => a - b));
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
    expect(await page.getByText("Step 1 of 3").isVisible()).toBe(true);

    // The next failure goes on where this one left off, and does not ask again.
    await press(page, "Done, connect again");
    await heading(page, "Forget them and pair again").waitFor();
    expect(await fake.lists(page)).toBe(2);

    await press(page, "I did that already");
    await press(page, "I did that already");
    await heading(page, "Those were all the steps for this device").waitFor();
    await press(page, "Send the details");
    await page.getByRole("dialog").waitFor();
    expect(errors).toEqual([]);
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

  it("says when earbuds most likely can't work, after two separate signs", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows", entry: "spp", silent: true }));
    await press(page, "Connect earbuds");
    await heading(page, "Look for TigerBuilder earbuds only").waitFor({ timeout: 45_000 });
    await fake.set(page, { list: "close" });
    await page.evaluate(() => {
      // Long enough to have looked at the list.
      const serial = (navigator as unknown as { serial: { requestPort(): Promise<unknown> } }).serial;
      const ask = serial.requestPort.bind(serial);
      serial.requestPort = async () => {
        await new Promise((r) => setTimeout(r, 1_500));
        return ask();
      };
    });
    await page.getByRole("button", { name: "Show TigerBuilder only" }).first().click();
    await heading(page, "These earbuds most likely can’t work with Studio").waitFor();
    // The verdict stands alone, without what this one try said.
    expect(await page.getByText("Earbuds not in the list?").count()).toBe(0);
    await press(page, "Keep trying");
    expect(await page.getByText(/^Step \d of \d$/).isVisible()).toBe(true);
    await close();
  });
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
    await press(page, "I did that already");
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
    // One drop, one message.
    expect(await page.getByText(/^Connection to .+ lost$/).count()).toBe(1);
    await connected(page);
    expect(await reconnecting(page).count()).toBe(0);
    expect(await fake.lists(page)).toBe(1);
    expect(errors).toEqual([]);
    await close();
  });

  it("brings people back to where they were reading", async () => {
    const { page, errors, close } = await openStudio({ ...PHONE, ...withBluetooth({ device: "android" }) });
    await press(page, "Connect earbuds");
    await connected(page);
    await page.locator(".mobile-tabbar button", { hasText: "Controls" }).click();
    await page.locator("#panel-controls h2, #panel-controls h3").first().waitFor();
    await page.evaluate(() => window.scrollTo(0, 400));
    const place = await page.evaluate(() => window.scrollY);
    expect(place).toBeGreaterThan(100);
    await fake.set(page, { here: false });
    await fake.drop(page);
    await page.locator("#panel-controls").getByText(/Studio is trying to get back/).waitFor();
    expect(await page.evaluate(() => window.scrollY)).toBe(0);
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
