import { afterAll, beforeAll, describe, expect, it } from "vitest";
import type { Locator, Page } from "playwright-core";
import { encodeSetup } from "../src/setups/code";
import { fake, withBluetooth } from "./bluetooth";
import { connected, openStudio, startBrowser, stopBrowser, type Demo, type OpenOptions, type Studio } from "./harness";
import { atRest, problems } from "./layout";

beforeAll(startBrowser);
afterAll(stopBrowser);

const READY = ["Commute", "Gym", "Sleep", "Calls", "Quiet home"];
const OPEN_SHEET = "[role=dialog][data-open=true]";

const sheet = (page: Page) => page.locator(OPEN_SHEET);
const press = (page: Page, name: string | RegExp) => sheet(page).getByRole("button", { name }).click();
const says = (page: Page, text: string | RegExp) => sheet(page).getByText(text).waitFor();
const closeSheet = (page: Page) => sheet(page).locator(".btn", { hasText: "Close" }).click();
const pick = (page: Page, name: string) => page.locator("main button.list-row").filter({ hasText: name }).click();
const gone = (page: Page) => sheet(page).waitFor({ state: "detached" });
const linkTo = (page: Page, code: string) => `${new URL(page.url()).origin}/?demo=tb#setup=${code}`;
const states = (page: Page) =>
  sheet(page).locator("li[data-state]").evaluateAll((all) => all.map((el) => el.getAttribute("data-state")));

/** So many saved setups. */
const own = (count: number) => ({
  "airreps.setups.v1": JSON.stringify(
    Array.from({ length: count }, (_, i) => ({ id: `${i}`, name: `Night ${i}`, values: { siri: [true] } })),
  ),
});

/** Slows the demo earbuds down, so that a test can press something halfway. 1 is their own speed. */
const slowDown = (page: Page, times: number) =>
  page.evaluate((times) => {
    const w = window as typeof window & { slow?: number };
    if (w.slow === undefined) {
      const real = window.setTimeout;
      window.setTimeout = ((f: TimerHandler, ms = 0, ...rest: unknown[]) => real(f, ms * w.slow!, ...rest)) as typeof setTimeout;
    }
    w.slow = times;
  }, times);

/** The changes in the sheet: what is set, on which earbud, from what to what. */
const changes = (page: Page) =>
  sheet(page)
    .locator("li label:has(input[type=checkbox])")
    .evaluateAll((rows) =>
      rows.flatMap((row) => {
        const [title, lines] = row.querySelectorAll<HTMLElement>(":scope > span > span");
        return [...lines.querySelectorAll(":scope > :has([aria-hidden])")].map((line) => {
          const [from, to] = [...line.querySelectorAll("[aria-hidden] > span")].map((s) => s.textContent!);
          const side = line.children.length > 2 ? line.children[0].textContent! : null;
          return { title: title.textContent!, side, from, to };
        });
      }),
    );

/** Every setting on the pages of Controls, with what its control shows. */
async function controls(page: Page): Promise<Record<string, string>> {
  const read = (side: string) =>
    page.evaluate((side) => {
      const name = (el: Element) =>
        el.getAttribute("aria-label") ?? document.getElementById(el.getAttribute("aria-labelledby") ?? "")?.textContent ?? "";
      const all = <E extends Element>(of: string, value: (el: E) => string | null | undefined) =>
        [...document.querySelectorAll<E>(`main .setting-item ${of}`)].map((el) => [name(el), value(el) ?? ""]);
      return [
        ...all("[role=switch]", (el) => (el.getAttribute("aria-checked") === "true" ? "On" : "Off")),
        ...all("[role=radiogroup]", (el) => el.querySelector("[aria-checked=true]")?.textContent),
        ...all<HTMLInputElement>("input[type=range]", (el) => el.value),
        ...all<HTMLSelectElement>("select", (el) => el.selectedOptions[0]?.textContent).map(([n, v]) => [`${n}, ${side}`, v]),
      ].filter(([n]) => n !== "Which earbud");
    }, side);
  const shown: string[][] = [];
  const pages = page.locator("main .side-link").filter({ hasNotText: "Setups" });
  await pages.first().waitFor();
  for (let i = 0; i < (await pages.count()); i++) {
    await pages.nth(i).click();
    // Until then the page before it is still there, with settings of its own.
    await page.locator("main .side-link[aria-current=page]").and(pages.nth(i)).waitFor();
    await page.locator("main .setting-item").first().waitFor();
    // Some are asked for when their page opens.
    await expect.poll(() => page.locator("main .setting-item").locator(".spin, .skeleton").count()).toBe(0);
    const sides = page.getByRole("radiogroup", { name: "Which earbud" });
    for (const side of (await sides.count()) ? ["Left", "Right"] : [""]) {
      if (side) await sides.getByRole("radio", { name: side }).click();
      shown.push(...(await read(side)));
    }
  }
  return Object.fromEntries(shown);
}

