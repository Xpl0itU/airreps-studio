import { isDeepStrictEqual } from "node:util";
import { gzipSync } from "node:zlib";
import type { Browser, BrowserContext, BrowserContextOptions, Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, test } from "vitest";
import { withBluetooth } from "./bluetooth";
import { EN } from "../src/i18n/en";
import { connected, launchBrowser, type Demo } from "./harness";
import { PagesServer, builtRelease, mainScript, nextRelease, type Release } from "./pages-server";

// The picker tests need Web Serial. On a Mac the same button opens the Bridge instead.
const serialBrowser = withBluetooth({ device: "windows" });
const release: Release = builtRelease();
const MAIN = `/${mainScript(release)}`;
/** For one wait. Only ever used up by a real failure: busy machines take their time. */
const PATIENCE_MS = 60_000;

let browser: Browser;
beforeAll(async () => {
  // No other host can be reached. Not with `context.route`: that switches the browser's cache
  // off, and half of this file is about what the cache does.
  browser = await launchBrowser(["--host-resolver-rules=MAP * ~NOTFOUND, EXCLUDE 127.0.0.1"]);
});
afterAll(() => browser.close());

interface Fixtures {
  server: PagesServer;
  newPage: (options?: BrowserContextOptions) => Promise<Page>;
}

/** Every test has a server of its own, so they can run side by side: most of the time is waiting. */
const it = test.extend<Fixtures>({
  server: async ({ task: _ }, use) => {
    const server = new PagesServer(release);
    await server.start();
    await use(server);
    await server.stop();
  },
  newPage: async ({ task: _ }, use) => {
    const contexts: BrowserContext[] = [];
    await use(async (options = {}) => {
      const context = await browser.newContext({ locale: "en-US", viewport: { width: 1280, height: 850 }, ...options });
      context.setDefaultTimeout(PATIENCE_MS);
      contexts.push(context);
      return context.newPage();
    });
    await Promise.all(contexts.map((context) => context.close()));
  },
});

/** Waits for a value. `expect.poll` mixes up tests that run side by side. */
async function until<T>(read: () => T | Promise<T>, wanted: T): Promise<void> {
  const giveUpAt = Date.now() + PATIENCE_MS;
  for (;;) {
    const value = await read();
    if (isDeepStrictEqual(value, wanted) || Date.now() > giveUpAt) return expect(value).toEqual(wanted);
    await new Promise((done) => setTimeout(done, 100));
  }
}

const connectButton = (page: Page) => page.locator(".studio-connect");
const requestsFor = (server: PagesServer, address: string) => server.requests.filter((url) => url === address).length;
const mainRequests = (server: PagesServer) => requestsFor(server, MAIN);
const NOT_FOUND = { status: 404, headers: { "content-type": "text/html" }, body: "<h1>This page doesn't exist</h1>" };
/** Keeps requests waiting until the returned function is called. */
async function hold(page: Page, address: RegExp): Promise<() => void> {
  let release = () => {};
  const released = new Promise<void>((done) => (release = done));
  await page.route(address, async (route) => {
    await released;
    await route.continue();
  });
  return release;
}
/** A mark that a reload would wipe. */
const mark = (page: Page) => page.evaluate(() => void ((window as { mark?: number }).mark = 1));
const marked = (page: Page) => page.evaluate(() => (window as { mark?: number }).mark === 1);

