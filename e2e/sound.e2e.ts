import { afterAll, beforeAll, describe, expect, it } from "vitest";
import type { Page } from "playwright-core";
import { encodeSound } from "../src/lib/eqShare";
import { createDefaultBands } from "../src/lib/peq";
import { connected, openStudio, startBrowser, stopBrowser, swipe, type Demo, type Studio } from "./harness";

beforeAll(startBrowser);
afterAll(stopBrowser);

const card = (page: Page) => page.getByRole("region", { name: "Your curve" });
const state = (page: Page) => card(page).getByRole("status").first();
const curve = (page: Page) => card(page).locator("svg[role=img] path[fill=none]").getAttribute("d");
const gains = (page: Page) =>
  page.locator("[role=slider][aria-orientation=vertical]").evaluateAll((all) => all.map((el) => el.getAttribute("aria-valuenow")));
const tenBands = (page: Page) => page.getByRole("radio", { name: "All 10 bands" }).click();
const original = (page: Page) => page.locator(".action-bar").getByRole("button", { name: /original|my sound/i });
/** Highest and lowest point of the drawn curve; the same when it is flat. */
const isFlat = (d: string | null) => new Set([...d!.matchAll(/,([\d.]+)/g)].map((m) => m[1])).size === 1;

/** Demo earbuds with a fault that the app has no switch for. */
async function openFaulty(fault: "liveEqRefused" | "peerConnected"): Promise<Studio> {
  const studio = await openStudio({ tab: "eq" });
  const { page } = studio;
  let found = 0;
  await page.context().route("**/assets/*.js", async (route) => {
    const response = await route.fetch();
    const body = (await response.text()).replace(new RegExp(`("${fault}",\\s*)!([01])`, "g"), (_, name: string, is: string) => {
      found++;
      return `${name}!${1 - Number(is)}`;
    });
    await route.fulfill({ response, body });
  });
  await page.goto(`${new URL(page.url()).origin}/?demo=tb&tab=eq`, { waitUntil: "load" });
  await connected(page).waitFor({ timeout: 20_000 });
  expect(found, `"${fault}" in the built app`).toBeGreaterThan(0);
  await expect.poll(() => state(page).textContent()).toBe("Not on your earbuds");
  return studio;
}