const toSetups = (page: Page) => page.locator("main .side-link").filter({ hasText: "Setups" }).click();

/** Demo HR earbuds that don't answer one command. The app has no switch for that. */
async function openDeaf(command: string, opts: OpenOptions = {}): Promise<Studio> {
  const studio = await openStudio(opts);
  const { page } = studio;
  let found = 0;
  await page.context().route("**/assets/*.js", async (route) => {
    const response = await route.fetch();
    const body = (await response.text()).replace(/"dropReplyFor",\s*null/g, () => {
      found++;
      return `"dropReplyFor","${command}"`;
    });
    await route.fulfill({ response, body });
  });
  await page.goto(`${new URL(page.url()).origin}/?demo=hr&tab=controls&section=setups`, { waitUntil: "load" });
  await connected(page).waitFor({ timeout: 20_000 });
  expect(found, '"dropReplyFor" in the built app').toBeGreaterThan(0);
  return studio;
}

describe.each(["tb", "huilian", "hr"] as const satisfies readonly Demo[])("a ready-made setup on %s", (demo) => {
  it("writes exactly what it showed, and undo returns every value", { timeout: 240_000 }, async () => {
    const { page, errors, close } = await openStudio({ demo, tab: "controls" });
    const before = await controls(page);
    for (const name of READY) {
      await toSetups(page);
      await pick(page, name);
      await says(page, /^(What changes|Your earbuds are already set like this\.)$/);
      const wanted = await changes(page);
      if (!wanted.length) {
        await closeSheet(page);
        continue;
      }
      await press(page, "Apply");
      await says(page, "Your earbuds have the new settings");
      await press(page, "Done");
      await gone(page);

      const expected = { ...before };
      for (const { title, side, from, to } of wanted) {
        const names = Object.keys(before).filter((n) => n === title || n === `${title}, ${side ?? "Left"}` || (!side && n === `${title}, Right`));
        expect(names.length, `"${title}" in Controls`).toBeGreaterThan(0);
        for (const n of names) {
          expect(before[n], `${name}: ${n}`).toBe(from.replace("%", ""));
          expected[n] = to.replace("%", "");
        }
      }
      expect(await controls(page), name).toEqual(expected);

      await toSetups(page);
      await page.getByText(`“${name}” was applied`).waitFor();
      await page.getByRole("button", { name: "Undo" }).click();
      await says(page, "The old settings are back");
      await press(page, "Done");
      await gone(page);
      expect(await page.getByRole("button", { name: "Undo" }).count()).toBe(0);
      expect(await controls(page), `${name}, undone`).toEqual(before);
    }
    expect(errors).toEqual([]);
    await close();
  });
});