describe.concurrent("a start that goes wrong", { timeout: 3 * PATIENCE_MS }, () => {
  it("repairs itself when the main script is missing once", async ({ server, newPage }) => {
    server.fault = (url) => (url === MAIN && mainRequests(server) === 1 ? NOT_FOUND : undefined);
    const page = await newPage();
    await page.goto(server.base);
    // Meanwhile the page is not blank.
    expect(await page.locator("#boot-hero h1").innerText()).toContain("Your AirReps");
    await connectButton(page).waitFor();
    expect(await page.evaluate(() => sessionStorage.getItem("studio.boot"))).toBeNull();
  });

  it("repairs itself when a page was stored for a year under the script's name", async ({ server, newPage }) => {
    server.fault = (url) =>
      url === MAIN && mainRequests(server) === 1
        ? { body: "<!doctype html>", headers: { "content-type": "text/html", "cache-control": "public, max-age=31536000, immutable" } }
        : undefined;
    const page = await newPage();
    await page.goto(server.base);
    await connectButton(page).waitFor();
    expect(mainRequests(server)).toBeGreaterThan(1);
  });

  it("explains itself when it fails twice, and both buttons work", async ({ server, newPage }) => {
    server.fault = (url) => (url === MAIN ? NOT_FOUND : undefined);
    const page = await newPage({ permissions: ["clipboard-read", "clipboard-write"] });
    await page.goto(server.base);
    await page.getByRole("heading", { name: "Studio could not start" }).waitFor();
    expect(await page.locator("#boot-countdown").innerText()).toMatch(/again by itself in \d+ s/);
    await page.getByRole("button", { name: "Copy details" }).click();
    await page.getByRole("button", { name: "Copied" }).waitFor();
    expect(await page.evaluate(() => navigator.clipboard.readText())).toMatch(/AirReps Studio \d.*\nscript missing: .*index-/s);
    server.fault = () => undefined;
    await page.getByRole("button", { name: "Try again" }).click();
    await connectButton(page).waitFor();
  });

  it("says it in the reader's language, on a phone", async ({ server, newPage }) => {
    server.fault = (url) => (url === MAIN ? NOT_FOUND : undefined);
    const page = await newPage({ locale: "zh-CN", viewport: { width: 320, height: 640 } });
    await page.goto(server.base);
    expect(await page.evaluate(() => document.documentElement.lang)).toBe("zh-CN");
    await page.getByRole("heading", { name: "Studio 无法启动" }).waitFor();
    expect(await page.evaluate(() => document.documentElement.scrollWidth)).toBe(320);
  });

  it("starts while the fonts never arrive", async ({ server, newPage }) => {
    server.fault = (url) => (url.endsWith(".woff2") ? "hang" : undefined);
    const page = await newPage();
    await page.goto(server.base, { waitUntil: "commit" });
    await connectButton(page).waitFor();
    expect(await connectButton(page).evaluate((el) => el.getBoundingClientRect().height)).toBeGreaterThan(40);
  });

  it("gets a missing stylesheet back without a reload", async ({ server, newPage }) => {
    let asked = 0;
    server.fault = (url) => (/index-.*\.css$/.test(url) && ++asked === 1 ? NOT_FOUND : undefined);
    const page = await newPage();
    await page.goto(server.base);
    await connectButton(page).waitFor();
    await until(() => page.evaluate(() => getComputedStyle(document.body).backgroundColor), "rgb(21, 21, 21)");
    expect(requestsFor(server, "/")).toBe(1);
  });

  it("never reloads because of a script that an extension put into the page", async ({ server, newPage }) => {
    const page = await newPage();
    await page.addInitScript(() => {
      new MutationObserver((_, observer) => {
        if (!document.head || !("studioBoot" in window)) return;
        observer.disconnect();
        document.head.append(Object.assign(document.createElement("script"), { src: "https://blocked.example/x.js" }));
      }).observe(document, { childList: true, subtree: true });
    });
    await page.goto(`${server.base}/?demo=tb`);
    await connected(page).waitFor();
    await mark(page);
    // A repair begins after three seconds.
    await page.waitForTimeout(8000);
    expect(await marked(page)).toBe(true);
    expect(server.requests).not.toContain("/version.json");
  });

  it("calls a repair off when the app arrives after all", async ({ server, newPage }) => {
    const page = await newPage();
    const arrive = await hold(page, new RegExp(MAIN));
    const answer = await hold(page, /version\.json/);
    await page.clock.install({ time: 0 });
    await page.goto(server.base, { waitUntil: "commit" });
    await mark(page);
    await page.locator("#boot-hero h1").waitFor();
    // From here on nothing times out, however busy this computer is.
    await page.clock.pauseAt(600_000);
    await page.getByRole("heading", { name: "This takes longer than usual" }).waitFor();
    await page.getByRole("button", { name: "Try again" }).click();
    arrive();
    await connectButton(page).waitFor();
    answer();
    // The repair goes on to its last step, which would be the reload.
    await until(() => mainRequests(server) > 1, true);
    await page.waitForTimeout(1000);
    expect(await marked(page)).toBe(true);
  });

  it("keeps its page without internet, and starts when it is back", async ({ server, newPage }) => {
    server.fault = (url) => (url === MAIN ? NOT_FOUND : undefined);
    const page = await newPage();
    await page.route(/version\.json/, (route) => route.abort());
    await page.goto(server.base);
    await page.getByRole("heading", { name: "Studio could not start" }).waitFor();
    await page.getByText("Studio’s server has not answered yet.").waitFor();
    // By hand it is the same: the browser's own error page would not come back by itself.
    await page.context().setOffline(true);
    await page.unroute(/version\.json/);
    server.fault = () => undefined;
    await page.getByRole("button", { name: "Try again" }).click();
    await until(() => page.getByRole("button", { name: "Try again" }).getAttribute("aria-disabled"), "false");
    expect(await page.getByRole("heading", { name: "Studio could not start" }).count()).toBe(1);
    await page.context().setOffline(false);
    await connectButton(page).waitFor();
  });

  it("starts in English when the language file is missing", async ({ server, newPage }) => {
    server.fault = (url) => (/\/zh-[\w-]+\.js$/.test(url) ? NOT_FOUND : undefined);
    const page = await newPage({ locale: "zh-CN" });
    await page.goto(server.base);
    await page.getByRole("button", { name: "Connect earbuds" }).waitFor();
    // It arrives after all: the page changes over by itself.
    server.fault = () => undefined;
    await page.locator('html[lang="zh-CN"] .studio-connect').waitFor();
    // Nobody picked it by hand, so nobody needs to hear that it was late.
    expect(await messages(page)).toEqual([]);
  });
});