describe("what the page says about the curve", () => {
  it("is true before, during and after a save, also from another section", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "eq" });
    await expect.poll(() => state(page).textContent()).toBe("Not on your earbuds");
    await page.getByRole("button", { name: "Try on earbuds" }).click();
    await expect.poll(() => state(page).textContent()).toBe("Trying it out");

    await page.getByRole("button", { name: "Save to slot 1" }).click();
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    const slot = page.getByRole("button", { name: "Play slot 1: Balanced" });
    await expect.poll(() => slot.getAttribute("aria-pressed")).toBe("true");

    for (const section of ["Home", "Sound"]) await page.getByRole("tab").filter({ hasText: section }).first().click();
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");

    // The owner is listening to it, so a change plays at once, and isn't called saved.
    await page.getByRole("slider", { name: "Bass" }).focus();
    await page.keyboard.press("ArrowRight");
    await expect.poll(() => state(page).textContent()).toBe("Trying it out");
    await slot.click();
    await expect.poll(() => state(page).textContent()).toBe("Not on your earbuds");
    expect(errors).toEqual([]);
    await close();
  });

  it("saves the sound that is on the page, also right after it was picked", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await page.getByRole("button", { name: "Built-in 5" }).waitFor();
    // The second tap comes when the page shows the pick, but has not worked out its curve yet.
    await page.evaluate(async () => {
      const button = (name: string) => [...document.querySelectorAll("main button")].find((b) => b.textContent!.startsWith(name)) as HTMLElement;
      button("Deep Bass").click();
      await null;
      button("Save").click();
    });
    await page.getByRole("button", { name: "Play slot 1: Deep Bass" }).waitFor();
    // What the slot holds was read back, and it is this curve.
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    await close();
  });

  it("asks before another sound in a slot is replaced", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await page.getByRole("button", { name: "Save to slot 1" }).click();
    await page.getByRole("button", { name: "Play slot 1: Balanced" }).waitFor();
    await page.getByRole("button", { name: "Deep Bass" }).click();
    await page.getByRole("button", { name: "Choose a slot" }).click();
    await page.getByRole("menuitem", { name: "Slot 1: Balanced" }).click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("button", { name: "Cancel" }).click();
    expect(await page.getByRole("button", { name: "Play slot 1: Balanced" }).count()).toBe(1);

    await page.getByRole("button", { name: "Choose a slot" }).click();
    await page.getByRole("menuitem", { name: "Slot 1: Balanced" }).click();
    await dialog.getByRole("button", { name: "Continue" }).click();
    await page.getByRole("button", { name: "Play slot 1: Deep Bass" }).waitFor();
    await close();
  });

  it("names what plays instead, and knows the saved curve again after another built-in sound", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "eq" });
    await card(page).getByText("Your earbuds play “Built-in 1” now.").waitFor();
    await page.getByRole("button", { name: "Save to slot 1" }).click();
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    await page.getByRole("button", { name: "Built-in 3" }).click();
    await card(page).getByText("Your earbuds play “Built-in 3” now.").waitFor();
    await page.getByRole("button", { name: "Play slot 1: Balanced" }).click();
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    expect(await card(page).getByText(/^Your earbuds play/).count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });

  it("says when a save reached one earbud only", async () => {
    const { page, close } = await openFaulty("peerConnected");
    await page.getByRole("button", { name: "Save to slot 1" }).click();
    await expect.poll(() => state(page).textContent()).toBe("On one earbud only");
    await close();
  });

  it.each(["Try on earbuds", "Save to slot 1"])("gives the earbuds their own sound back with Undo after %s", async (send) => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "eq" });
    const plays = (name: string) => page.getByRole("button", { name }).first().getAttribute("aria-pressed");
    await card(page).getByText("Your earbuds play “Built-in 1” now.").waitFor();
    await page.getByRole("button", { name: "Deep Bass" }).click();
    await page.getByRole("button", { name: send }).click();
    await expect.poll(() => state(page).textContent()).toMatch(/^(Trying it out|On your earbuds)$/);
    await page.getByRole("button", { name: "Undo" }).click();
    await expect.poll(() => plays("Built-in 1")).toBe("true");
    expect(await state(page).textContent()).not.toBe("Trying it out");
    expect(errors).toEqual([]);
    await close();
  });

  it("goes back to the sound that was tried before with Undo", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    const title = () => card(page).getByRole("heading").first().textContent();
    await card(page).getByText("Your earbuds play “Built-in 1” now.").waitFor();
    await page.getByRole("button", { name: "Deep Bass" }).click();
    await page.getByRole("button", { name: "Try on earbuds" }).click();
    await expect.poll(() => state(page).textContent()).toBe("Trying it out");
    await page.getByRole("button", { name: "Vocal Clarity" }).click();
    await expect.poll(() => state(page).textContent()).toBe("Trying it out");
    await page.getByRole("button", { name: "Undo" }).click();
    await expect.poll(title).toBe("Deep Bass");
    await expect.poll(() => state(page).textContent()).toBe("Trying it out");
    await close();
  });

  it("starts fresh when the curve kept in the browser is damaged", async () => {
    const { page, errors, close } = await openStudio({
      tab: "eq",
      storage: { "airreps.eq.v1": '{"name":"x","bands":[{"freq":null}]}', "airreps.eq.library.v1": "{" },
    });
    await expect.poll(() => card(page).getByRole("heading").first().textContent()).toBe("Balanced");
    expect(errors).toEqual([]);
    await close();
  });
});