describe("a setup", () => {
  it("writes only what is ticked, and nothing without Apply", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls" });
    const before = await controls(page);
    await toSetups(page);
    await pick(page, "Sleep");
    await says(page, "What changes");
    await page.keyboard.press("Escape");
    await gone(page);
    expect(await controls(page)).toEqual(before);

    await toSetups(page);
    await pick(page, "Sleep");
    const boxes = sheet(page).getByRole("checkbox");
    await boxes.first().waitFor();
    for (const box of await boxes.all()) await box.uncheck();
    expect(await sheet(page).getByRole("button", { name: "Apply" }).isDisabled()).toBe(true);
    await sheet(page).getByRole("checkbox", { name: /^Case sounds/ }).check();
    await press(page, "Apply");
    await says(page, "Your earbuds have the new settings");
    await press(page, "Done");
    await gone(page);
    expect(await controls(page)).toEqual({ ...before, "Case sounds": "Off" });
    await close();
  });

  it("stops at a change the earbuds do not take, and says what was done and what was not", { timeout: 120_000 }, async () => {
    const { page, errors, close } = await openDeaf("AT+CE=");
    const before = await controls(page);
    await toSetups(page);
    await pick(page, "Gym");
    await says(page, "What changes");
    expect((await changes(page)).map((c) => c.title)).toEqual(["Pause when removed", "Noise mode", "How hard to press"]);
    await press(page, "Apply");
    await says(page, "Stopped at “Noise mode”");
    await says(page, "Changed: 1 of 3. The others are as they were.");
    await says(page, "Your earbuds did not switch to Transparency");
    expect(await states(page)).toEqual(["done", "failed", "waiting"]);

    // The same again, then without it.
    await press(page, "Try again");
    await says(page, "Stopped at “Noise mode”");
    await press(page, "Skip it and go on");
    await says(page, "Done, without what was skipped");
    expect(await states(page)).toEqual(["done", "skipped", "done"]);
    await press(page, "Done");
    await gone(page);
    expect(await controls(page)).toEqual({ ...before, "Pause when removed": "Off", "How hard to press": "40" });

    await toSetups(page);
    await page.getByText("Part of “Gym” was applied").waitFor();
    await page.getByRole("button", { name: "Undo" }).click();
    await says(page, "The old settings are back");
    await press(page, "Done");
    await gone(page);
    expect(await controls(page)).toEqual(before);
    expect(errors).toEqual([]);
    await close();
  });

  it("says what is known when the earbuds disconnect halfway", async () => {
    const { page, errors, close } = await openStudio({ demo: "huilian", tab: "controls/setups", width: 390, height: 844, touch: true });
    await pick(page, "Gym");
    await says(page, "What changes");
    await slowDown(page, 25);
    await press(page, "Apply");
    await sheet(page).locator("li[data-state=done]").first().waitFor();
    // The menu is behind the sheet, where only a script can reach it.
    await page.locator("header [aria-haspopup=menu]").evaluate((el: HTMLElement) => el.click());
    await page.locator("[role=menuitem]", { hasText: "Leave demo" }).evaluate((el: HTMLElement) => el.click());
    await slowDown(page, 1);
    await says(page, /^The earbuds disconnected$/);
    await says(page, "The earbuds disconnected before they answered.");
    expect(await sheet(page).getByRole("button", { name: "Undo" }).count()).toBe(0);
    // The sheet has said it all.
    expect(await page.getByText("Connect your earbuds first").count()).toBe(0);
    await press(page, "Done");
    await gone(page);
    expect(errors).toEqual([]);
    await close();
  });

  it("does not call a change confirmed that the earbuds did not answer", async () => {
    const { page, close } = await openDeaf("AT+VAD");
    await pick(page, "Quiet home");
    await press(page, "Apply");
    await says(page, "Sent to your earbuds");
    await sheet(page).locator("li[data-state=sent]").filter({ hasText: "Conversation Awareness" }).waitFor();
    await close();
  });

  // TigerBuilder earbuds tell the volume of their chimes only when asked for it.
  it.each(["huilian", "tb"] as const)("can be saved, renamed, shared, deleted and brought back on %s", async (demo) => {
    const { page, errors, close } = await openStudio({ demo, tab: "controls/setups" });
    await page.getByRole("button", { name: "Save my settings" }).click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("textbox").fill("Work");
    await page.keyboard.press("Enter");
    const mine = page.getByRole("button", { name: /^Work/ });
    await mine.filter({ hasText: "Already set" }).waitFor();

    const menu = (item: string) => async () => {
      await page.getByRole("button", { name: /^More for/ }).click();
      await page.getByRole("menuitem", { name: item }).click();
    };
    await menu("Rename")();
    await dialog.getByRole("textbox").fill("Office");
    await page.keyboard.press("Enter");
    await page.getByRole("button", { name: /^Office/ }).waitFor();

    await page.context().grantPermissions(["clipboard-read", "clipboard-write"]);
    // Chrome on Windows has a share window of its own. This is about the way without one.
    await page.evaluate(() => Object.defineProperty(navigator, "share", { value: undefined }));
    await menu("Share the link")();
    await page.getByText("Link copied").waitFor();
    const link = await page.evaluate(() => navigator.clipboard.readText());
    expect(link).toMatch(/#setup=1\.[\w-]+$/);

    await menu("Delete")();
    await page.getByText("“Office” was deleted").waitFor();
    await page.getByRole("button", { name: "Undo" }).click();
    await page.getByRole("button", { name: /^Office/ }).waitFor();

    // It is still there after a reload, and on Home.
    await page.reload();
    await page.getByRole("button", { name: /^Office/ }).waitFor();
    await page.getByRole("tab").filter({ hasText: "Home" }).first().click();
    await page.getByRole("region", { name: "Setups" }).getByRole("button", { name: "Office" }).click();
    await says(page, "Your earbuds are already set like this.");
    await page.keyboard.press("Escape");

    await page.goto("about:blank");
    await page.goto(link);
    await says(page, "Somebody shared this setup with you.");
    expect(errors).toEqual([]);
    await close();
  });
});