describe.concurrent("a crash", { timeout: 3 * PATIENCE_MS }, () => {
  /** Breaks what the header draws from now on, or what every part of Studio draws. */
  const breakPage = (page: Page, what: "header" | "everything") =>
    page.evaluate((everything) => {
      const fail = () => {
        throw new Error("made up");
      };
      const { join } = Array.prototype;
      Array.prototype.join = function (separator) {
        return separator === " · " ? fail() : join.call(this, separator);
      };
      if (everything) Array.prototype.map = fail;
    }, what === "everything");

  it("of the whole page is explained, and can be reported", async ({ server, newPage }) => {
    const page = await newPage();
    await page.goto(`${server.base}/?demo=tb`);
    await connected(page).waitFor();
    await breakPage(page, "header");
    // Unless the header was drawn again by itself, and is gone already.
    await page.locator("#tab-controls").click({ timeout: 3000 }).catch(() => {});
    await page.getByRole("heading", { name: "Studio stopped working" }).waitFor();
    await page.getByRole("button", { name: "Report this problem" }).click();
    await page.getByRole("dialog").locator("textarea").first().waitFor();
  });

  it("that takes even that message away still leaves a page", async ({ server, newPage }) => {
    const page = await newPage();
    await page.goto(server.base);
    await connectButton(page).waitFor();
    await breakPage(page, "everything");
    await page.locator("header [aria-haspopup]").last().click();
    await page.getByRole("heading", { name: "Studio stopped working" }).waitFor();
    // Earbuds may be connected: nothing happens by itself.
    expect(await page.locator("#boot-countdown").innerText()).toBe("");
    await page.getByRole("button", { name: "Try again" }).click();
    await connectButton(page).waitFor();
  });

  it("does not reload when the internet comes back, even after a slow start", async ({ server, newPage }) => {
    const page = await newPage();
    const arrive = await hold(page, new RegExp(MAIN));
    await page.route(/version\.json/, (route) => route.abort());
    await page.clock.install({ time: 0 });
    await page.goto(server.base, { waitUntil: "commit" });
    await page.locator("#boot-hero h1").waitFor();
    await page.clock.pauseAt(600_000);
    await page.getByRole("button", { name: "Try again" }).click();
    await page.getByText("Studio’s server has not answered yet.").waitFor();
    arrive();
    await connectButton(page).waitFor();
    await mark(page);
    await breakPage(page, "everything");
    await page.locator("header [aria-haspopup]").last().click();
    await page.getByRole("heading", { name: "Studio stopped working" }).waitFor();
    await page.unroute(/version\.json/);
    await page.evaluate(() => void window.dispatchEvent(new Event("online")));
    await page.waitForTimeout(2000);
    expect(await marked(page)).toBe(true);
    expect(requestsFor(server, "/version.json")).toBe(0);
  });
});

describe.concurrent("a crash of Firmware while an update runs", { timeout: 3 * PATIENCE_MS }, () => {
  it("offers no reload, keeps the other sections shut, and leads back to the update", async ({ server, newPage }) => {
    const page = await newPage();
    const click = (name: string | RegExp) => page.getByRole("button", { name }).click();
    await page.goto(`${server.base}/?demo=tb&tab=firmware`);
    await click(/Use my own file/);
    // Studio ignores the second tap of a double tap.
    await page.waitForTimeout(500);
    await click("Use a demo file");
    await page.getByRole("heading", { level: 1, name: /^Install / }).waitFor();
    for (const box of await page.locator("main input[type=checkbox]").all()) await box.check();
    await click("Install now");
    const progress = page.locator("[data-update] [role=progressbar]");
    await progress.waitFor();
    // Whatever the section draws next fails, until `mend()`. The update itself is in the same
    // file, but React does not call it.
    await page.evaluate(() => {
      const { map } = Array.prototype;
      Array.prototype.map = function (this: unknown[], ...args: Parameters<typeof map>) {
        const { stack } = new Error();
        if (/FirmwareTab-/.test(stack!) && /vendor-react-/.test(stack!)) throw new Error("made up");
        return map.apply(this, args);
      } as typeof map;
      Object.assign(window, { mend: () => (Array.prototype.map = map) });
    });
    await page.getByRole("heading", { name: "This page stopped working" }).waitFor();
    // Longer than it takes to clean up after the crash.
    await page.waitForTimeout(500);
    const panel = page.locator("#panel-firmware");
    expect(await panel.innerText()).toContain("The firmware update may still be running.");
    expect(await panel.getByRole("button").allInnerTexts()).toEqual(["Try again", "Report this problem"]);
    expect(await page.locator("#tab-home").isDisabled()).toBe(true);
    await page.evaluate(() => (window as unknown as { mend(): void }).mend());
    await click("Try again");
    await page.locator("[data-update]").waitFor();
  });
});

describe.concurrent("a section that gets no answer", { timeout: 3 * PATIENCE_MS }, () => {
  const CONTROLS = /\/ControlsTab-.*\.js$/;
  /** Opens Controls and waits until Studio has said both that it loads and that it does not arrive. */
  async function openStalled(server: PagesServer, page: Page) {
    await page.goto(`${server.base}/?demo=tb`);
    await connected(page).waitFor();
    await mark(page);
    await page.locator("#tab-controls").click();
    await page.getByRole("status").getByText("Loading this page").waitFor();
    await page.getByRole("heading", { name: "This part of Studio could not be loaded" }).waitFor();
    expect(await page.locator("#panel-controls").innerText()).toContain("Studio’s server has not answered yet.");
  }
  const opened = async (page: Page) => {
    await until(async () => (await page.locator("#panel-controls button").count()) > 10, true);
    expect(await marked(page), "without a reload").toBe(true);
  };

  it("says so, and Try again asks the server anew", async ({ server, newPage }) => {
    server.fault = (url) => (CONTROLS.test(url) ? "hang" : undefined);
    const page = await newPage();
    await openStalled(server, page);
    // The first request never gets its answer. A new one would.
    server.fault = () => undefined;
    await page.getByRole("button", { name: "Try again" }).click();
    await opened(page);
  });

  it("opens by itself when the answer comes late", async ({ server, newPage }) => {
    const page = await newPage();
    const arrive = await hold(page, CONTROLS);
    await openStalled(server, page);
    arrive();
    await opened(page);
  });
});