describe("earbuds that refuse a temporary curve", () => {
  it("try it in slot 4, and get back what was there", async () => {
    const { page, errors, close } = await openFaulty("liveEqRefused");
    const slot4 = (name: string) => page.getByRole("button", { name: `Play slot 4: ${name}` });
    await page.getByRole("button", { name: "Deep Bass" }).click();
    await page.getByRole("button", { name: "Choose a slot" }).click();
    await page.getByRole("menuitem", { name: "Slot 4: Empty" }).click();
    await slot4("Deep Bass").waitFor();

    // Right after a save the next sound is sent by itself: that is the first refusal.
    await page.getByRole("button", { name: "Vocal Clarity" }).click();
    await page.getByText("Nothing was changed. Play some music on the earbuds and try again.").waitFor();
    await page.getByRole("button", { name: "Try on earbuds" }).click();
    const trySlot = page.getByRole("button", { name: "Try in slot 4" });
    await trySlot.click();
    await page.getByRole("dialog").getByRole("button", { name: "Continue" }).click();
    await slot4("Vocal Clarity").waitFor();
    await page.getByText("You are trying “Vocal Clarity” in slot 4.").waitFor();

    // Another try takes the place of the first one without a question: nothing gets lost by that.
    await page.getByRole("button", { name: "Energetic V" }).click();
    await trySlot.click();
    await slot4("Energetic V").waitFor();
    expect(await page.getByRole("dialog").count()).toBe(0);
    await page.getByRole("button", { name: "Go back" }).click();
    await slot4("Deep Bass").waitFor();
    await expect.poll(() => state(page).textContent()).toBe("Not on your earbuds");

    await page.getByRole("button", { name: "Vocal Clarity" }).click();
    await trySlot.click();
    await page.getByRole("dialog").getByRole("button", { name: "Continue" }).click();
    await page.getByRole("button", { name: "Keep it" }).click();
    await expect.poll(() => page.getByRole("button", { name: "Go back" }).count()).toBe(0);
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    await slot4("Vocal Clarity").waitFor();
    expect(errors).toEqual([]);
    await close();
  });
});

describe("the bar with Try and Save", () => {
  it("opens its slot menu above the message about the last save", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 390, height: 844, touch: true });
    await page.getByRole("button", { name: "Save to slot 1" }).tap();
    await page.getByText("“Balanced” is saved in slot 1").waitFor();
    await page.getByRole("button", { name: "Choose a slot" }).tap();
    await page.getByRole("menuitem", { name: "Slot 3: Empty" }).tap({ timeout: 2000 });
    await page.getByRole("button", { name: "Play slot 3: Balanced" }).waitFor();
    await close();
  });

  it("has one colour again after a tap", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 390, height: 844, touch: true });
    const save = page.getByRole("button", { name: "Save to slot 1" });
    await save.tap();
    await page.getByText("“Balanced” is saved in slot 1").waitFor();
    const colours = () => page.locator(".action-bar .btn-primary").evaluateAll((all) => new Set(all.map((el) => getComputedStyle(el).backgroundColor)).size);
    await expect.poll(colours).toBe(1);
    await close();
  });

  it("covers no slider in a low window", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 1280, height: 720 });
    const dock = page.locator(".action-dock");
    await dock.waitFor();
    const { bottom, top } = await dock.evaluate((el) => el.getBoundingClientRect());
    expect(Math.round(bottom)).toBeGreaterThanOrEqual(720);
    for (const name of ["Bass", "Voices", "Treble"]) {
      const slider = (await page.getByRole("slider", { name, exact: true }).boundingBox())!;
      expect(slider.y + slider.height, name).toBeLessThanOrEqual(top);
    }
    await tenBands(page);
    const knobs = page.locator("[role=slider][aria-orientation=vertical]");
    const middles = await knobs.evaluateAll((all) => all.map((el) => {
      const { top, height } = el.getBoundingClientRect();
      return top + height / 2;
    }));
    // At 0 dB a knob is in the middle.
    expect(Math.max(...middles)).toBeLessThan((await dock.boundingBox())!.y);
    await close();
  });

  it("stays in the window on a computer, next to the ten bands", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 1366, height: 700 });
    await tenBands(page);
    expect(await page.evaluate(() => document.documentElement.scrollHeight)).toBeGreaterThan(900);
    for (const top of [0, 200]) {
      await page.evaluate((y) => window.scrollTo(0, y), top);
      const bar = (await page.locator(".action-bar").boundingBox())!;
      expect(bar.y + bar.height).toBeLessThanOrEqual(700);
      expect(bar.y).toBeGreaterThan(500);
    }
    await close();
  });
});