describe("a setup link", () => {
  const code = encodeSetup({
    name: "Night train",
    values: { siri: [true], personalVolume: [true], "press.2": ["nothing", "playPause"], ancStrength: [80] },
  });

  it("only shows what it would change, and what these earbuds do not have", async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "controls" });
    const before = await controls(page);
    await page.goto(linkTo(page, code));
    await says(page, "Somebody shared this setup with you.");
    await says(page, "What changes");
    expect(page.url()).not.toContain("setup=");
    expect(await changes(page)).toEqual([
      { title: "Press twice", side: "Left", from: "Next track", to: "Nothing" },
      { title: "Hey Siri", side: null, from: "Off", to: "On" },
    ]);
    for (const title of ["Personalized Volume", "ANC strength"]) await says(page, title);
    await press(page, "Keep in My setups");
    await says(page, "“Night train” is in “My setups”");
    await page.keyboard.press("Escape");
    await gone(page);
    await page.getByRole("tab").filter({ hasText: "Controls" }).first().click();
    expect(await controls(page)).toEqual(before);
    expect(errors).toEqual([]);
    await close();
  });

  it.each([[390, 844], [1440, 900]])("keeps its buttons free of messages at %i px", async (width, height) => {
    const { page, close } = await openStudio({ demo: "tb", width, height, touch: width < 640, storage: own(20) });
    await page.goto(linkTo(page, code));
    await press(page, "Keep in My setups");
    const note = page.locator(".toasts [data-tone]").filter({ hasText: "There is room for 20 setups" });
    await note.waitFor();
    await atRest(page);
    const box = async (of: Locator) => (await of.boundingBox())!;
    const over = await box(note);
    for (const button of await sheet(page).locator(".sheet-footer .btn").all()) {
      const { x, y, width, height } = await box(button);
      const apart = over.x + over.width <= x || over.x >= x + width || over.y + over.height <= y || over.y >= y + height;
      expect(apart, `the message and "${await button.textContent()}"`).toBe(true);
    }
    await close();
  });

  it("connects right there, and the preview takes over", { timeout: 60_000 }, async () => {
    const { page, errors, close } = await openStudio({
      width: 390,
      height: 844,
      touch: true,
      ...withBluetooth({ device: "android", list: "close" }),
    });
    await page.goto(`${new URL(page.url()).origin}/#setup=${code}`);
    await says(page, /^Connect your earbuds to see what it would change/);
    // The button makes room for what is going on. The page behind must not pick up the focus.
    const inSheet = () => sheet(page).evaluate((el) => el.contains(document.activeElement));
    await press(page, "Connect earbuds");
    await sheet(page).locator(".connect-progress").waitFor();
    expect(await inSheet()).toBe(true);
    // A closed list leaves the setup where it is, with the help one press away.
    await says(page, "No earbuds were picked");
    expect(await inSheet()).toBe(true);
    expect(await problems(page, true, OPEN_SHEET)).toEqual([]);
    await fake.set(page, { list: "pick" });
    await press(page, "Connect earbuds");
    await says(page, "What changes");
    expect(await inSheet()).toBe(true);
    expect(errors).toEqual([]);
    await close();
  });

  it("makes room for the help on the start page, and comes back once earbuds are connected", { timeout: 60_000 }, async () => {
    const start = (page: Page) => page.locator(".studio-start");
    const failed = await openStudio(withBluetooth({ device: "windows", list: "close" }));
    await failed.page.goto(`${new URL(failed.page.url()).origin}/#setup=${code}`);
    await press(failed.page, "Connect earbuds");
    await press(failed.page, "What to try");
    await gone(failed.page);
    await start(failed.page).getByRole("heading", { name: "Were your earbuds in the list?" }).waitFor();
    await failed.page.getByText("“Night train” opens as soon as your earbuds are connected.").waitFor();
    await fake.set(failed.page, { list: "pick" });
    await start(failed.page).getByRole("button", { name: "Open the list again" }).click();
    await says(failed.page, "What changes");
    await failed.close();

    // On a new Mac it depends on the earbuds what has to be opened, so Studio asks first.
    const mac = await openStudio(withBluetooth({ device: "mac" }));
    await mac.page.goto(`${new URL(mac.page.url()).origin}/#setup=${code}`);
    await press(mac.page, "Connect earbuds");
    await gone(mac.page);
    await start(mac.page).getByRole("button", { name: "AirPods Pro", exact: true }).click();
    await says(mac.page, "What changes");
    await mac.close();
  });

  it("keeps the keyboard while its code is on the way", async () => {
    const { page, close } = await openStudio();
    let arrive = () => {};
    const onTheWay = new Promise<void>((done) => (arrive = done));
    await page.route(/SetupSheet-[\w-]+\.js/, (route) => onTheWay.then(() => route.continue()));
    await page.goto(`${new URL(page.url()).origin}/#setup=${code}`);
    await page.getByRole("dialog").waitFor();
    const inDialog = () => page.evaluate(() => Boolean(document.activeElement?.closest("[role=dialog]")));
    await expect.poll(inDialog).toBe(true);
    for (const key of ["Tab", "Tab", "Shift+Tab"]) {
      await page.keyboard.press(key);
      expect(await inDialog(), key).toBe(true);
    }
    arrive();
    await says(page, /^Connect your earbuds to see what it would change/);
    await close();
  });

  it("is still there after the page was dropped, until somebody closes it", async () => {
    const { page, close } = await openStudio(withBluetooth({ device: "android", list: "close" }));
    const intro = /^Connect your earbuds to see what it would change/;
    await page.goto(`${new URL(page.url()).origin}/#setup=${code}`);
    await says(page, intro);
    await page.reload();
    await says(page, intro);
    // Also while it waits behind the start page.
    await press(page, "Connect earbuds");
    await press(page, "What to try");
    await gone(page);
    await page.reload();
    await says(page, intro);
    await page.keyboard.press("Escape");
    await gone(page);
    await page.reload();
    await page.getByRole("button", { name: "Connect earbuds" }).waitFor();
    expect(await page.locator("[role=dialog]").count()).toBe(0);
    await close();
  });

  it.each([
    ["iphoneSafari", /only the Bluefy browser can reach the earbuds/],
    ["firefox", /^This browser cannot connect to earbuds/],
  ] as const)("can be taken along where nothing can be connected (%s)", async (device, why) => {
    const { page, close } = await openStudio({ width: 320, height: 640, touch: true, ...withBluetooth({ device }) });
    await page.goto(`${new URL(page.url()).origin}/#setup=${code}`);
    await says(page, why);
    expect(await sheet(page).getByRole("button", { name: "Connect earbuds" }).count()).toBe(0);
    await sheet(page).locator(".btn-primary", { hasText: "Copy the link" }).waitFor();
    await sheet(page).getByRole("button", { name: "Keep in My setups" }).waitFor();
    expect(await problems(page, true, OPEN_SHEET)).toEqual([]);
    await close();
  });

  it("shows the preview as soon as earbuds that are on their way answer", async () => {
    const { page, close } = await openStudio();
    // The demo earbuds connect after a moment, and here that has to last until the sheet was read.
    await page.addInitScript(() => {
      const real = window.setTimeout;
      const wait = Object.assign(window, { slow: 30 });
      window.setTimeout = ((f: TimerHandler, ms = 0, ...rest: unknown[]) => real(f, ms * wait.slow, ...rest)) as typeof setTimeout;
    });
    await page.goto(linkTo(page, code));
    await says(page, /^Connect your earbuds to see what it would change/);
    await sheet(page).locator(".connect-progress").waitFor();
    await page.evaluate(() => Object.assign(window, { slow: 1 }));
    await says(page, "What changes");
    await close();
  });

  it("shows its change in Controls, when it was opened there", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/wear" });
    const slider = page.getByRole("slider", { name: "Chime volume" });
    await slider.waitFor();
    const before = Number(await slider.inputValue());
    const next = before === 4 ? 5 : 4;
    await page.evaluate((code) => void (location.hash = `setup=${code}`), encodeSetup({ name: "Soft", values: { chimeVolume: [next] } }));
    await press(page, "Apply");
    await says(page, "Your earbuds have the new settings");
    await press(page, "Done");
    await gone(page);
    expect(Number(await slider.inputValue())).toBe(next);
    await close();
  });

  it.each([
    ["is cut off", code.slice(0, -7), /^The link is incomplete or was changed on the way/],
    ["is nonsense", "hello", /^The link is incomplete or was changed on the way/],
    ["comes from a newer Studio", `9${code.slice(1)}`, /^This setup was made with a newer version of Studio/],
  ])("says so when it %s", async (_, broken, text) => {
    const { page, errors, close } = await openStudio({ demo: "tb" });
    await page.goto(linkTo(page, broken));
    await says(page, "This setup can’t be opened");
    await says(page, text);
    await closeSheet(page);
    await gone(page);
    expect(errors).toEqual([]);
    await close();
  });

  it("can be pasted where links open in another app", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/setups" });
    await page.getByRole("button", { name: "Open a setup link" }).click();
    const dialog = page.getByRole("dialog", { name: "Open a setup link" });
    for (const [text, answer] of [
      ["https://example.org/", /^This is not a setup link/],
      ["https://example.org/#eq=abc", /^This link is for a sound/],
      [`https://example.org/#setup=${code.slice(0, -7)}`, /^The link is incomplete/],
    ] as const) {
      await dialog.getByRole("textbox").fill(text);
      await dialog.getByRole("button", { name: "Show setup" }).click();
      await dialog.getByRole("alert").filter({ hasText: answer }).waitFor();
    }
    await dialog.getByRole("textbox").fill(`Here: https://example.org/#setup=${code}`);
    await dialog.getByRole("button", { name: "Show setup" }).click();
    await says(page, "Somebody shared this setup with you.");
    await close();
  });
});