describe.concurrent("a dialog whose code is missing", { timeout: 3 * PATIENCE_MS }, () => {
  const isDrawer = (url: string) => /\/ModelsDrawer-.*\.js$/.test(url);
  const openModels = async (page: Page) => {
    await page.locator("header [aria-haspopup]").last().click();
    await page.getByRole("menuitem", { name: "Supported models" }).click();
  };

  it("says so in a dialog, and leaves nothing behind when it is closed", async ({ server, newPage }) => {
    server.fault = (url) => (isDrawer(url) ? NOT_FOUND : undefined);
    const page = await newPage();
    await page.goto(server.base);
    await connectButton(page).waitFor();
    await openModels(page);
    const dialog = page.getByRole("dialog", { name: "This part of Studio could not be loaded" });
    await dialog.waitFor();
    const asked = () => server.requests.filter(isDrawer).length;
    const before = asked();
    await page.keyboard.press("Escape");
    await dialog.waitFor({ state: "detached" });
    // Studio tries again in the background, and fails again.
    await until(() => asked() >= before + 3, true);
    await page.waitForTimeout(500);
    expect(await page.getByRole("alert").count()).toBe(0);
    server.fault = () => undefined;
    await openModels(page);
    await page.getByRole("dialog", { name: "Supported models" }).waitFor();
  });

  it("can be given up on while it is still loading", async ({ server, newPage }) => {
    server.fault = (url) => (isDrawer(url) ? "hang" : undefined);
    const page = await newPage();
    await page.goto(server.base);
    await connectButton(page).waitFor();
    await openModels(page);
    await page.getByRole("dialog", { name: "Loading" }).waitFor();
    await page.keyboard.press("Escape");
    await until(() => page.getByRole("dialog").count(), 0);
  });
});

describe.concurrent("the help after a failed connection", { timeout: 3 * PATIENCE_MS }, () => {
  it("says so when it can't be loaded, and comes back", async ({ server, newPage }) => {
    server.fault = (url) => (/\/FailureHelp-.*\.js$/.test(url) ? NOT_FOUND : undefined);
    const closed = withBluetooth({ device: "windows", list: "close" });
    const page = await newPage({ userAgent: closed.userAgent });
    await closed.init(page.context());
    await page.goto(server.base);
    await connectButton(page).click();
    await page.getByRole("heading", { name: "This part of Studio could not be loaded" }).waitFor();
    // The steps are there as plain text, and the way in stays.
    await page.getByText("What to try", { exact: true }).waitFor();
    expect(await page.locator("[data-connect]").isEnabled()).toBe(true);
    server.fault = () => undefined;
    await page.getByRole("button", { name: "Try again" }).click();
    await page.getByRole("heading", { name: "Were your earbuds in the list?" }).waitFor();
  });
});

/** Texts that arrive after the first screen. */
const isLateText = (url: string) => /\/\w+-more-[\w-]+\.js$/.test(url);

describe.concurrent("texts", { timeout: 3 * PATIENCE_MS }, () => {
  it.for(["en-US", "zh-CN"])("are complete before the rest of the dictionary is there (%s)", async (locale, { server, newPage }) => {
    server.fault = (url) => (isLateText(url) ? "hang" : undefined);
    const page = await newPage({ locale, userAgent: serialBrowser.userAgent });
    await serialBrowser.init(page.context());
    await page.goto(server.base);
    await connectButton(page).waitFor();
    // A text that is not there yet would show as its key.
    const bareKeys = async () => {
      const shown = (await page.locator("#root").textContent())!;
      return Object.keys(EN).filter((key) => shown.includes(key));
    };
    expect(await bareKeys()).toEqual([]);
    // Everything that can be said about a connection that fails, too.
    await page.evaluate(() => {
      const requestPort = async () => {
        throw new DOMException("No port selected by the user.", "NotFoundError");
      };
      Object.defineProperty(navigator, "serial", { value: { requestPort, getPorts: async () => [] } });
    });
    await connectButton(page).click();
    await page.locator(".studio-copy .notice").first().waitFor();
    await page.locator("header [aria-haspopup]").last().click();
    await page.getByRole("menuitem").first().waitFor();
    expect(await bareKeys()).toEqual([]);
    // They were asked for, or are as soon as a busy computer gets to it.
    await until(() => server.requests.some(isLateText), true);
  });

  it("hold a section back until they are there, and are fetched again", async ({ server, newPage }) => {
    server.fault = (url) => (isLateText(url) ? NOT_FOUND : undefined);
    const page = await newPage();
    await page.goto(`${server.base}/?demo=tb&tab=controls`);
    await page.getByRole("heading", { name: "This part of Studio could not be loaded" }).waitFor();
    server.fault = () => undefined;
    await page.getByRole("button", { name: "Try again" }).click();
    await until(async () => (await page.locator("#panel-controls button").count()) > 10, true);
    expect(await page.locator("#panel-controls").innerText()).not.toMatch(/\bcontrols\.\w/);
  });

  it("change to the reader's language, however late it comes", async ({ server, newPage }) => {
    server.fault = (url) => (isLateText(url) ? NOT_FOUND : undefined);
    const page = await newPage({ locale: "zh-CN" });
    // Longer than a start waits.
    await page.route(/\/zh-(?!more)[\w-]+\.js$/, async (route) => {
      await new Promise((done) => setTimeout(done, 3500));
      await route.continue();
    });
    await page.goto(`${server.base}/?demo=tb&tab=controls`);
    // Studio tries again by itself, too: the button may already be Chinese.
    const retry = page.getByRole("button", { name: /^(Try again|重试)$/ });
    await retry.waitFor();
    server.fault = () => undefined;
    await retry.click();
    await page.locator('html[lang="zh-CN"] #panel-controls [role=switch]').first().waitFor();
    expect(await page.locator("#tab-controls").innerText()).toBe("控制");
  });
});

describe.concurrent("a connection that drops while Studio loads", { timeout: 3 * PATIENCE_MS }, () => {
  it("costs only the parts that were lost, not all of Studio once for each", async ({ server, newPage }) => {
    const parts = new Set([...release.keys()].filter((file) => /\/(?!index-|vendor-)[\w-]+\.js$/.test(file)).map((file) => `/${file}`));
    const lost = new Set<string>();
    server.fault = (url) => {
      if (!parts.has(url) || lost.has(url)) return undefined;
      lost.add(url);
      return NOT_FOUND;
    };
    const page = await newPage();
    await page.goto(`${server.base}/?demo=tb&tab=firmware`);
    await until(async () => (await page.locator("#panel-firmware button").count()) > 3, true);
    expect(lost.size).toBeGreaterThan(10);
    expect(mainRequests(server)).toBe(1);
    const most = Math.max(...[...lost].map((url) => requestsFor(server, url)));
    expect(most).toBeLessThanOrEqual(3);
  });
});