describe("naming a sound", () => {
  it("asks in the middle of the screen, from the card, a slot and My sounds", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 390, height: 844, touch: true });
    const field = page.getByRole("textbox", { name: "Name" });
    const rename = async (to: string) => {
      await field.waitFor();
      // A dialog inside a card or a sheet would only cover that.
      const dim = await field.evaluate((el) => {
        const box = el.closest("[role=presentation]")!.getBoundingClientRect();
        return [box.top, box.left, box.width, box.height];
      });
      expect(dim).toEqual([0, 0, 390, 844]);
      await field.fill(to);
      await page.keyboard.press("Enter");
      await expect.poll(() => field.count()).toBe(0);
    };
    await page.getByRole("button", { name: "Rename" }).tap();
    // The whole name is selected, so typing replaces it.
    await field.waitFor();
    await page.keyboard.type("Evening");
    expect(await field.inputValue()).toBe("Evening");
    await rename("Evening");
    await expect.poll(() => card(page).getByRole("heading").first().textContent()).toBe("Evening");

    await page.getByRole("button", { name: "Save to slot 1" }).tap();
    await page.getByRole("button", { name: "More for Evening" }).tap();
    await page.getByRole("menuitem", { name: "Rename" }).tap();
    await rename("Late");
    await page.getByRole("button", { name: "Play slot 1: Late" }).waitFor();

    await page.getByRole("slider", { name: "Bass" }).focus();
    await page.keyboard.press("ArrowRight");
    await page.getByRole("button", { name: "Keep in My sounds" }).tap();
    await page.getByRole("button", { name: /^My sounds/ }).tap();
    const sheet = page.getByRole("dialog", { name: "My sounds" });
    await sheet.getByRole("button", { name: "More for Evening" }).tap();
    await sheet.getByRole("menuitem", { name: "Rename" }).tap();
    await rename("Night");
    await sheet.getByRole("button", { name: "More for Night" }).waitFor();
    await close();
  });
});

describe("Hold for original", () => {
  it("flattens the curve while it is held and brings it back", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await page.getByRole("button", { name: "Try on earbuds" }).click();
    await page.getByRole("button", { name: "Hold for original" }).waitFor();
    const before = await curve(page);
    const box = (await page.getByRole("button", { name: "Hold for original" }).boundingBox())!;
    await page.mouse.move(box.x + box.width / 2, box.y + box.height / 2);
    await page.mouse.down();
    await expect.poll(async () => isFlat(await curve(page))).toBe(true);
    expect(await state(page).textContent()).toBe("Original is playing");
    await page.waitForTimeout(300);
    await page.mouse.up();
    await expect.poll(() => curve(page)).toBe(before);
    expect(await state(page).textContent()).toBe("Trying it out");

    // A tap keeps the original on. Leaving the page brings the curve back by itself.
    await page.getByRole("button", { name: "Hold for original" }).click();
    await expect.poll(() => original(page).textContent()).toBe("Back to my sound");
    for (const section of ["Home", "Sound"]) await page.getByRole("tab").filter({ hasText: section }).first().click();
    await page.getByRole("button", { name: "Hold for original" }).waitFor();
    await expect.poll(() => curve(page)).toBe(before);
    await close();
  });

  it("ends with the next change of the curve, which plays at once", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "eq" });
    await page.getByRole("button", { name: "Try on earbuds" }).click();
    await page.getByRole("button", { name: "Hold for original" }).click();
    await expect.poll(() => state(page).textContent()).toBe("Original is playing");
    await page.getByRole("slider", { name: "Bass" }).focus();
    await page.keyboard.press("ArrowRight");
    await expect.poll(() => state(page).textContent()).toBe("Trying it out");
    expect(await original(page).textContent()).toBe("Hold for original");

    // The same with a stored sound, where changes do not follow by themselves.
    await page.getByRole("button", { name: "Save to slot 1" }).click();
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    await page.getByRole("button", { name: "Built-in 3" }).click();
    await page.getByRole("button", { name: /^Play slot 1/ }).click();
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    await page.getByRole("button", { name: "Hold for original" }).click();
    await expect.poll(() => state(page).textContent()).toBe("Original is playing");
    await page.getByRole("button", { name: "Deep Bass" }).click();
    await expect.poll(() => state(page).textContent()).toBe("Not on your earbuds");
    await card(page).getByText("Your earbuds play “My Balanced” now.").waitFor();
    expect(errors).toEqual([]);
    await close();
  });

  it("works with music from the browser, without earbuds", async () => {
    const { page, errors, close } = await openStudio({ tab: "eq" });
    const before = await curve(page);
    await page.getByRole("button", { name: "Hold for original" }).click();
    await page.getByRole("button", { name: "Back to my sound" }).waitFor();
    await expect.poll(async () => isFlat(await curve(page))).toBe(true);
    // Stopping the music ends the comparison too.
    await page.getByRole("button", { name: "Music" }).click();
    await expect.poll(() => curve(page)).toBe(before);
    expect(errors).toEqual([]);
    await close();
  });
});