describe.each([
  [390, 844],
  [1440, 900],
])("double taps at %i px", (width, height) => {
  const opts: OpenOptions = { demo: "tb", tab: "controls/setups", width, height, touch: width < 640 };

  it("open a setup, write all of it, and put all of it back", { timeout: 120_000 }, async () => {
    const { page, errors, close } = await openStudio(opts);
    const main = page.locator("main .subpage");
    const all = async (heading: string) => {
      await says(page, heading);
      expect(new Set(await states(page)), heading).toEqual(new Set(["done"]));
    };
    await main.locator("button.list-row").filter({ hasText: "Sleep" }).dblclick();
    await says(page, "What changes");
    // Longer than a second tap can take.
    await page.waitForTimeout(500);
    expect(await sheet(page).count()).toBe(1);
    await sheet(page).getByRole("button", { name: "Apply" }).dblclick();
    await all("Your earbuds have the new settings");
    await sheet(page).getByRole("button", { name: "Undo" }).dblclick();
    await all("The old settings are back");
    await sheet(page).getByRole("button", { name: "Done" }).dblclick();
    await gone(page);
    await page.waitForTimeout(500);
    expect(await sheet(page).count()).toBe(0);
    await main.waitFor();

    await main.locator("button.list-row").filter({ hasText: "Sleep" }).click();
    await press(page, "Apply");
    await all("Your earbuds have the new settings");
    await press(page, "Done");
    await gone(page);
    await page.locator("[role=tab], .mobile-tab").filter({ hasText: "Home", visible: true }).click();
    await page.getByRole("region", { name: "Setups" }).getByRole("button", { name: "Undo" }).dblclick();
    await all("The old settings are back");
    expect(errors).toEqual([]);
    await close();
  });

  it("save a setup once, and open nothing behind the dialog", async () => {
    const { page, close } = await openStudio(opts);
    await page.getByRole("button", { name: "Save my settings" }).click();
    await page.getByRole("dialog").getByRole("button", { name: "Save setup" }).dblclick();
    await page.getByText("“My usual setup” was saved").waitFor();
    await page.waitForTimeout(500);
    expect(await page.getByRole("dialog").count()).toBe(0);
    expect(await page.getByRole("button", { name: /^More for/ }).count()).toBe(1);
    await close();
  });
});

