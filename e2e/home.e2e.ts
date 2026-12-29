import { afterAll, beforeAll, describe, expect, it } from "vitest";
import type { Page } from "playwright-core";
import { COMMUNITY_FIRMWARES } from "../src/lib/models";
import { MESSAGES } from "../src/testing/messages";
import "../src/testing/setup";
import { fake, withBluetooth } from "./bluetooth";
import { connected, openStudio, startBrowser, stopBrowser, swipe, type Demo } from "./harness";
import { atRest, problems } from "./layout";

beforeAll(startBrowser);
afterAll(stopBrowser);

const DEMOS = ["tb", "huilian", "hr", "bluetrum"] as const satisfies readonly Demo[];
const PHONE = { width: 390, height: 844, touch: true } as const;

const TESTER_BUILD = COMMUNITY_FIRMWARES.find((f) => f.tester)!.id;

/** How far down the first thing to change is, without scrolling. */
const firstControl = (page: Page) =>
  page.evaluate(() => {
    const controls = document.querySelectorAll(
      "main .setting-item :is([role=radio], [role=switch], input, select, button), main .list-row, main .notice button",
    );
    return Math.min(...[...controls].map((el) => el.getBoundingClientRect()).filter((r) => r.height > 1).map((r) => r.top));
  });

/** Opens every page of Controls in turn, the way a person does, and calls `look` on each. */
async function eachControlsPage(page: Page, look: (name: string) => Promise<void>): Promise<void> {
  // From 1024 px on the list stays next to the page.
  const beside = page.viewportSize()!.width >= 1024;
  const links = page.locator(beside ? "main .side-link" : "main .list-row");
  await links.first().waitFor();
  const count = await links.count();
  expect(count).toBeGreaterThan(1);
  for (let i = 0; i < count; i++) {
    const list = page.url();
    await links.nth(i).click();
    await page.locator("main .subpage").getByRole("heading", { level: 1 }).waitFor();
    // Setups are the one page without a setting.
    await page.locator("main .setting-item, main .subpage button.list-row").first().waitFor();
    await atRest(page);
    await look(new URL(page.url()).searchParams.get("section") ?? "");
    if (!beside) {
      await page.goBack();
      await links.first().waitFor();
      expect(page.url()).toBe(list);
    }
  }
}

/** The sections are tabs in the header on a computer and a bar at the bottom on a phone. */
const sections = (page: Page) => page.locator("[role=tab], .mobile-tabbar button").filter({ visible: true });
const section = (page: Page, name: "Home" | "Controls") => sections(page).filter({ hasText: name });

it("shows Home from the top after connecting, also in a low window", async () => {
  const { page, close } = await openStudio({ demo: "tb", width: 844, height: 390 });
  await page.locator("main .stage").waitFor();
  await page.locator(".studio-start").waitFor({ state: "detached" });
  await atRest(page);
  expect(await page.evaluate(() => scrollY)).toBe(0);
  expect(await page.getByRole("heading", { level: 1 }).evaluate((el) => el.getBoundingClientRect().top)).toBeGreaterThan(50);
  await close();
});