describe("a finger on the ten bands", () => {
  it("scrolls the page over the bands and the graph and changes nothing", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 390, height: 844, touch: true });
    await tenBands(page);
    const before = await gains(page);
    expect(before).toHaveLength(10);
    const from = async (at: "graph" | "band") => {
      const target = at === "graph" ? card(page).locator("svg[role=img]") : page.getByRole("slider", { name: "Gain at 1k Hz" });
      const box = (await target.boundingBox())!;
      return { x: box.x + box.width / 2, y: box.y + box.height * 0.6 };
    };
    for (const at of ["band", "graph"] as const) {
      await page.evaluate(() => window.scrollTo(0, 0));
      await swipe(page, await from(at), 0, -200);
      await expect.poll(() => page.evaluate(() => window.scrollY), { message: at }).toBeGreaterThan(100);
    }
    expect(await gains(page)).toEqual(before);
    await close();
  });

  it("moves the selected band by its handle", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 390, height: 844, touch: true });
    await tenBands(page);
    const band = page.getByRole("slider", { name: "Gain at 1k Hz" });
    await band.tap();
    const before = Number(await band.getAttribute("aria-valuenow"));
    // The tap brings the band into view first, where it is not.
    const place = await page.evaluate(() => window.scrollY);
    const handle = (await band.locator("[data-handle]").boundingBox())!;
    await swipe(page, { x: handle.x + handle.width / 2, y: handle.y + handle.height / 2 }, 0, -40);
    await expect.poll(async () => Number(await band.getAttribute("aria-valuenow"))).toBeGreaterThan(before + 3);
    expect(await page.evaluate(() => window.scrollY)).toBe(place);
    await close();
  });
});

describe("editing by keyboard", () => {
  it("takes a typed frequency only when it is finished", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await tenBands(page);
    const field = page.getByLabel("Frequency");
    await field.click();
    await page.keyboard.press("Control+A");
    await page.keyboard.type("1000", { delay: 60 });
    expect(await field.inputValue()).toBe("1000");
    await page.keyboard.press("Enter");
    // The first band is at 1 kHz now, next to the one that always was.
    await expect.poll(() => page.getByRole("slider", { name: "Gain at 1k Hz" }).count()).toBe(2);
    await page.getByRole("button", { name: "Undo the last change" }).click();
    await expect.poll(() => field.inputValue()).toBe("32");
    await close();
  });
});

describe("the keyboard", () => {
  it("goes on from the button that takes the place of Try", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await page.getByRole("button", { name: "Try on earbuds" }).focus();
    await page.keyboard.press("Enter");
    await expect.poll(() => page.evaluate(() => document.activeElement?.textContent)).toBe("Hold for original");
    await page.getByRole("button", { name: "Save to slot 1" }).focus();
    await page.keyboard.press("Enter");
    await expect.poll(() => state(page).textContent()).toBe("On your earbuds");
    expect(await page.evaluate(() => document.activeElement?.getAttribute("aria-label"))).toBe("Save to slot 1");
    await close();
  });

  it("moves a band to its lowest, its highest and back to zero", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await tenBands(page);
    const band = page.getByRole("slider", { name: "Gain at 1k Hz" });
    await band.focus();
    for (const [key, gain] of [["Home", "-12"], ["End", "12"], ["0", "0"]]) {
      await page.keyboard.press(key);
      expect(await band.getAttribute("aria-valuenow")).toBe(gain);
    }
    await close();
  });
});