describe("one setup after another", () => {
  it("puts back what the first one left, and keeps the settings from before both", { timeout: 120_000 }, async () => {
    const { page, errors, close } = await openStudio({ demo: "tb", tab: "controls" });
    const before = await controls(page);
    await toSetups(page);
    await pick(page, "Sleep");
    await sheet(page).getByRole("checkbox", { name: /^Save my settings first/ }).waitFor();
    await press(page, "Apply");
    await says(page, "Your earbuds have the new settings");
    await says(page, "“My usual setup” in “My setups” has your settings from before.");
    await press(page, "Done");
    await gone(page);

    await pick(page, "Commute");
    const left = sheet(page).getByRole("region", { name: "Still set from “Sleep”" });
    await left.getByRole("checkbox", { name: /^Conversation Awareness/ }).waitFor();
    expect(await sheet(page).getByRole("checkbox", { name: /^Save my settings first/ }).count()).toBe(0);
    await press(page, "Apply");
    await says(page, "Your earbuds have the new settings");
    await press(page, "Done");
    await gone(page);
    // Nothing of Sleep is left, but for what Commute wants as well.
    expect(await controls(page)).toEqual({ ...before, "Presses only while worn": "On" });

    await toSetups(page);
    await page.getByRole("button", { name: /^My usual setup/ }).click();
    await press(page, "Apply");
    await says(page, "Your earbuds have the new settings");
    await press(page, "Done");
    await gone(page);
    expect(await controls(page)).toEqual(before);
    expect(errors).toEqual([]);
    await close();
  });

  it("can be stopped, and goes on where it stopped", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/setups" });
    await pick(page, "Sleep");
    await says(page, "What changes");
    await slowDown(page, 25);
    await press(page, "Apply");
    await sheet(page).locator("li[data-state=done]").first().waitFor();
    await press(page, "Stop");
    await slowDown(page, 1);
    await sheet(page).getByRole("heading", { name: "Stopped", exact: true }).waitFor();
    expect(await states(page)).toContain("waiting");
    await press(page, "Go on");
    await says(page, "Your earbuds have the new settings");
    expect(new Set(await states(page))).toEqual(new Set(["done"]));
    await close();
  });
});

