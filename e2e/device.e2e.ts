import type { Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { EN, type MessageKey } from "../src/i18n/en";
import { fill } from "../src/i18n/format";
import { connected, openStudio, startBrowser, stopBrowser, swipe, type Demo } from "./harness";

// The browser is slow on a busy machine; a condition that never comes still fails.
const until = { timeout: 15_000 };

beforeAll(startBrowser);
afterAll(stopBrowser);

const PAGES = ["name", "serial", "iphone", "check", "backup", "battery", "card", "supports", "details"] as const;
type DevicePage = (typeof PAGES)[number];
const COMMON: DevicePage[] = ["name", "serial", "check", "battery", "card", "supports", "details"];
const HAS: Record<"tb" | "huilian" | "hr" | "bluetrum", readonly DevicePage[]> = {
  tb: PAGES,
  huilian: COMMON,
  hr: COMMON,
  bluetrum: ["check", "card", "supports", "details"],
};
const titleOf = (page: DevicePage) => EN[`device.${page}.title` as MessageKey];

/** Setting numbers and protocol names belong behind "Show technical names". */
const TECHNICAL = /0x[0-9A-F]{2,}|NVKEY|AT\+|RACE|[Ss]ettings? \d/;

const heading = (page: Page, name: string) => page.getByRole("heading", { level: 1, name, exact: true });
const row = (page: Page, title: string) => page.getByRole("navigation", { name: EN["device.listAria"] }).getByText(title, { exact: true });
const button = (page: Page, key: MessageKey, params?: Record<string, string | number>) =>
  page.getByRole("button", { name: fill(EN[key], params), exact: true });

describe.each([390, 1440])("every page of Device at %i px", (width) => {
  const phone = width < 700;

  it.each(Object.keys(HAS) as Array<keyof typeof HAS>)("%s", async (demo) => {
    const { page, errors, close } = await openStudio({
      demo, tab: "identity", width, height: phone ? 844 : 900, touch: phone,
    });
    await row(page, titleOf("details")).waitFor();
    for (const missing of PAGES.filter((p) => !HAS[demo].includes(p))) {
      expect(await row(page, titleOf(missing)).count(), missing).toBe(0);
    }
    for (const id of HAS[demo]) {
      await row(page, titleOf(id)).click();
      await heading(page, titleOf(id)).waitFor();
      expect(page.url()).toContain(`section=${id}`);
      const size = await page.evaluate(() => {
        const { scrollWidth, scrollHeight } = document.documentElement;
        return { scrollWidth, scrollHeight };
      });
      expect(size.scrollWidth, `${id} is wider than the screen`).toBeLessThanOrEqual(width);
      if (id !== "details") expect(await page.locator("main").innerText(), id).not.toMatch(TECHNICAL);
      if (phone) {
        expect(size.scrollHeight, `${id} is too long for a phone`).toBeLessThanOrEqual(1700);
        await button(page, "common.back").click();
      }
      // The list is back on a phone, and never went away on a computer.
      await row(page, titleOf(id)).waitFor();
    }
    expect(errors).toEqual([]);
    await close();
  }, 120_000);
});

describe("Check my earbuds", () => {
  const start = async (page: Page, problem: MessageKey) => {
    await page.getByText(EN[problem], { exact: true }).click();
    await page.getByRole("group", { name: EN["check.answers"] }).waitFor();
  };
  /** Does what the question asks for, then answers it. */
  const answer = async (page: Page, question: MessageKey, reply: MessageKey) => {
    await page.getByRole("heading", { name: EN[question], exact: true }).waitFor();
    const choice = page.getByRole("group", { name: EN["check.answers"] }).getByRole("button", { name: EN[reply], exact: true });
    if (await choice.isDisabled()) {
      const play = button(page, "check.playSound");
      if (await play.count()) await play.click();
      else for (const mode of ["check.noiseOff", "check.noiseOn"] as const) {
        const side = button(page, mode);
        await side.click();
        await expect.poll(() => side.getAttribute("aria-pressed"), until).toBe("true");
      }
    }
    await choice.click();
  };
  const verdict = (page: Page, key: MessageKey, params?: Record<string, string>) =>
    page.getByRole("heading", { name: fill(EN[key], params), exact: true }).waitFor();
  const phone = { tab: "identity/check", width: 390, height: 844, touch: true } as const;

  it("ends at a setting, changes it with one button and puts it back", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", ...phone });
    await start(page, "check.p.drops");
    await answer(page, "check.q.drops", "check.a.dropPauses");
    await verdict(page, "check.f.inEar");
    expect(await page.getByText(EN["check.kind.setting"], { exact: true }).count()).toBe(1);
    await button(page, "check.fix").click();
    await verdict(page, "check.fixedTitle");
    await button(page, "check.undo").click();
    await verdict(page, "check.f.inEar");
    // A setting is nothing to bother a seller with.
    expect(await page.getByText(EN["check.card.title"], { exact: true }).count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });

  it("ends at an update when nothing else explains it, and opens Firmware", async () => {
    const { page, close } = await openStudio({ ...phone, query: "demo=865.10-patched" });
    await connected(page).waitFor();
    await start(page, "check.p.noise");
    await answer(page, "check.q.noise", "check.a.none");
    await answer(page, "check.q.output", "check.a.outputYes");
    await answer(page, "check.q.seal", "check.a.sealSame");
    await verdict(page, "check.f.firmwareOld");
    await button(page, "check.openFirmware").click();
    await expect.poll(() => page.url(), until).toContain("tab=firmware");
    // The verdict is still there after a look at Firmware.
    await page.goBack();
    await verdict(page, "check.f.firmwareOld");
    await close();
  });

  it("ends at a fault with a card for the seller that keeps the pair private", async () => {
    const { page, errors, close } = await openStudio({ demo: "hr", ...phone });
    const drawn = await recordDrawing(page);
    await start(page, "check.p.quiet");
    await answer(page, "check.q.output", "check.a.outputYes");
    await answer(page, "check.q.channels", "check.a.leftThenRight");
    await answer(page, "check.q.balance", "check.a.louderLeft");
    await answer(page, "check.q.swap", "check.a.louderRightEar");
    await answer(page, "check.q.phoneBalance", "check.a.sliderMiddle");
    await answer(page, "check.q.clean", "check.a.same");
    await verdict(page, "check.f.quiet", { earbud: EN["check.side.rightEarbud"] });
    const picture = page.locator("img[src^='blob:']");
    await picture.waitFor();
    const text = await drawn();
    expect(text).toContain(EN["check.card.heading"]);
    expect(text).not.toMatch(PRIVATE);
    // Adding the number is a choice, and it is a different picture.
    const before = await picture.getAttribute("src");
    await page.getByRole("switch", { name: EN["qc.serialTitle"] }).click();
    await expect.poll(() => picture.getAttribute("src"), until).not.toBe(before);
    expect(await drawn()).toContain("TH54W71MW1");
    expect(errors).toEqual([]);
    await close();
  });

  it("offers to put a change back that did not help", async () => {
    const { page, close } = await openStudio({ demo: "tb", ...phone });
    await start(page, "check.p.drops");
    await answer(page, "check.q.drops", "check.a.dropQuieter");
    await verdict(page, "check.f.talking");
    await button(page, "check.fix").click();
    await button(page, "check.solvedNo").click();
    await verdict(page, "check.f.dropsOther");
    const changed = page.locator("section").filter({ has: page.getByRole("heading", { name: EN["check.changedHere"] }) });
    await changed.getByText(EN["check.t.talking"], { exact: true }).waitFor();
    await changed.getByRole("button", { name: EN["check.undo"] }).click();
    await expect.poll(() => changed.count(), until).toBe(0);
    // The setting itself is back, not only the list.
    await button(page, "check.again").click();
    await answer(page, "check.q.drops", "check.a.dropQuieter");
    await verdict(page, "check.f.talking");
    await close();
  });

  it("starts each question and the verdict at the top, and lets the last answer be changed", async () => {
    const { page, close } = await openStudio({ demo: "tb", ...phone, height: 560 });
    await start(page, "check.p.drops");
    const inView = async (key: MessageKey) => {
      const title = page.getByRole("heading", { name: EN[key], exact: true });
      await expect.poll(() => title.evaluate((e) => e === document.activeElement), until).toBe(true);
      const { y } = (await title.boundingBox())!;
      expect(y, key).toBeGreaterThan(56);
      expect(y, key).toBeLessThan(400);
    };
    await answer(page, "check.q.drops", "check.a.dropBoth");
    await inView("check.q.otherPhone");
    await answer(page, "check.q.otherPhone", "check.a.otherPhoneNo");
    await inView("check.f.phone");
    await button(page, "check.previous").click();
    await answer(page, "check.q.otherPhone", "check.a.otherPhoneUnknown");
    await inView("check.f.dropsUnknown");
    await close();
  });
});

/** Serial numbers, address and name of the demo pairs. */
const PRIVATE = /D499MQFGQ1|TH54W71MW1|H6NDJ2HGJQH|H2S377V7HL|([0-9A-F]{2}[:-]){5}[0-9A-F]{2}/i;

/** Every text put on a canvas from now on. Pixels would not tell. */
async function recordDrawing(page: Page): Promise<() => Promise<string>> {
  await page.evaluate(() => {
    const w = window as unknown as { drawn: string[] };
    w.drawn = [];
    const { fillText } = CanvasRenderingContext2D.prototype;
    CanvasRenderingContext2D.prototype.fillText = function (text, ...rest) {
      w.drawn.push(text);
      return fillText.call(this, text, ...rest);
    };
  });
  return () => page.evaluate(() => (window as unknown as { drawn: string[] }).drawn.join("\n"));
}

describe("Quality card", () => {
  it.each(["tb", "huilian", "hr", "bluetrum"] as Demo[])("draws no serial number or address (%s)", async (demo) => {
    const { page, close } = await openStudio({ demo, tab: "identity" });
    const drawn = await recordDrawing(page);
    await row(page, titleOf("card")).click();
    const picture = page.locator("img[src^='blob:']");
    await picture.waitFor();
    const text = await drawn();
    expect(text).toContain(EN["qc.badgeDemo"]);
    expect(text).not.toMatch(PRIVATE);
    expect(await picture.getAttribute("alt")).not.toMatch(PRIVATE);
    await close();
  });
});

describe("Technical details", () => {
  it("shows names and numbers of the firmware only with the switch on", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "identity/details" });
    const main = page.locator("main");
    await heading(page, titleOf("details")).waitFor();
    expect(await main.innerText()).not.toMatch(TECHNICAL);
    await page.getByRole("switch", { name: EN["device.details.techTitle"] }).click();
    await expect.poll(() => main.innerText(), until).toMatch(TECHNICAL);
    await close();
  });

  it("cuts off no long version name on the smallest phone", async () => {
    // The card hides what sticks out, so the page itself never gets wider.
    const { page, close } = await openStudio({ demo: "hr", tab: "identity/details", width: 320, height: 700, touch: true });
    await page.getByRole("switch", { name: EN["device.details.techTitle"] }).click();
    await page.getByText(EN["device.details.handshake"], { exact: true }).waitFor();
    const widest = await page.locator("main dl *").evaluateAll((all) => Math.max(...all.map((e) => e.getBoundingClientRect().right)));
    expect(widest).toBeLessThanOrEqual(320);
    await close();
  });
});