describe("sharing", () => {
  it("opens the same curve from the link, and replaces nothing before the owner says so", async () => {
    const first = await openStudio({ demo: "tb", tab: "eq" });
    await first.page.context().grantPermissions(["clipboard-read", "clipboard-write"]);
    await first.page.getByRole("button", { name: "Vocal Clarity" }).click();
    await first.page.getByRole("slider", { name: "Treble" }).focus();
    await first.page.keyboard.press("ArrowRight");
    await tenBands(first.page);
    const sent = await gains(first.page);
    await first.page.getByRole("button", { name: /Share or load a sound/ }).click();
    await first.page.getByRole("button", { name: "Copy the link" }).click();
    await first.page.getByText("Link copied").waitFor();
    const link = await first.page.evaluate(() => navigator.clipboard.readText());
    await first.close();
    expect(link).toContain("#eq=");

    const { page, errors, close } = await openStudio({ tab: "eq" });
    await page.goto(link);
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("heading", { name: "My Vocal Clarity" }).waitFor();
    // Nothing of it stays in the address, so a reload doesn't ask again.
    expect(page.url()).not.toContain("eq=eyJ");
    expect(new URL(page.url()).hash).toBe("");
    expect(await card(page).getByRole("heading").first().textContent()).toBe("Balanced");
    await dialog.getByRole("button", { name: "Use this sound" }).click();
    await expect.poll(() => card(page).getByRole("heading").first().textContent()).toBe("My Vocal Clarity");
    await tenBands(page);
    expect(await gains(page)).toEqual(sent);
    expect(errors).toEqual([]);
    await close();
  });

  it("keeps Back inside Studio after a link was opened", async () => {
    const code = encodeSound({ name: "Evening", bands: createDefaultBands([2, 1]), onTop: true, madeOn: null });
    const { page, close } = await openStudio({ tab: "eq" });
    const { origin } = new URL(page.url());
    await page.goto("about:blank");
    await page.goto(`${origin}/?demo=tb#eq=${code}`);
    await connected(page).waitFor({ timeout: 20_000 });
    await page.getByRole("dialog").getByRole("button", { name: "Use this sound" }).click();
    await expect.poll(() => card(page).getByRole("heading").first().textContent()).toBe("Evening");
    // One step back from Sound is Home, where the visitor arrived, and not the page before Studio.
    await page.goBack();
    await expect.poll(() => new URL(page.url()).search).toBe("?demo=tb");
    expect(await page.evaluate(() => history.state)).toMatchObject({ studio: true, index: 0, tab: "home" });
    expect(await connected(page).isVisible()).toBe(true);
    await close();
  });

  it("keeps what the curve is built on in a link made without earbuds", async () => {
    const { page, close } = await openStudio({ tab: "eq" });
    await page.context().grantPermissions(["clipboard-read", "clipboard-write"]);
    await page.getByRole("button", { name: /Share or load a sound/ }).click();
    await page.getByRole("button", { name: "Copy the link" }).click();
    await page.getByText("Link copied").waitFor();
    const link = new URL(await page.evaluate(() => navigator.clipboard.readText()));
    await page.goto(`${link.origin}/?demo=tb&tab=eq${link.hash}`);
    await connected(page).waitFor({ timeout: 20_000 });
    await page.getByRole("dialog").getByRole("button", { name: "Use this sound" }).click();
    await tenBands(page);
    await page.getByRole("switch", { name: "Build on the original sound", checked: true }).waitFor();
    await card(page).getByText("Shared with you").waitFor();
    await close();
  });

  it("opens the editor on earbuds that take no curve, and says what it is for", async () => {
    const code = encodeSound({ name: "Evening", bands: createDefaultBands([2, 1]), onTop: true, madeOn: null });
    const { page, close } = await openStudio({ demo: "hr", tab: "eq", width: 390, height: 844, touch: true });
    await page.evaluate((hash) => (window.location.hash = hash), `eq=${code}`);
    await page.getByRole("dialog").getByRole("button", { name: "Use this sound" }).tap();
    await page.getByRole("heading", { name: "Try curves in this browser" }).waitFor();
    await expect.poll(() => state(page).textContent()).toBe("Only in this browser");
    await page.getByRole("button", { name: "Close editor" }).tap();
    await expect.poll(() => card(page).count()).toBe(0);
    await close();
  });

  it("reads an equalizer file and says when it was made for something else", async () => {
    const { page, close } = await openStudio({ demo: "huilian", tab: "eq" });
    await page.getByRole("button", { name: /Share or load a sound/ }).click();
    const dialog = page.getByRole("dialog");
    await dialog.locator("textarea").fill("Preamp: -4 dB\nFilter 1: ON PK Fc 250 Hz Gain -3.0 dB Q 1.41");
    await dialog.getByText("Was it made for other headphones?").waitFor();
    await dialog.locator("textarea").fill("hello");
    await dialog.getByRole("alert").waitFor();
    await close();
  });
});

describe("Find my sound", () => {
  it("counts one answer for a double tap, after both versions were heard, and can go back", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq" });
    await page.getByRole("button", { name: /^Find my sound/ }).click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("button", { name: "Start" }).click();
    const better = dialog.getByRole("button", { name: "A is better" });
    await dialog.getByText("Round 1 of 10").waitFor();
    await page.waitForTimeout(700);
    expect(await better.isEnabled()).toBe(false);
    await dialog.getByRole("button", { name: /^B/ }).first().click();
    await expect.poll(() => better.isEnabled()).toBe(true);
    await better.dblclick();
    await dialog.getByText("Round 2 of 10").waitFor();
    await page.waitForTimeout(700);
    expect(await dialog.getByText("Round 2 of 10").count()).toBe(1);
    await dialog.getByRole("button", { name: "Previous round" }).click();
    await dialog.getByText("Round 1 of 10").waitFor();
    expect(await dialog.getByRole("button", { name: "Previous round" }).count()).toBe(0);
    await close();
  });
});