describe("on a phone", () => {
  it("shows all of a menu above the tab bar", async () => {
    const { page, close } = await openStudio({ demo: "tb", tab: "controls/setups", width: 390, height: 844, touch: true, storage: own(4) });
    const buttons = page.getByRole("button", { name: /^More for/ });
    await buttons.first().waitFor();
    const bar = (await page.locator(".mobile-tabbar").boundingBox())!.y;
    for (const button of await buttons.all()) {
      // Just above the bar, where there is no room below.
      await button.evaluate((el, bar) => window.scrollBy(0, el.getBoundingClientRect().bottom - bar + 8), bar);
      await button.click();
      const menu = page.locator(".menu");
      await atRest(page);
      const { y, height } = (await menu.boundingBox())!;
      expect(y).toBeGreaterThan(56);
      expect(y + height).toBeLessThanOrEqual(bar);
      await page.keyboard.press("Escape");
      await menu.waitFor({ state: "detached" });
    }
    await close();
  });

  it("leaves room for the ready-made setups on Home", async () => {
    const { page, close } = await openStudio({ demo: "tb", width: 390, height: 844, touch: true, storage: own(4) });
    const row = page.locator(".home-setups .scroll-row");
    await row.getByRole("button", { name: "Night 0" }).waitFor();
    expect((await row.getByRole("button").allTextContents()).map((s) => s.trim())).toEqual(["Night 0", "Night 1", ...READY]);
    // One line, with the next one cut at its end.
    expect((await row.boundingBox())!.height).toBeLessThan(60);
    expect(await row.evaluate((el) => el.scrollWidth > el.clientWidth)).toBe(true);
    await close();
  });
});