/** What a message on top of the page says. */
const messages = (page: Page) => page.locator(".toasts [data-tone]").allInnerTexts();

describe.concurrent("a language that does not arrive", { timeout: 3 * PATIENCE_MS }, () => {
  const isChinese = (url: string) => /\/zh-[\w-]+\.js$/.test(url);
  const pickChinese = async (page: Page) => {
    await page.locator("header [aria-haspopup=menu]").last().click();
    await page.getByRole("combobox", { name: "Language" }).selectOption("zh");
  };

  it("is explained once, and the old one stays", async ({ server, newPage }) => {
    server.fault = (url) => (isChinese(url) ? NOT_FOUND : undefined);
    const page = await newPage();
    await page.goto(server.base);
    await connectButton(page).waitFor();
    await pickChinese(page);
    await page.locator(".toasts [data-tone=warning]").waitFor();
    expect(await messages(page)).toEqual([expect.stringContaining("This language could not be loaded")]);
    expect(await page.evaluate(() => [document.documentElement.lang, localStorage.getItem("airreps.locale")])).toEqual(["en", null]);
    // The menu is still there, so it can be tried again.
    server.fault = () => undefined;
    await page.getByRole("combobox", { name: "Language" }).selectOption("zh");
    await page.locator('html[lang="zh-CN"]').waitFor();
    expect(await page.evaluate(() => localStorage.getItem("airreps.locale"))).toBe("zh");
  });
});

describe.concurrent("the first screen", { timeout: 3 * PATIENCE_MS }, () => {
  it.for([
    [390, 844],
    [820, 1100],
    [1440, 900],
  ])("shows the headline where the app draws it (%i px)", async ([width, height], { server, newPage }) => {
    const page = await newPage({ viewport: { width, height } });
    let arrive = () => {};
    const held = new Promise<void>((done) => (arrive = done));
    await page.route(`**${MAIN}`, async (route) => {
      await held;
      await route.continue();
    });
    await page.goto(server.base, { waitUntil: "commit" });
    const places = () =>
      page.evaluate(() => {
        const at = (selector: string) => {
          const { x, y, height } = document.querySelector(selector)!.getBoundingClientRect();
          return [x, y, height].map(Math.round);
        };
        const places = { mark: at("header img"), headline: at("h1"), text: at("h1 + p") };
        // On phones the picture closes the page, far below the first screen.
        return innerWidth < 640 ? places : { ...places, product: at(".studio-product") };
      });
    await until(() => page.evaluate(() => getComputedStyle(document.body).backgroundColor), "rgb(21, 21, 21)");
    await page.evaluate(() => document.fonts.ready);
    const before = await places();
    arrive();
    await connectButton(page).waitFor();
    expect(await places()).toEqual(before);
  });

  it("does not promise the start page to someone who opens a section", async ({ server, newPage }) => {
    server.fault = (url) => (url === MAIN ? "hang" : undefined);
    const page = await newPage();
    await page.goto(`${server.base}/?tab=eq`, { waitUntil: "commit" });
    await page.locator("#boot-section").waitFor();
    await until(() => page.locator("#boot-hero").isVisible(), false);
  });

  it("keeps the main script small", () => {
    // Everyone waits for it before Studio can be used. New sections and dialogs belong in
    // files of their own: `lazyView` in src/lazyView.tsx.
    expect(Math.round(gzipSync(release.get(MAIN.slice(1))!).length / 1024)).toBeLessThan(150);
  });
});

describe.concurrent("Firmware", { timeout: 3 * PATIENCE_MS }, () => {
  it("does not open before every other part of Studio is in memory", async ({ server, newPage }) => {
    server.fault = (url) => (/\/EqTab-.*\.js$/.test(url) ? NOT_FOUND : undefined);
    const page = await newPage();
    await page.goto(`${server.base}/?demo=tb&tab=firmware`);
    await page.getByText("This part of Studio could not be loaded").waitFor();
    expect(await page.locator("#panel-firmware button").allInnerTexts()).toEqual(["Try again", "Reload page"]);
    server.fault = () => undefined;
    await page.getByRole("button", { name: "Try again" }).click();
    await until(async () => (await page.locator("#panel-firmware button").count()) > 3, true);
  });
});

/** Everything that says something about the connection to the server. */
const notice = (page: Page) => page.locator("main > .notice-info").first();

