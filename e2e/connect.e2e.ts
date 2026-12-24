import type { Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { fake, withBluetooth } from "./bluetooth";
import { openStudio, startBrowser, stopBrowser } from "./harness";

beforeAll(startBrowser);
afterAll(stopBrowser);

const press = (page: Page, name: string) => page.getByRole("button", { name, exact: true }).first().click();
const heading = (page: Page, name: string) => page.getByRole("heading", { name, exact: true });
const CONNECTED = "Connected to ";

describe("the start page", () => {
  it("puts what decides whether connecting works right under the button on a phone", async () => {
    const { page, errors, close } = await openStudio({ width: 390, height: 844, touch: true, ...withBluetooth({ device: "android" }) });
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
      width: 390,
      height: 844,
      touch: true,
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
    await fake.setList(page, "close");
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
    await press(page, "Keep trying");
    expect(await page.getByText(/^Step \d of \d$/).isVisible()).toBe(true);
    await close();
  });
});

describe("a lost connection", () => {
  it("is not called connected when it drops while the earbuds are read", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows", dropAt: 5 }));
    await press(page, "Connect earbuds");
    await page.getByText("The connection was lost", { exact: true }).waitFor({ timeout: 30_000 });
    expect(await page.getByText(CONNECTED).count()).toBe(0);
    expect(await page.getByText(/did not answer/).filter({ visible: true }).count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });

  it("comes back by itself, without the device list", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await page.getByText(CONNECTED).waitFor({ timeout: 30_000 });
    await fake.drop(page);
    await page.locator("header").getByText("Reconnecting", { exact: true }).waitFor();
    // One drop, one message.
    expect(await page.getByText(/^Connection to .+ lost$/).count()).toBe(1);
    await page.getByText(/connected again$/).waitFor({ timeout: 30_000 });
    expect(await page.locator("header").getByText("Reconnecting").count()).toBe(0);
    expect(await fake.lists(page)).toBe(1);
    expect(errors).toEqual([]);
    await close();
  });

  it("leaves earbuds alone that went somewhere else, and stops when told to", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await page.getByText(CONNECTED).waitFor({ timeout: 30_000 });
    const opens = await fake.opens(page);
    await fake.setHere(page, false);
    await fake.drop(page);
    await page.locator("header").getByText("Reconnecting", { exact: true }).waitFor();
    await page.waitForTimeout(5_000);
    expect(await fake.opens(page)).toBe(opens);
    await page.getByRole("button", { name: "Stop reconnecting" }).click();
    expect(await page.locator("header").getByText("Reconnecting").count()).toBe(0);
    await close();
  });

  it("stays away when the owner disconnected, and one press brings the earbuds back later", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows" }));
    await press(page, "Connect earbuds");
    await page.getByText(CONNECTED).waitFor({ timeout: 30_000 });
    await page.getByRole("button", { name: "More", exact: true }).click();
    await page.getByRole("menuitem", { name: "Disconnect" }).click();
    await page.getByRole("button", { name: "Connect again" }).waitFor();
    await page.waitForTimeout(3_000);
    expect(await page.locator("header").getByText("Reconnecting").count()).toBe(0);

    // Another visit: the name is there, and one press is enough.
    await page.reload({ waitUntil: "load" });
    await page.locator(".studio-known").getByText(/AirPods/).waitFor();
    await press(page, "Connect again");
    await page.getByText(CONNECTED).waitFor({ timeout: 30_000 });
    expect(await fake.lists(page)).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });
});