describe("setups with a keyboard and the Back button", () => {
  it("keep the focus in the sheet, also when its buttons change", async () => {
    const { page, close } = await openStudio({ demo: "huilian", tab: "controls/setups" });
    await page.getByRole("button", { name: /^Gym/ }).focus();
    await page.keyboard.press("Enter");
    await says(page, "What changes");
    const inside = () => page.evaluate((s) => document.querySelector(s)!.contains(document.activeElement), OPEN_SHEET);
    expect(await inside()).toBe(true);
    await sheet(page).getByRole("button", { name: "Apply" }).focus();
    await page.keyboard.press("Enter");
    await says(page, "Your earbuds have the new settings");
    expect(await inside()).toBe(true);
    await sheet(page).getByRole("button", { name: "Done" }).focus();
    await page.keyboard.press("Enter");
    await gone(page);
    await expect.poll(() => page.evaluate(() => document.activeElement?.textContent)).toMatch(/^Gym/);
    await close();
  });

  it("closes the sheet with Back, and comes back to where it was opened", async () => {
    const { page, close } = await openStudio({ demo: "tb", width: 390, height: 844, touch: true });
    await page.getByRole("region", { name: "Setups" }).getByRole("button", { name: "Setups" }).click();
    await page.getByRole("heading", { level: 1, name: "Setups" }).waitFor();
    expect(page.url()).toContain("section=setups");
    await pick(page, "Gym");
    await says(page, "What changes");
    await page.goBack();
    await gone(page);
    await page.getByRole("heading", { level: 1, name: "Setups" }).waitFor();
    await page.getByRole("button", { name: "Back", exact: true }).click();
    await page.locator("main .stage").waitFor();
    await close();
  });

  it("can be reached on earbuds with too few settings once there is one", async () => {
    const { page, errors, close } = await openStudio({ demo: "bluetrum" });
    const card = page.getByRole("region", { name: "Setups" });
    const open = async (name: string) => {
      await page.goto(`${new URL(page.url()).origin}/?demo=bluetrum#setup=${encodeSetup({ name, values: { noise: ["transparency"] } })}`);
      await says(page, "What changes");
    };
    expect(await card.count()).toBe(0);
    await open("Night train");
    // Nobody knows the mode the earbuds are in, so nothing could bring it back.
    await says(page, /This can’t be undone/);
    expect(await sheet(page).getByText(/You can undo it until/).count()).toBe(0);
    await press(page, "Keep in My setups");
    await says(page, "“Night train” is in “My setups”");
    await page.keyboard.press("Escape");
    await gone(page);
    await card.getByRole("button", { name: "Night train" }).waitFor();
    await card.getByRole("button", { name: "Setups" }).click();
    await page.getByRole("button", { name: "More for Night train" }).click();
    await page.getByRole("menuitem", { name: "Delete" }).click();
    // The page stays, or there would be no way back.
    await page.getByText("“Night train” was deleted").waitFor();
    await page.getByRole("tab").filter({ hasText: "Home" }).first().click();
    expect(await card.count()).toBe(0);

    await page.getByRole("tab").filter({ hasText: "Controls" }).first().click();
    const anc = page.locator("main").getByRole("radio", { name: "ANC" });
    await anc.click();
    await expect.poll(() => anc.getAttribute("aria-checked")).toBe("true");
    await page.evaluate((hash) => (window.location.hash = hash), `setup=${encodeSetup({ name: "Night train", values: { noise: ["transparency"] } })}`);
    await says(page, /You can undo it until the earbuds disconnect/);
    await press(page, "Apply");
    await says(page, /^(Your earbuds have the new settings|Sent to your earbuds)$/);
    await press(page, "Done");
    await gone(page);
    await page.getByRole("tab").filter({ hasText: "Home" }).first().click();
    await card.getByRole("button", { name: "My usual setup" }).waitFor();
    await card.getByRole("button", { name: "Undo" }).click();
    await says(page, "The old settings are back");
    expect(errors).toEqual([]);
    await close();
  });

  it("are not mentioned for earbuds with too few settings", async () => {
    const { page, close } = await openStudio({ demo: "bluetrum", tab: "controls" });
    await page.locator("main .side-link").first().waitFor();
    expect(await page.getByText("Setups", { exact: true }).count()).toBe(0);
    await close();
  });
});

describe.each([
  [320, "en-US"],
  [320, "zh-CN"],
  [390, "en-US"],
  [390, "zh-CN"],
  [1440, "en-US"],
] as const)("at %i px in %s", (width, locale) => {
  it("everything fits", { timeout: 120_000 }, async () => {
    const phone = width < 640;
    const { page, close } = await openDeaf("AT+CE=", { width, height: phone ? 700 : 900, touch: phone, locale });
    const found: Record<string, string[]> = {};
    const look = async (name: string, part?: string) => {
      await atRest(page);
      const list = await problems(page, phone, part);
      if (list.length) found[name] = list;
    };
    const { origin } = new URL(page.url());
    const main = page.locator("main .subpage");
    await main.locator("button.list-row").first().waitFor();
    await look("page");
    await main.locator("button.list-row").nth(1).click();
    await sheet(page).getByRole("checkbox").first().waitFor();
    await look("preview", OPEN_SHEET);
    await sheet(page).locator(".btn-primary").click();
    await sheet(page).locator("li[data-state=failed]").waitFor();
    await look("failed", OPEN_SHEET);
    await sheet(page).locator(".btn").nth(2).waitFor();

    const long = encodeSetup({
      name: "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW",
      values: {
        "press.2": ["next", "playPause"],
        "press.hold": ["ancOffTransparency", "offTransparencyAdaptive"],
        pressStrength: [10, 90],
        ancStrength: [10],
        caseSound: [true],
      },
    });
    for (const [name, query] of [["link", "?demo=tb"], ["link without earbuds", ""], ["link on HR", "?demo=hr"]]) {
      await page.goto("about:blank");
      await page.goto(`${origin}/${query}#setup=${long}`);
      await sheet(page).locator(".btn-primary").waitFor();
      await look(name, OPEN_SHEET);
      await sheet(page).locator(".btn").last().click();
      await look(`${name}, kept`, OPEN_SHEET);
    }
    await page.keyboard.press("Escape");
    await page.goto(`${origin}/?demo=hr`);
    await page.locator("main .home-setups .btn").nth(3).waitFor();
    await look("home");
    await page.goto(`${origin}/?demo=hr&tab=controls&section=setups`);
    await main.locator("li.list-row").first().waitFor();
    await look("own setups");
    expect(found).toEqual({});
    await close();
  });
});