describe.concurrent("the offline copy", { timeout: 3 * PATIENCE_MS }, () => {
  /** Opens Studio and waits until this release is saved. */
  async function visitAndSave(server: PagesServer, page: Page) {
    await page.addInitScript(() => localStorage.setItem("airreps.offline", "1"));
    await page.goto(server.base);
    await savedReleases(page, 1);
  }
  const releases = (page: Page) =>
    page.evaluate(async () => {
      const names = (await caches.keys()).filter((name) => name.startsWith("studio-shell-"));
      const complete = await Promise.all(names.map(async (name) => (await caches.open(name)).match("./__complete")));
      return complete.filter(Boolean).length;
    });
  const savedReleases = (page: Page, count: number) => until(() => releases(page), count);
  const controlled = (page: Page) => until(() => page.evaluate(() => !!navigator.serviceWorker.controller), true);
  /** No worker is on its way in. Once, a page that loaded while one took over got no answer (v2.7.0 checks). */
  const settled = (page: Page) =>
    until(
      () =>
        page.evaluate(async () => {
          const all = await navigator.serviceWorker.getRegistrations();
          return all.length === 1 && !all[0].installing && !all[0].waiting && all[0].active?.state === "activated";
        }),
      true,
    );
  const nothingLeft = (page: Page) =>
    until(
      () => page.evaluate(async () => [(await navigator.serviceWorker.getRegistrations()).length, (await caches.keys()).length]),
      [0, 0],
    );

  it("opens Studio without internet after one visit, with every section and the chimes", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    await server.stop();
    await page.context().setOffline(true);
    await page.goto(`${server.base}/?demo=tb&tab=eq`);
    await connected(page).waitFor();
    expect(await notice(page).innerText()).toMatch(/^You are offline\. This is the saved copy, version \d/);
    for (const tab of ["controls", "eq", "firmware", "identity", "home"]) {
      await page.locator(`#tab-${tab}`).click();
      await page.locator(`#panel-${tab}:not(:has(.skeleton))`).waitFor();
      expect(await page.getByRole("alert").count()).toBe(0);
    }
    const chime = [...release.keys()].find((file) => file.startsWith("chimes/"))!;
    expect(await page.evaluate(async (url) => (await fetch(url)).status, `./${chime}`)).toBe(200);
  });

  it("saves the reader's language with the first visit, and no other one", async ({ server, newPage }) => {
    const english = await newPage();
    await visitAndSave(server, english);
    const languages = await english.evaluate(async () => {
      const [cache] = await Promise.all((await caches.keys()).map((name) => caches.open(name)));
      return (await cache.keys()).filter((request) => /\/zh-/.test(request.url)).length;
    });
    expect(languages).toBe(0);

    const chinese = await newPage({ locale: "zh-CN" });
    await visitAndSave(server, chinese);
    await server.stop();
    await chinese.context().setOffline(true);
    await chinese.goto(server.base);
    await chinese.getByRole("button", { name: "连接耳机" }).waitFor();
    expect(await notice(chinese).innerText()).toMatch(/^你已离线/);
    await chinese.goto(`${server.base}/?tab=firmware`);
    await chinese.locator("#panel-firmware:not(:has(.skeleton)) button").first().waitFor();
    expect(await chinese.getByRole("alert").count()).toBe(0);
  });

  it("opens the saved copy when the server is broken or silent, and only then", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    await controlled(page);
    server.fault = (url) => (url === "/" ? { status: 503, body: "Service unavailable" } : undefined);
    await page.reload();
    await connectButton(page).waitFor();
    expect(await notice(page).innerText()).toMatch(/^Studio’s server did not answer/);
    server.fault = (url) => (url === "/" ? "hang" : undefined);
    const start = Date.now();
    await page.reload();
    await connectButton(page).waitFor();
    expect(Date.now() - start).toBeGreaterThan(3500);
    // Back to normal: the page from the server again, without the notice.
    server.fault = () => undefined;
    await page.reload();
    await connectButton(page).waitFor();
    expect(await notice(page).count()).toBe(0);
  });

  it("shows a new version on the next visit and leaves open tabs alone", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    await controlled(page);
    await mark(page);
    // The old files are gone from the server, as if the deploy did not keep them.
    server.release = await nextRelease(release);
    const visitor = await page.context().newPage();
    await visitor.goto(server.base);
    await connectButton(visitor).waitFor();
    expect(await visitor.locator("script[type=module][src]").getAttribute("src")).toContain("NextOne1");
    await savedReleases(visitor, 2);
    expect(await marked(page)).toBe(true);
    expect(
      await page.evaluate(async (url) => (await fetch(url)).status, MAIN),
      "the old tab still gets the files of its own version",
    ).toBe(200);
  });

  it("does not save half a deploy, or a page under a script's name", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    const next = await nextRelease(release);
    server.release = next;
    const visit = async () => {
      const visitor = await page.context().newPage();
      await visitor.goto(server.base);
      const result = await visitor.evaluate(async () => {
        const registration = (await navigator.serviceWorker.getRegistration())!;
        await registration.update();
        const worker = registration.installing!;
        await new Promise((done) => worker.addEventListener("statechange", done, { once: true }));
        return worker.state;
      });
      const count = await releases(visitor);
      await visitor.close();
      return [result, count];
    };
    const lazy = [...next.keys()].find((file) => file.startsWith("assets/webmcp-"))!;
    server.fault = (url) => (url === `/${lazy}` ? NOT_FOUND : undefined);
    expect(await visit()).toEqual(["redundant", 1]);
    server.fault = (url) => (url === `/${lazy}` ? { body: "<!doctype html>", headers: { "content-type": "text/javascript" } } : undefined);
    expect(await visit()).toEqual(["redundant", 1]);
  });

  it("never answers for firmware or for the version check", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    await controlled(page);
    const fromWorker: Record<string, boolean> = {};
    page.on("response", (response) => (fromWorker[new URL(response.url()).pathname] = response.fromServiceWorker()));
    await page.evaluate(() =>
      Promise.all(["./firmware/some.bin", "./version.json", "./sw.js", "./chips/flycc.png"].map((url) => fetch(url))),
    );
    expect(fromWorker).toEqual({
      "/firmware/some.bin": false,
      "/version.json": false,
      "/sw.js": false,
      "/chips/flycc.png": true,
    });
  });

  it("goes away with the off switch, without reloading the page", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    server.release = await nextRelease(release, "off");
    const visitor = await page.context().newPage();
    // As in a build with the switch off (offline.ts): the browser has to find the worker by itself.
    await visitor.addInitScript(() => {
      navigator.serviceWorker.register = () => new Promise(() => {});
    });
    await visitor.goto(server.base);
    await connectButton(visitor).waitFor();
    await mark(visitor);
    await nothingLeft(visitor);
    expect(await marked(visitor)).toBe(true);
  });

  it("goes away with the second switch, in the page itself", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    const html = new TextDecoder().decode(release.get("index.html"));
    const off = html.replace('name="studio-offline" content="on"', 'name="studio-offline" content="off"');
    expect(off).not.toBe(html);
    server.release = new Map(release).set("index.html", new TextEncoder().encode(off));
    await page.goto(`${server.base}/?demo=tb&tab=firmware`);
    // The worker still answers this page. It must not start a new copy with what it fetches.
    await page.locator("#panel-firmware:not(:has(.skeleton))").waitFor();
    await page.locator("header select, header [aria-haspopup]").last().click();
    await page.locator("select").first().selectOption("zh");
    await page.locator('html[lang="zh-CN"]').waitFor();
    await nothingLeft(page);
  });

  it("is removed by the support link, settings are not", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    await page.evaluate(() => localStorage.setItem("airreps.locale", "en"));
    await page.goto(`${server.base}/?tab=eq&reset=1`);
    await page.getByText("Studio was reset").waitFor();
    expect(page.url()).toBe(`${server.base}/?tab=eq`);
    expect(await page.evaluate(() => localStorage.getItem("airreps.locale"))).toBe("en");
    // A fresh copy takes its place.
    await savedReleases(page, 1);
  });

  it("is saved anew after the support link, also while another tab keeps the old worker", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    await controlled(page);
    const other = await page.context().newPage();
    await other.goto(`${server.base}/?demo=tb`);
    await controlled(other);
    await page.goto(`${server.base}/?tab=eq&reset=1`);
    await page.getByText("Studio was reset").waitFor();
    await savedReleases(page, 1);
    await settled(page);
    await controlled(page);
    await server.stop();
    await page.goto(server.base);
    await connectButton(page).waitFor();
  });

  it("stays when the support link is opened without internet, and Studio says that", async ({ server, newPage }) => {
    const page = await newPage();
    await visitAndSave(server, page);
    await controlled(page);
    await server.stop();
    await page.goto(`${server.base}/?tab=eq&reset=1`);
    await page.getByText("Studio was not reset").waitFor();
    expect(await page.getByText("Studio was reset").count()).toBe(0);
    expect(page.url()).toBe(`${server.base}/?tab=eq`);
    expect(await releases(page)).toBe(1);
  });
});