describe.each(DEMOS)("Home and Controls on %s", (demo) => {
  describe.each([
    [320, 700, ["en-US", "zh-CN", "de-DE"]],
    [360, 740, ["en-US", "ru-RU"]],
    [390, 844, ["en-US", "zh-CN", "de-DE", "es-ES", "ru-RU"]],
    [768, 1024, ["en-US"]],
    [1024, 768, ["en-US"]],
    [1440, 900, ["en-US", "zh-CN"]],
  ])("at %i px", (width, height, locales) => {
    it.each(locales)("are complete and in plain words in %s", { timeout: 120_000 }, async (locale) => {
      const phone = width < 640;
      const { page, errors, close } = await openStudio({ query: `demo=${demo}`, width, height, touch: phone, locale });
      const found: Record<string, string[]> = {};
      const look = async (name: string) => {
        const list = await problems(page, phone);
        if (list.length) found[name] = list;
      };
      await page.locator("main .stage").waitFor();
      await atRest(page);
      await look("home");

      await sections(page).nth(1).click();
      await page.locator("main [role=search]").waitFor();
      await atRest(page);
      await look("controls");
      await eachControlsPage(page, async (name) => {
        await look(name);
        const top = await firstControl(page);
        // Expert settings explain themselves first.
        if (phone && top >= (name === "expert" ? 320 : 220)) (found[name] ??= []).push(`first control ${Math.round(top)} px down`);
      });
      expect(found).toEqual({});
      expect(errors).toEqual([]);
      await close();
    });
  });

  it("shows the whole noise mode without scrolling on a small phone", async () => {
    const { page, close } = await openStudio({ demo, width: 390, height: 700, touch: true });
    const modes = page.getByRole("radiogroup", { name: "Noise mode" });
    await modes.waitFor();
    await atRest(page);
    const box = (await modes.boundingBox())!;
    const bar = (await section(page, "Home").boundingBox())!;
    expect(box.y).toBeGreaterThan(0);
    expect(box.y + box.height).toBeLessThan(bar.y);
    await close();
  });

  it("changes nothing when a phone scrolls across a slider", { timeout: 120_000 }, async () => {
    const { page, close } = await openStudio({ demo, tab: "controls", ...PHONE });
    let sliders = 0;
    await eachControlsPage(page, async (name) => {
      if (name === "hearing") {
        await page.locator("main").getByRole("switch").first().click();
        await page.locator("main input[type=range]").first().waitFor();
      }
      const all = page.locator("main input[type=range]");
      for (let i = 0; i < (await all.count()); i++) {
        const slider = all.nth(i);
        if (await slider.isDisabled()) continue;
        sliders++;
        await slider.evaluate((el) => el.scrollIntoView({ block: "center" }));
        const before = await slider.inputValue();
        const box = (await slider.boundingBox())!;
        // Away from the thumb, where a tap would move it.
        const at = Number(before) > (Number(await slider.getAttribute("max")) + Number(await slider.getAttribute("min"))) / 2 ? 0.2 : 0.8;
        await swipe(page, { x: box.x + box.width * at, y: box.y + box.height / 2 }, 0, -160, 8);
        await page.waitForTimeout(350);
        expect(await slider.inputValue(), `${name}, slider ${i + 1}`).toBe(before);
      }
    });
    expect(sliders > 0).toBe(true);
    await close();
  });
});

describe("right after connecting", () => {
  it("has the picture of the earbuds before Home opens, and brings everything in together", async () => {
    const { page, errors, close } = await openStudio(withBluetooth({ device: "windows" }));
    await page.locator("[data-connect]").waitFor();
    const early: string[] = [];
    page.on("request", (r) => r.url().includes("/buds/") && early.push(new URL(r.url()).pathname));
    await fake.set(page, { openMs: 1_500 });
    await page.locator("[data-connect]").click();
    await expect.poll(() => early).toContain("/buds/pro.webp");
    expect(await page.locator(".stage").count()).toBe(0);
    await page.locator(".stage").waitFor({ timeout: 30_000 });
    const entrance = (part: string) => page.locator(part).evaluate((el) => getComputedStyle(el).animationName);
    expect(await entrance(".home-tiles")).toBe(await entrance(".stage"));
    expect(errors).toEqual([]);
    await close();
  });

  it.each([
    ["en", "en-US"],
    ["zh", "zh-CN"],
  ] as const)("says in plain words when they do not answer a tap (%s)", async (lang, locale) => {
    const { page, close } = await openStudio({ ...PHONE, locale, ...withBluetooth({ device: "android" }) });
    await page.locator("[data-connect]").click();
    await page.locator("main .tile").first().waitFor({ timeout: 30_000 });
    await page.locator("main .tile").first().tap();
    await page.getByText(MESSAGES[lang]["session.noAnswer"]).first().waitFor({ timeout: 20_000 });
    expect(await page.locator("body").innerText()).not.toMatch(/RACE|timed out/);
    await close();
  });
});