describe("My sounds", () => {
  it("keeps, deletes and brings back", async () => {
    const { page, close } = await openStudio({ tab: "eq" });
    await page.getByRole("slider", { name: "Voices" }).focus();
    await page.keyboard.press("ArrowRight");
    await page.getByRole("button", { name: "Keep in My sounds" }).click();
    await page.getByRole("button", { name: /^My sounds/ }).click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("button", { name: "More for My Balanced" }).click();
    await dialog.getByRole("menuitem", { name: "Delete" }).click();
    await expect.poll(() => dialog.getByRole("button", { name: "More for My Balanced" }).count()).toBe(0);
    await dialog.getByRole("button", { name: "Undo" }).click();
    await dialog.getByRole("button", { name: "More for My Balanced" }).waitFor();

    // Every opening starts at the top, where the owner's own sounds are.
    const scrolled = () => dialog.locator(".overflow-y-auto").evaluate((el) => el.scrollTop);
    await dialog.locator(".overflow-y-auto").evaluate((el) => (el.scrollTop = 300));
    expect(await scrolled()).toBe(300);
    await dialog.getByRole("button", { name: "Close" }).click();
    await page.getByRole("button", { name: "Show in “My sounds”" }).click();
    expect(await scrolled()).toBe(0);
    await close();
  });

  it("keeps good news away from an open menu", async () => {
    const { page, close } = await openStudio({ tab: "eq", width: 390, height: 844 });
    await page.getByRole("slider", { name: "Voices" }).focus();
    await page.keyboard.press("ArrowRight");
    await page.getByRole("button", { name: "Keep in My sounds" }).click();
    const news = page.locator('.toasts [data-tone="success"]').first();
    await news.waitFor();
    await page.getByRole("button", { name: "More", exact: true }).last().click();
    await page.getByRole("menu").waitFor();
    expect(await news.isVisible()).toBe(false);
    await page.keyboard.press("Escape");
    await page.getByRole("menu").waitFor({ state: "detached" });
    expect(await news.isVisible()).toBe(true);
    await close();
  });
});

describe("a long list of My sounds", () => {
  it("offers the way back where the deleted sound was, with the keyboard on it", async () => {
    const bands = [{ freq: 1000, gain: 3, q: 1, type: "peaking", enabled: true }];
    const sounds = Array.from({ length: 30 }, (_, i) => ({ id: `s${i}`, name: `Sound ${i}`, bands, onTop: true }));
    const { page, close } = await openStudio({
      tab: "eq", width: 390, height: 844, storage: { "airreps.eq.library.v1": JSON.stringify(sounds) },
    });
    await page.getByRole("button", { name: /^My sounds/ }).click();
    const dialog = page.getByRole("dialog");
    const names = () => dialog.getByRole("button", { name: /^More for/ }).evaluateAll((all) => all.map((el) => el.getAttribute("aria-label")));
    const before = await names();
    expect(before).toHaveLength(30);
    for (const name of ["Sound 1", "Sound 3"]) {
      await dialog.getByRole("button", { name: `More for ${name}`, exact: true }).click();
      await dialog.getByRole("menuitem", { name: "Delete" }).click();
      const undo = dialog.getByRole("listitem").filter({ hasText: `“${name}” was deleted` }).getByRole("button", { name: "Undo" });
      await undo.waitFor();
      expect(await undo.evaluate((el) => el === document.activeElement)).toBe(true);
      expect((await undo.boundingBox())!.y).toBeLessThan(700);
    }
    await page.keyboard.press("Enter");
    await expect.poll(names).toEqual(before.filter((name) => name !== "More for Sound 1"));
    await close();
  });
});