describe.concurrent("a new version while Studio is open", { timeout: 3 * PATIENCE_MS }, () => {
  it("is mentioned in one line, but not while earbuds are connected", async ({ server, newPage }) => {
    const page = await newPage({ userAgent: serialBrowser.userAgent });
    await serialBrowser.init(page.context());
    await page.clock.install();
    await page.goto(`${server.base}/?demo=tb`);
    await page.clock.runFor(5000);
    await connected(page).waitFor();
    // A deploy takes away what the page has not loaded yet. Missing parts have their own tests above.
    await page.waitForLoadState("networkidle");
    server.release = await nextRelease(release);
    const comeBack = () => page.evaluate(() => window.dispatchEvent(new Event("focus")));
    await comeBack();
    expect(server.requests).not.toContain("/version.json");
    await page.clock.fastForward("31:00");
    await comeBack();
    await until(() => server.requests.includes("/version.json"), true);
    expect(await notice(page).count()).toBe(0);
    await page.locator("header [aria-haspopup]").last().click();
    await page.getByRole("menuitem", { name: "Leave demo" }).click();
    await page.getByText("A new version of Studio is ready").waitFor();
    // While someone picks their earbuds the line stays where it is, but can't reload the page.
    const reload = notice(page).getByRole("button", { name: "Reload" });
    await page.evaluate(() => {
      const picker = new Promise<never>((_, reject) => {
        window.addEventListener("cancel-picker", () => reject(new DOMException("No port selected", "NotFoundError")));
      });
      (navigator as unknown as { serial: { requestPort(): Promise<never> } }).serial.requestPort = () => picker;
    });
    await connectButton(page).click();
    await until(() => reload.isDisabled(), true);
    await page.evaluate(() => window.dispatchEvent(new Event("cancel-picker")));
    await until(() => reload.isEnabled(), true);
    await reload.click();
    await page.locator(`script[type=module][src*="NextOne1"]`).waitFor({ state: "attached" });
  });
});

describe.concurrent("installing", { timeout: 3 * PATIENCE_MS }, () => {
  it("is a row in the menu, only when the browser offers it and nothing is connected", async ({ server, newPage }) => {
    const page = await newPage();
    await page.goto(server.base);
    const menu = page.locator("header [aria-haspopup]").last();
    const row = page.getByRole("menuitem", { name: "Install Studio" });
    await menu.click();
    expect(await page.getByRole("menuitem").count()).toBeGreaterThan(0);
    expect(await row.count()).toBe(0);
    await page.keyboard.press("Escape");
    const shown = await page.evaluate(() => {
      const offer = Object.assign(new Event("beforeinstallprompt", { cancelable: true }), {
        prompt: async () => void document.body.setAttribute("data-asked", ""),
      });
      return window.dispatchEvent(offer);
    });
    expect(shown, "the browser's own banner").toBe(false);
    await menu.click();
    await row.click();
    await page.locator("body[data-asked]").waitFor();
    await menu.click();
    expect(await row.count()).toBe(0);
  });

  it("opens a shortcut of the icon in the window that is already there", async ({ server, newPage }) => {
    const page = await newPage();
    await page.addInitScript(() => {
      const setConsumer = (consumer: unknown) => Object.assign(window, { launch: consumer });
      Object.defineProperty(window, "launchQueue", { value: { setConsumer } });
    });
    await page.goto(`${server.base}/?demo=tb`);
    await connected(page).waitFor();
    const launch = (targetURL: string) =>
      page.evaluate((url) => (window as unknown as { launch(l: { targetURL: string }): void }).launch({ targetURL: url }), targetURL);
    const { shortcuts, start_url } = JSON.parse(new TextDecoder().decode(release.get("manifest.webmanifest")));
    await launch(new URL(shortcuts[0].url, server.base).href);
    await page.locator("#panel-eq").waitFor();
    expect(await connected(page).count()).toBe(1);
    // The icon itself only brings the window to the front.
    await launch(new URL(start_url, server.base).href);
    await page.waitForTimeout(300);
    expect(await page.locator("#panel-eq").count()).toBe(1);
  });
});