describe("Serial numbers of HR earbuds", () => {
  it("keeps what was typed into the other fields when one is saved with Enter", async () => {
    const { page, close } = await openStudio({ demo: "hr", tab: "identity/serial" });
    const field = (key: MessageKey) => page.getByRole("textbox", { name: EN[key], exact: true });
    await field("common.case").fill("CASE000001");
    await field("device.serial.left").fill("LEFT000001");
    await field("device.serial.right").fill("RIGHT00001");
    await field("device.serial.left").press("Enter");
    // Case and right are not written yet, and not lost either.
    await expect.poll(async () => [
      await field("common.case").inputValue(),
      await field("device.serial.left").inputValue(),
      await field("device.serial.right").inputValue(),
    ], until).toEqual(["CASE000001", "LEFT000001", "RIGHT00001"]);
    await close();
  });
});

describe("Battery history", () => {
  it("lets a phone scroll across the chart", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "identity/battery", width: 390, height: 600, touch: true });
    const chart = page.locator("svg[role=img]").first();
    // Two hours of readings under the key this pair already uses.
    await page.waitForFunction(() => Object.keys(localStorage).some((k) => k.startsWith("airreps.batteryHistory.v1:")));
    await page.evaluate(() => {
      const key = Object.keys(localStorage).find((k) => k.startsWith("airreps.batteryHistory.v1:"))!;
      const now = Date.now();
      const points = Array.from({ length: 13 }, (_, i) => [now - (12 - i) * 600_000, 95 - i, 95 - 2 * i, 90, 0]);
      localStorage.setItem(key, JSON.stringify(points));
    });
    await page.reload();
    await connected(page).waitFor();
    await chart.waitFor();
    const box = (await chart.boundingBox())!;
    await swipe(page, { x: box.x + box.width / 2, y: box.y + box.height / 2 }, 0, -160);
    await expect.poll(() => page.evaluate(() => window.scrollY), until).toBeGreaterThan(60);
    await close();
  });
});