describe("Home and Controls", () => {
  it("show one state for one setting", async () => {
    const { page, close } = await openStudio({ demo: "tb", ...PHONE });
    const game = page.getByRole("switch", { name: "Game mode" });
    expect(await game.getAttribute("aria-checked")).toBe("false");
    await game.click();
    await expect.poll(() => game.getAttribute("aria-checked")).toBe("true");
    await section(page, "Controls").click();
    await page.getByRole("button", { name: /Listening and wearing/ }).click();
    await expect.poll(() => game.getAttribute("aria-checked")).toBe("true");
    await game.click();
    await expect.poll(() => game.getAttribute("aria-checked")).toBe("false");

    // Back goes the way we came, and the earbuds stay connected.
    await page.goBack();
    await page.getByRole("button", { name: /Listening and wearing/ }).waitFor();
    await page.goBack();
    await page.locator("main .stage").waitFor();
    expect(await game.getAttribute("aria-checked")).toBe("false");
    expect(await connected(page).isVisible()).toBe(true);
    await close();
  });

  it("switch on a tap anywhere on the tile or the words of a row", async () => {
    const { page, close } = await openStudio({ demo: "tb", ...PHONE });
    const state = (name: string) => page.getByRole("switch", { name }).getAttribute("aria-checked");
    for (const on of ["true", "false"]) {
      await page.locator("main .tile").getByText("Game mode", { exact: true }).tap();
      await expect.poll(() => state("Game mode")).toBe(on);
    }
    // The switch itself still counts once.
    await page.getByRole("switch", { name: "Game mode" }).tap();
    await expect.poll(() => state("Game mode")).toBe("true");

    await section(page, "Controls").click();
    await page.getByRole("button", { name: /Noise control/ }).click();
    const before = await state("Adaptive ANC");
    // Studio ignores the second tap of a double tap, and this one may be on the same spot.
    await page.waitForTimeout(450);
    await page.locator("main .setting").getByText("Adaptive ANC", { exact: true }).tap();
    await expect.poll(() => state("Adaptive ANC")).toBe(before === "true" ? "false" : "true");
    await close();
  });

  it("take the last of several quick taps, and show which one is on its way", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", ...PHONE });
    const modes = page.getByRole("radiogroup", { name: "Noise mode" });
    const mode = (name: string) => modes.getByRole("radio", { name });
    await mode("ANC").waitFor();
    const seen = await modes.evaluate(async (group) => {
      const button = (name: string) =>
        [...group.querySelectorAll<HTMLElement>("[role=radio]")].find((b) => b.textContent === name)!;
      const look = async () => {
        // Drawn already, and before the earbuds have answered.
        await Promise.resolve();
        const spinner = group.querySelector(".spin")?.closest("[role=radio]")?.textContent;
        return [group.querySelector("[aria-checked=true]")?.textContent, spinner];
      };
      const all = [];
      for (const name of ["Transparency", "Off"]) {
        button(name).click();
        all.push(await look());
      }
      return all;
    });
    // The box stays on the mode the earbuds have, the spinner is where it was tapped.
    expect(seen).toEqual([
      ["ANC", "Transparency"],
      ["ANC", "Off"],
    ]);
    await expect.poll(() => mode("Off").getAttribute("aria-checked")).toBe("true");
    await expect.poll(() => modes.getAttribute("aria-busy")).toBeNull();
    expect(await mode("Off").getAttribute("aria-checked")).toBe("true");
    expect(errors).toEqual([]);
    await close();
  });

  it("save an expert setting as soon as it is let go", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls", ...PHONE });
    const expert = page.getByRole("button", { name: /Expert settings/ });
    await expert.click();
    const level = page.locator('[data-control="fineLevel"]').getByRole("slider", { name: "Transparency" });
    const delay = page.locator('[data-control="soundDelay"]');
    await level.focus();
    await page.keyboard.press("ArrowLeft");
    await delay.getByRole("radio", { name: "Low", exact: true }).tap();
    await expect.poll(() => delay.getByRole("slider", { name: "Normal" }).inputValue()).toBe("120");
    await delay.getByRole("slider", { name: "In game mode" }).focus();
    await page.keyboard.press("ArrowRight");
    await expect.poll(() => delay.locator("[aria-checked=true]").count()).toBe(0);

    // The page is read from the earbuds again when it opens.
    await page.goBack();
    await expert.click();
    await expect.poll(() => level.inputValue()).toBe("-0.5");
    await expect.poll(() => delay.getByRole("slider", { name: "In game mode" }).inputValue()).toBe("85");
    expect(await delay.getByRole("slider", { name: "Normal" }).inputValue()).toBe("120");
    await close();
  });

  it("say nothing when the demo ends in the middle of a change", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", ...PHONE });
    await page.getByRole("radiogroup", { name: "Noise mode" }).waitFor();
    await page.getByRole("button", { name: "More" }).click();
    const leave = page.getByRole("menuitem", { name: /demo/i });
    await leave.waitFor();
    await page.evaluate(() => {
      const mode = [...document.querySelectorAll<HTMLElement>("main [role=radio]")].find((b) => b.textContent === "Transparency");
      mode!.click();
    });
    await leave.click();
    await page.locator("main .stage").waitFor({ state: "detached" });
    // Long enough for the change to give up.
    await page.waitForTimeout(1500);
    expect(await page.getByRole("alert").count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });

  it("say how much a search found, once the typing stops", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls", width: 1440, height: 900 });
    const search = page.getByRole("textbox", { name: "Find a setting" });
    const told = () => page.locator("[role=search] [role=status]").innerText();
    expect(await told()).toBe("");
    await search.fill("siri");
    await expect.poll(told).toBe("Results: 3");
    await search.fill("sirr");
    await expect.poll(told).toMatch(/^Nothing found/);
    expect(await page.locator("[role=status]", { hasText: "Nothing found" }).count()).toBe(1);
    // What was heard last has to be true again.
    await search.press("Backspace");
    await expect.poll(told).toBe("Results: 3");
    await search.fill("");
    await expect.poll(told).toBe("");
    await close();
  });

  it("lead from search to a page and to the other sections", async () => {
    const { page, close } = await openStudio({ demo: "huilian", tab: "controls", ...PHONE });
    const search = page.getByRole("textbox", { name: "Find a setting" });
    const first = page.locator("main .list-row").first();
    await search.fill("hearing");
    await expect.poll(() => first.innerText()).toContain("Hearing help");
    await first.click();
    await page.getByRole("heading", { name: "Hearing help" }).waitFor();
    await page.goBack();
    await search.fill("bass");
    await expect.poll(() => first.innerText()).toContain("Sound");
    await first.click();
    await expect.poll(() => page.url()).toContain("tab=eq");
    await close();
  });

  it("lead from search to the features the iPhone shows and the earbuds don't have", async () => {
    const { page, close } = await openStudio({ demo: "705.59-ultra", tab: "controls", ...PHONE });
    await page.getByRole("textbox", { name: "Find a setting" }).fill("hearing test");
    const row = page.locator("main .list-row");
    // Below it is what Studio has instead: tuning the sound to your own hearing.
    await expect
      .poll(() => row.allInnerTexts())
      .toEqual([
        expect.stringMatching(/Hearing Test\s+iPhone features these earbuds do not have/),
        expect.stringMatching(/^Sound\s/),
      ]);
    await row.first().click();
    await page.getByRole("heading", { name: "What this pair supports" }).waitFor();
    await page.getByText("The earbuds never send what it waits for.").waitFor();
    // The rows have the names of what they open.
    expect(await page.locator("main").innerText()).toMatch(/Pause when removed[\s\S]*Tune to my hearing/);
    await close();
  });

  it("find a setting by the word for it and light it up", async () => {
    for (const [width, height] of [
      [390, 844],
      [1440, 900],
    ]) {
      const { page, close } = await openStudio({ demo: "tb", tab: "controls", width, height });
      const search = page.getByRole("textbox", { name: "Find a setting" });
      const results = page.locator("main .list-row");
      await search.fill("siri");
      await expect.poll(() => results.allInnerTexts().then((all) => all.join())).toContain("Hey Siri");
      await search.fill("delay");
      const delay = results.filter({ hasText: "Sound delay" });
      await expect.poll(() => delay.count()).toBe(1);
      expect(await results.filter({ hasText: "Siri" }).count()).toBe(0);
      await delay.click();
      const row = page.locator('[data-control="soundDelay"]');
      await row.waitFor();
      expect(page.url()).toContain("section=expert");
      await expect
        .poll(() => row.evaluate((el) => el.getBoundingClientRect().top < innerHeight && el.getBoundingClientRect().bottom > 0))
        .toBe(true);
      await close();
    }
  });

  it.each([320, 390])("give the sliders of one page the same length at %i px, whatever the words at their ends", async (width) => {
    const { page, close } = await openStudio({ demo: "hr", tab: "controls/noise", width, height: 844, touch: true });
    const sliders = page.locator("main input[type=range]");
    await sliders.nth(1).waitFor();
    const widths = await sliders.evaluateAll((all) => all.map((el) => Math.round(el.getBoundingClientRect().width)));
    expect(new Set(widths).size).toBe(1);
    expect(widths[0]).toBeGreaterThan(150);
    await close();
  });

  it("show two ears that are set differently as two, also later", async () => {
    const { page, errors, close } = await openStudio({ demo: "huilian", tab: "controls/hearing", ...PHONE });
    const separate = page.getByRole("switch", { name: "Set each ear separately" });
    await page.locator("main").getByRole("switch").first().click();
    await separate.waitFor();
    await separate.click();
    const tones = page.getByRole("slider", { name: /Tone/ });
    await expect.poll(() => tones.count()).toBe(2);
    await tones.first().focus();
    for (let i = 0; i < 4; i++) await page.keyboard.press("ArrowRight");
    await expect.poll(async () => (await tones.first().inputValue()) !== (await tones.last().inputValue())).toBe(true);
    await page.waitForTimeout(500);
    await page.locator("main").getByRole("button", { name: "Controls", exact: true }).tap();
    await page.locator("main .list-row").filter({ hasText: "Hearing help" }).tap();
    await separate.waitFor();
    await expect.poll(() => separate.getAttribute("aria-checked")).toBe("true");
    expect(await tones.count()).toBe(2);
    expect(errors).toEqual([]);
    await close();
  });

  it("change both earbuds with one choice, and show each on its own", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/touch", ...PHONE });
    const side = (name: string) => page.getByRole("radiogroup", { name: "Which earbud" }).getByRole("radio", { name });
    const twice = page.getByRole("combobox", { name: "Press twice" });
    const chosen = () => twice.evaluate((el: HTMLSelectElement) => el.selectedOptions[0].text);
    // This pair skips forward on one side and back on the other: "Both" can't name one of them.
    expect(await side("Left").getAttribute("aria-checked")).toBe("true");
    const left = await chosen();
    await side("Right").click();
    expect(await chosen()).not.toBe(left);
    await side("Both").click();
    expect(await chosen()).toBe("Left and right differ");

    await twice.selectOption({ label: "Play or pause" });
    await expect.poll(chosen).toBe("Play or pause");
    for (const name of ["Left", "Right"]) {
      await side(name).click();
      await expect.poll(chosen).toBe("Play or pause");
    }
    await close();
  });

  it("show the chosen option brighter than the others, also right after a tap", async () => {
    const { page, close } = await openStudio({ demo: "tb", ...PHONE });
    const mode = (name: string) => page.getByRole("radiogroup", { name: "Noise mode" }).getByRole("radio", { name });
    const color = (name: string) => mode(name).evaluate((el) => getComputedStyle(el).color);
    const [chosen, other] = [await color("ANC"), await color("Transparency")];
    expect(chosen).not.toBe(other);
    await mode("Transparency").tap();
    await expect.poll(() => color("Transparency")).toBe(chosen);
    await expect.poll(() => color("ANC")).toBe(other);
    await close();
  });

  it("show setting numbers only to people who ask for them", async () => {
    for (const on of [false, true]) {
      const { page, close } = await openStudio({
        demo: "tb",
        tab: "controls/touch",
        storage: on ? { "airreps.tech": "1" } : {},
      });
      await page.locator("main .setting-item").first().waitFor();
      expect(await page.getByText(/^Settings? \d/).count() > 0).toBe(on);
      await close();
    }
  });

  it("open the panel of a setting over the whole screen", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/devices", ...PHONE });
    await page.getByRole("button", { name: "See what it looks like" }).click();
    const panel = page.getByRole("dialog");
    await panel.waitFor();
    await atRest(page);
    const box = (await panel.boundingBox())!;
    expect([box.x, box.width, box.y + box.height]).toEqual([0, PHONE.width, PHONE.height]);
    await page.goBack().catch(() => {});
    await expect.poll(() => panel.count()).toBe(0);
    expect(page.url()).toContain("section=devices");
    await close();
  });

  it("close a panel that is pulled down by its header", async () => {
    const { page, close } = await openStudio({ demo: "tb", ...PHONE });
    await page.locator("main .battery-row").click();
    const panel = page.getByRole("dialog");
    await panel.waitFor();
    await atRest(page);
    const open = (await panel.boundingBox())!;
    const pull = (px: number, steps: number) => swipe(page, { x: 120, y: open.y + 40 }, 0, px, steps);
    // A little is not meant: it slides back.
    await pull(40, 30);
    await atRest(page);
    expect((await panel.boundingBox())!.y).toBe(open.y);
    await pull(200, 12);
    await expect.poll(() => panel.count()).toBe(0);
    expect(page.url()).not.toContain("tab=");
    await close();
  });
});