describe("earbuds without an equalizer of the owner's", () => {
  it.each(["hr", "huilian-presets-only"] as const)("%s starts with the maker's sound styles", async (demo) => {
    const { page, errors, close } = await openStudio({ demo, tab: "eq", width: 390, height: 844, touch: true });
    const styles = page.getByRole("radiogroup", { name: "Built-in sound" });
    await styles.waitFor();
    expect((await styles.boundingBox())!.y).toBeLessThan(220);
    expect(await page.getByRole("button", { name: "Save", exact: true }).count()).toBe(0);
    await styles.getByRole("radio", { name: "Bass Boost" }).tap();
    await expect.poll(() => styles.getByRole("radio", { name: "Bass Boost" }).getAttribute("aria-checked")).toBe("true");
    // The results of these could never reach the earbuds.
    await page.getByRole("button", { name: "Open the editor" }).tap();
    await page.getByRole("button", { name: "Hold for original" }).waitFor();
    expect(await page.getByRole("button", { name: /Find my sound|Tune to my hearing/ }).count()).toBe(0);
    expect(errors).toEqual([]);
    await close();
  });
});

describe("every size", () => {
  const cases: Array<[demo: Demo | "offline", width: number, locale: string]> = [
    ["tb", 320, "en-US"],
    ["tb", 390, "en-US"],
    ["tb", 320, "zh-CN"],
    ["505", 390, "zh-CN"],
    ["huilian", 320, "en-US"],
    ["bluetrum", 320, "en-US"],
    ["hr", 320, "en-US"],
    ["offline", 320, "en-US"],
    ["offline", 390, "zh-CN"],
    ["tb", 1024, "en-US"],
  ];
  it.each(cases)("cuts nothing off: %s at %i px, %s", async (demo, width, locale) => {
    const { page, close } = await openStudio({
      demo: demo === "offline" ? undefined : demo,
      tab: "eq",
      width,
      height: 700,
      touch: width < 700,
      locale,
    });
    const main = page.locator("main");
    if (demo !== "hr") await page.locator(".action-bar").waitFor();
    for (const bands of demo === "hr" ? [false] : [false, true]) {
      if (bands) await page.getByRole("radio", { name: /10/ }).click();
      const problems = await main.evaluate((root) => {
        const strip = (el: Element) => el.closest(".overflow-x-auto") !== null;
        const cut = [...root.querySelectorAll<HTMLElement>("button, a, h2, h3, p, label, span, [role=slider]")].filter((el) => {
          const box = el.getBoundingClientRect();
          if (box.width === 0 || strip(el) || el.closest("svg, .sr-only, [role=dialog]")) return false;
          if (box.left < -1 || box.right > window.innerWidth + 1) return true;
          return getComputedStyle(el).overflow === "hidden" && el.scrollWidth > el.clientWidth + 1;
        });
        // The address of a setting means nothing to an owner.
        const tech = (root as HTMLElement).innerText.match(/0x[0-9A-F]{2,}|NVKEY|AT\+|RACE/g) ?? [];
        return [...cut.map((el) => el.outerHTML.slice(0, 160)), ...tech];
      });
      expect(problems).toEqual([]);
    }
    if (demo !== "hr" && width === 390) {
      const small = await page.locator("main :is(.action-bar button, [role=radio], .icon-btn):not([role=dialog] *)").evaluateAll((all) =>
        all.filter((el) => el.getBoundingClientRect().width > 0 && el.getBoundingClientRect().height < 34).map((el) => el.outerHTML.slice(0, 120)),
      );
      expect(small).toEqual([]);
    }
    await close();
  });

  it("keeps the phone page short while it is Simple", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "eq", width: 390, height: 844, touch: true });
    await page.getByRole("button", { name: "Built-in 5" }).waitFor();
    expect(await page.evaluate(() => document.documentElement.scrollHeight)).toBeLessThanOrEqual(1720);
    await close();
  });
});

describe("a link nobody can read", () => {
  it("says so and changes nothing", async () => {
    const { page, errors, close } = await openStudio({ tab: "eq" });
    const code = encodeSound({ name: "Evening", bands: createDefaultBands([2, 1, 0, 0, 0, 0, 0, 0, 0, 0]), onTop: true, madeOn: null });
    await page.evaluate((hash) => (window.location.hash = hash), `eq=${code.slice(0, -6)}`);
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("heading", { name: "This sound can’t be opened" }).waitFor();
    await dialog.getByRole("button", { name: "Close" }).last().click();
    expect(await card(page).getByRole("heading").first().textContent()).toBe("Balanced");
    expect(errors).toEqual([]);
    await close();
  });
});