/** What Google Translate does to a page: every text becomes `<font><font>…</font></font>`. */
function translatePage() {
  const mine = new WeakSet<Node>();
  const translate = (node: Node) => {
    const parent = node.parentElement;
    if (!parent || mine.has(node) || !node.nodeValue?.trim()) return;
    if (parent.closest("script, style, select, textarea, [translate=no]")) return;
    const text = document.createTextNode(`ü${node.nodeValue}`);
    mine.add(text);
    const [outer, inner] = [document.createElement("font"), document.createElement("font")];
    inner.append(text);
    outer.append(inner);
    (node as Text).replaceWith(outer);
  };
  const all = (root: Node) => {
    const walker = document.createTreeWalker(root, NodeFilter.SHOW_TEXT);
    const found: Node[] = [];
    while (walker.nextNode()) found.push(walker.currentNode);
    found.forEach(translate);
  };
  all(document.body);
  new MutationObserver((records) => {
    for (const { addedNodes } of records) {
      for (const node of addedNodes) {
        if (node.nodeType === Node.TEXT_NODE) translate(node);
        else all(node);
      }
    }
  }).observe(document.body, { childList: true, subtree: true });
}

describe.concurrent("a page translated by the browser", { timeout: 3 * PATIENCE_MS }, () => {
  it("survives every section and every switch of the demo earbuds", async ({ server, newPage }) => {
    const page = await newPage();
    const errors: string[] = [];
    page.on("pageerror", (e) => errors.push(String(e)));
    await page.goto(`${server.base}/?demo=tb`);
    await connected(page).waitFor();
    await page.evaluate(translatePage);
    await page.locator("#tab-home font").first().waitFor();
    for (const tab of ["controls", "eq", "firmware", "identity", "home"]) {
      await page.locator(`#tab-${tab}`).click();
      const panel = page.locator(`#panel-${tab}:not(:has(.skeleton))`);
      await panel.waitFor();
      await panel.locator("font").first().waitFor();
      const choices = panel.locator("button[role=switch]:enabled, button[role=radio]:enabled, .seg-btn:enabled");
      for (let i = 0; i < Math.min(await choices.count(), 12); i++) {
        await choices.nth(i).click({ timeout: 2000 }).catch(() => {});
      }
      expect(await page.locator("#root > header").count(), `after ${tab}`).toBe(1);
      expect(await page.getByRole("heading", { name: "This page stopped working" }).count()).toBe(0);
    }
    expect(errors).toEqual([]);
  });

  it("shows changing texts, removes old ones and keeps the order", async ({ server, newPage }) => {
    // React itself against the guard, without waiting for a flash: the menu of languages
    // changes every text of the page at once.
    const page = await newPage();
    await page.goto(server.base);
    await connectButton(page).waitFor();
    await page.evaluate(translatePage);
    await page.locator(".studio-connect font").first().waitFor();
    await page.locator("header [aria-haspopup]").last().click();
    const language = page.locator("select").first();
    // More than once: a percentage changes a hundred times.
    for (const [id, text] of [["zh", /^ü[^A-Za-z]+$/], ["en", /^üConnect earbuds$/], ["zh", /^ü[^A-Za-z]+$/]] as const) {
      await language.selectOption(id);
      await until(async () => text.test(await connectButton(page).innerText()), true);
    }
    expect(await page.locator("h1").innerText()).not.toMatch(/Your/);
  });
});

describe.concurrent("the content security policy", { timeout: 3 * PATIENCE_MS }, () => {
  const DEMOS: Demo[] = ["tb", "huilian", "hr", "bluetrum"];
  it.for(DEMOS)("would block nothing Studio needs (%s)", async (demo, { server, newPage }) => {
    server.enforcePolicy = true;
    const page = await newPage();
    const complaints: string[] = [];
    page.on("console", (message) => {
      if (/policy|unrecognized feature|refused/i.test(message.text())) complaints.push(message.text());
    });
    await page.goto(`${server.base}/?demo=${demo}`);
    await connected(page).waitFor();
    for (const tab of ["controls", "eq", "firmware", "identity", "home"]) {
      await page.locator(`#tab-${tab}`).click();
      await page.locator(`#panel-${tab}:not(:has(.skeleton))`).waitFor();
    }
    await page.goto(`${server.base}/?report`);
    await page.getByRole("dialog").waitFor();
    expect(complaints).toEqual([]);
  });

  it("leaves Studio what it needs", async ({ server, newPage }) => {
    const page = await newPage();
    await page.goto(server.base);
    const allowed = await page.evaluate(() => {
      const policy = (document as unknown as { featurePolicy: { allowsFeature(name: string): boolean } }).featurePolicy;
      return ["serial", "screen-wake-lock", "clipboard-read", "clipboard-write", "camera"].filter((f) => policy.allowsFeature(f));
    });
    expect(allowed).toEqual(["serial", "screen-wake-lock", "clipboard-read", "clipboard-write"]);
  });
});