describe("The keyboard focus", () => {
  const focused = (page: Page) =>
    page.evaluate(() => {
      const el = document.activeElement!;
      return el.getAttribute("aria-label") ?? el.textContent!.trim();
    });
  const press = async (page: Page, setting: string, name: string | RegExp) => {
    const button = page.locator(setting).getByRole("button", { name });
    await button.focus();
    await page.keyboard.press("Enter");
  };

  it.each([
    [390, 844],
    [1440, 900],
  ])("goes along from Home into a section, and back to what was pressed, at %i px", async (width, height) => {
    const { page, close } = await openStudio({ demo: "tb", width, height });
    const lost = () => page.evaluate(() => document.activeElement === document.body);
    for (const id of ["home-sound", "home-firmware"]) {
      const card = page.locator(`#${id}`);
      await card.focus();
      await page.keyboard.press("Enter");
      await card.waitFor({ state: "detached" });
      await expect.poll(lost, { message: `into ${id}` }).toBe(false);
      await page.goBack();
      await card.waitFor();
      await expect.poll(() => card.evaluate((el) => el === document.activeElement), { message: `back to ${id}` }).toBe(true);
    }
    await close();
  });

  it("goes back to the row of Device that was pressed on a phone", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "identity", width: 390, height: 844 });
    const row = page.locator("#device-battery");
    await row.focus();
    await page.keyboard.press("Enter");
    const back = page.getByRole("button", { name: "Back", exact: true });
    await back.focus();
    await page.keyboard.press("Enter");
    await row.waitFor();
    await expect.poll(() => row.evaluate((el) => el === document.activeElement)).toBe(true);
    await close();
  });

  it("goes into a panel when it opens, and back when it closes", async () => {
    const { page, close } = await openStudio({ demo: "tb" });
    const row = page.locator("main .battery-row");
    await row.focus();
    await page.keyboard.press("Enter");
    const inPanel = () => page.evaluate(() => Boolean(document.activeElement?.closest("[role=dialog]")));
    await expect.poll(inPanel).toBe(true);
    await page.keyboard.press("Tab");
    expect(await focused(page)).toBe("Close");
    await page.keyboard.press("Escape");
    await expect.poll(() => row.evaluate((el) => el === document.activeElement)).toBe(true);
    await close();
  });

  it("stays in the setting when its button has nothing left to do", async () => {
    const { page, close } = await openStudio({ demo: "bluetrum", tab: "controls/expert" });
    const microphone = '[data-control="callMicrophone"]';
    await page.locator(`${microphone} input[type=range]`).first().focus();
    await page.keyboard.press("ArrowRight");
    await press(page, microphone, "Apply");
    await expect.poll(() => page.locator(microphone).getByRole("button", { name: "Apply" }).isDisabled()).toBe(true);
    await expect
      .poll(() => page.locator(microphone).evaluate((el) => el.contains(document.activeElement)))
      .toBe(true);
    await close();
  });

  it("does not land on the button that starts the fit test", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "controls/expert" });
    // Pressing twice by accident must not start a test that may drop the connection.
    await press(page, '[data-control="fitTest"]', "Start the fit test");
    await expect.poll(() => focused(page)).toBe("Cancel");
    await page.keyboard.press("Enter");
    await expect.poll(() => focused(page)).toBe("Start the fit test");
    expect(errors).toEqual([]);
    await close();
  });

  it("stays in the setting when its button goes away", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/touch" });
    const strength = page.locator(".setting-item").filter({ hasText: "How hard to press" });
    const slider = strength.locator("input[type=range]");
    await slider.focus();
    await page.keyboard.press("ArrowLeft");
    const before = await strength.locator("output").innerText();
    const back = strength.getByRole("button", { name: /Back to the standard/ });
    // Faster than the earbuds: the right one is still being written.
    await back.focus();
    await page.keyboard.press("Enter");
    await expect.poll(() => back.count()).toBe(0);
    await expect.poll(() => focused(page)).toBe(await slider.getAttribute("aria-label"));
    expect(await strength.locator("output").innerText()).not.toBe(before);
    await close();
  });

  it("lands on the setting that search found, and back on the page it left", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls", width: 390, height: 844 });
    await page.getByRole("textbox", { name: "Find a setting" }).fill("siri");
    const result = page.locator("main .list-row").filter({ hasText: "Hey Siri" });
    await result.focus();
    await page.keyboard.press("Enter");
    await expect.poll(() => focused(page)).toBe("Hey Siri");
    expect(page.url()).toContain("section=calls");
    // Back at what was found, with the words still there to change.
    await page.goBack();
    await expect.poll(() => focused(page)).toContain("Hey Siri");
    expect(await page.getByRole("textbox", { name: "Find a setting" }).inputValue()).toBe("siri");
    await page.getByRole("button", { name: "Clear search" }).click();

    // Without a search it is the page that was left.
    await page.locator("main .list-row").filter({ hasText: "Taps and presses" }).click();
    await page.locator("main .setting-item").first().waitFor();
    await page.goBack();
    await expect.poll(() => focused(page)).toContain("Taps and presses");
    await close();
  });

  it("stays on the setting that was found while the page around it is still read", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls", width: 390, height: 600 });
    await page.getByRole("textbox", { name: "Find a setting" }).fill("delay");
    await page.locator("main .list-row").filter({ hasText: "Sound delay" }).click();
    const delay = page.locator('[data-control="soundDelay"]');
    await delay.locator("input[type=range]").first().waitFor();
    await page.waitForTimeout(600);
    expect(await delay.evaluate((el) => el.contains(document.activeElement))).toBe(true);
    const { top, height } = await delay.evaluate((el) => ({ top: el.getBoundingClientRect().top, height: innerHeight }));
    expect(top).toBeGreaterThan(0);
    expect(top).toBeLessThan(height / 2);
    await close();
  });

  it("goes on to what comes next when a notice is put away", async () => {
    const { page, close } = await openStudio({
      query: "demo=865.10",
      storage: { "airreps.testerResult": JSON.stringify({ buildId: TESTER_BUILD, at: Date.now() }) },
    });
    const notices = page.locator("[data-attention]");
    await notices.first().waitFor();
    // One at a time; the rest is behind a button.
    expect(await notices.count()).toBe(1);
    await page.getByRole("button", { name: /more/ }).click();
    expect(await notices.count()).toBe(2);
    for (const next of ["Open Firmware", "ANC"]) {
      await notices.first().getByRole("button", { name: "Hide" }).focus();
      await page.keyboard.press("Enter");
      await expect.poll(() => focused(page)).toBe(next);
    }
    expect(await notices.count()).toBe(0);

    // Still put away after a look at another section.
    await section(page, "Controls").click();
    await page.locator("main [role=search]").waitFor();
    await section(page, "Home").click();
    await page.locator("main .stage").waitFor();
    expect(await notices.count()).toBe(0);
    await close();
  });
});