describe("Lab", () => {
  it("asks before it stops a running read, and keeps what was read", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "lab" });
    const running = page.locator("[data-dump-running]");
    const dialog = page.getByRole("dialog", { name: EN["lab.leave.title"] });
    await page.getByRole("radio", { name: /8 MB/ }).click();
    await button(page, "lab.dumpBtn", { size: "8 MB" }).click();
    await running.waitFor();

    const controls = page.getByRole("tab").filter({ hasText: EN["tabs.controls"] }).first();
    await controls.click();
    await dialog.waitFor();
    // Over the whole page, not caught inside the card that opened it.
    const backdrop = await dialog.locator("..").boundingBox();
    expect(backdrop).toMatchObject({ x: 0, y: 0, height: page.viewportSize()!.height });
    await button(page, "lab.leave.stay").click();
    await expect.poll(() => dialog.count(), until).toBe(0);
    expect(page.url()).toContain("tab=lab");
    expect(await running.count()).toBe(1);

    await controls.click();
    await button(page, "lab.leave.stop").click();
    await expect.poll(() => page.url(), until).toContain("tab=controls");
    await page.goBack();
    await page.locator("[data-dump-outcome=cancelled] [data-dump-partial]").waitFor();
    expect(errors).toEqual([]);
    await close();
  });

  it("shows one tool at a time on a phone, and a read goes on meanwhile", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "lab", width: 360, height: 780, touch: true });
    const tool = (key: MessageKey) => page.getByRole("radio", { name: EN[key], exact: true });
    const running = page.locator("[data-dump-running]");
    await page.getByRole("radio", { name: /8 MB/ }).click();
    await button(page, "lab.dumpBtn", { size: "8 MB" }).click();
    await running.waitFor();
    for (const [key, title] of [
      ["lab.tool.values", "lab.nvkeyTitle"],
      ["lab.tool.packets", "lab.consoleTitle"],
    ] as const) {
      await tool(key).click();
      await page.getByText(EN[title], { exact: true }).waitFor();
      expect(await running.isVisible()).toBe(false);
      expect(await page.evaluate(() => document.documentElement.scrollHeight), title).toBeLessThanOrEqual(1700);
    }
    // Still reading, and still guarded.
    await page.getByRole("navigation", { name: EN["tabs.mobileNavAria"] }).getByText(EN["tabs.controls"], { exact: true }).click();
    await page.getByRole("dialog", { name: EN["lab.leave.title"] }).waitFor();
    await button(page, "lab.leave.stay").click();
    await tool("lab.tool.firmware").click();
    await running.waitFor();
    expect(errors).toEqual([]);
    await close();
  });

  it("asks on the Back button of the browser too", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "identity" });
    await page.getByRole("navigation", { name: EN["device.listAria"] }).getByText(EN["tabs.lab"], { exact: true }).click();
    await page.getByRole("radio", { name: /8 MB/ }).click();
    await button(page, "lab.dumpBtn", { size: "8 MB" }).click();
    await page.locator("[data-dump-running]").waitFor();
    await page.goBack().catch(() => {});
    await page.getByRole("dialog", { name: EN["lab.leave.title"] }).waitFor();
    expect(page.url()).toContain("tab=lab");
    await button(page, "lab.leave.stop").click();
    await expect.poll(() => page.url(), until).toContain("tab=identity");
    await row(page, titleOf("details")).waitFor();
    await close();
  });
});
