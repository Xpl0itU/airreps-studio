import type { Locator, Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { withBluetooth } from "./bluetooth";
import { openStudio, startBrowser, stopBrowser, type OpenOptions } from "./harness";

beforeAll(startBrowser);
afterAll(stopBrowser);

const INTAKE = "https://reports.airpodsreplicas.com/**";
const KEY = "a".repeat(32);
const SENT = { ok: true, id: "AR-7F3K2Q", statusKey: KEY, dropped: [], retentionDays: 90 };

/** Scrolling and closing take longer than a second on a busy machine. */
const eventually = <T>(what: () => Promise<T>) => expect.poll(what, { timeout: 15_000 });

const hasFocus = (what: Locator) => what.evaluate((el) => el === document.activeElement);

/** Whether all of it is between the head and the footer of the dialog. */
const inView = (what: Locator) =>
  what.evaluate((el) => {
    const [box, body] = [el, el.closest(".report-body")!].map((x) => x.getBoundingClientRect());
    return box.top >= body.top && box.bottom <= body.bottom;
  });

interface Answers {
  send?: [number, object];
  status?: object[];
}

/** Answers in place of the report server and keeps what the app asked. */
async function fakeIntake(page: Page, answers: Answers) {
  const seen: { sent: string[]; asked: string[] } = { sent: [], asked: [] };
  await page.route(INTAKE, async (route) => {
    const request = route.request();
    const headers = { "access-control-allow-origin": "*", "access-control-allow-headers": "content-type" };
    if (request.method() === "OPTIONS") return route.fulfill({ status: 204, headers });
    const body = request.postDataBuffer()?.toString("utf8") ?? "";
    if (request.url().endsWith("/reports/status")) {
      seen.asked.push(body);
      return answers.status
        ? route.fulfill({ status: 200, headers, json: { ok: true, reports: answers.status } })
        : route.abort();
    }
    seen.sent.push(body);
    if (!answers.send) return route.abort();
    const [status, json] = answers.send;
    return route.fulfill({ status, headers, json });
  });
  return seen;
}

/** Opened from the header, so nothing depends on how fast a deep link opens the form. */
async function openForm(options: OpenOptions, answers: Answers = {}) {
  const studio = await openStudio(options);
  const seen = await fakeIntake(studio.page, answers);
  await studio.page.getByRole("button", { name: /^(Report a problem|反馈问题)$/ }).first().click();
  const dialog = studio.page.getByRole("dialog");
  // The form itself: something else may stand in for it while its code is still loading.
  await dialog.locator("textarea").waitFor();
  return { ...studio, seen, dialog };
}

const myReport = (state: string) =>
  JSON.stringify({
    checkedAt: Date.now(),
    reports: [{ id: "AR-7F3K2Q", key: KEY, sentAt: Date.now() - 86_400_000, category: "sound", state, news: false }],
  });

/** An iPhone with Safari: no way to reach the earbuds at all. */
async function pretendIPhone(page: Page) {
  await page.addInitScript(() => {
    const ua = "Mozilla/5.0 (iPhone; CPU iPhone OS 26_1 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/26.1 Mobile/15E148 Safari/604.1";
    Object.defineProperty(navigator, "userAgent", { get: () => ua });
    for (const api of ["serial", "bluetooth"]) delete (Navigator.prototype as unknown as Record<string, unknown>)[api];
  });
  await page.reload();
}

/** Pastes or drops files where the cursor is, the way the browser would hand them over. */
const hand = (page: Page, kind: "paste" | "drop", what: { image?: boolean; text?: string; pdf?: boolean }) =>
  page.evaluate(
    async ([kind, what]) => {
      const data = new DataTransfer();
      if (what.text) data.items.add(what.text, "text/plain");
      if (what.pdf) data.items.add(new File(["%PDF-"], "invoice.pdf", { type: "application/pdf" }));
      if (what.image) {
        const canvas = Object.assign(document.createElement("canvas"), { width: 40, height: 30 });
        canvas.getContext("2d")!.fillRect(0, 0, 40, 30);
        const blob = await new Promise<Blob>((done) => canvas.toBlob((b) => done(b!)));
        data.items.add(new File([blob], "shot.png", { type: "image/png" }));
      }
      const init = { bubbles: true, cancelable: true };
      const event =
        kind === "paste"
          ? new ClipboardEvent("paste", { ...init, clipboardData: data })
          : new DragEvent("drop", { ...init, dataTransfer: data });
      // True when Studio took it, false when the browser goes on to insert the text.
      return !(document.activeElement ?? document.body).dispatchEvent(event);
    },
    [kind, what] as const,
  );

describe("report a problem", () => {
  it("fits a 320 px phone with fields a thumb can hit", async () => {
    const { page, dialog, errors, close } = await openForm({ width: 320, height: 640, touch: true });
    const found = await dialog.evaluate((el) => ({
      sideways: Math.max(el.scrollWidth - el.clientWidth, document.documentElement.scrollWidth - innerWidth),
      small: [...el.querySelectorAll<HTMLElement>("button, select, textarea, label:has(input[type=radio]), input[type=text]:not([tabindex])")]
        // Not the drawn size: that is smaller while the dialog is still opening.
        .filter((x) => x.getClientRects().length > 0 && x.offsetHeight < 40)
        .map((x) => x.textContent),
    }));
    expect(found).toEqual({ sideways: 0, small: [] });
    expect(await page.evaluate(() => getComputedStyle(document.querySelector("textarea")!).fontSize)).toBe("16px");
    expect(errors).toEqual([]);
    await close();
  });

  it("works from the keyboard, keeps the draft and gives the focus back", async () => {
    const { page, dialog, close } = await openForm({});
    await page.keyboard.press("ArrowDown");
    expect(await dialog.getByRole("radio", { checked: true }).getAttribute("value")).toBe("firmware");
    await dialog.getByRole("button", { name: "Send report" }).press("Enter");
    // Refused, and the cursor is where something is missing.
    await eventually(() => hasFocus(dialog.locator("textarea"))).toBe(true);
    await page.keyboard.type("It stops at 40%");
    await page.keyboard.press("Escape");
    await eventually(() => dialog.count()).toBe(0);
    const opener = page.getByRole("button", { name: "Report a problem" }).first();
    expect(await hasFocus(opener)).toBe(true);
    await opener.press("Enter");
    expect(await dialog.locator("textarea").inputValue()).toBe("It stops at 40%");
    await close();
  });

  it("lists the models with their maker in Chinese, and still sends the name everybody knows", async () => {
    const { page, dialog, seen, close } = await openForm({ locale: "zh-CN", width: 320, height: 640, touch: true }, { send: [201, SENT] });
    await dialog.getByRole("radio").first().check();
    await dialog.locator("textarea").fill("耳机连接不上。");
    const model = dialog.locator("#report-model");
    await model.selectOption({ label: "AirPods Pro 3 SE / V5.5 / Pro 2 V4.2 Bluetrum · 中科蓝讯" });
    expect(await page.evaluate(() => document.documentElement.scrollWidth)).toBe(320);
    await dialog.getByRole("button", { name: "查看" }).click();
    await dialog.getByText(/^Chromium|^Chrome/).filter({ hasText: "、" }).waitFor();
    await dialog.getByRole("button", { name: "发送" }).click();
    await dialog.getByText(SENT.id).waitFor();
    expect(seen.sent[0]).toContain('"saidModel":"AirPods Pro 3 SE / V5.5 / Pro 2 V4.2 Bluetrum"');
    await close();
  });

  it("sends a report and then shows what became of it", async () => {
    const answers: Answers = {
      send: [201, SENT],
      status: [{ id: SENT.id, state: "needs-answer", questions: ["model", "screenshot"] }],
    };
    const { page, dialog, seen, errors, close } = await openForm({ demo: "tb" }, answers);
    await dialog.getByRole("radio", { name: "Sound or EQ" }).check();
    await dialog.locator("textarea").fill("The left earbud is much quieter.");
    await dialog.getByLabel("How can we reach you?").fill("someone_01");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByText(SENT.id).waitFor();
    expect(seen.sent[0]).toContain("The left earbud is much quieter.");
    // The focus goes to the button, and with it a screen reader hears that it worked.
    const copy = dialog.getByRole("button", { name: "Copy the ID" });
    await eventually(() => hasFocus(copy)).toBe(true);
    const said = await copy.evaluate((el) =>
      el.getAttribute("aria-describedby")!.split(" ").map((id) => document.getElementById(id)!.textContent).join(" "),
    );
    expect(said).toMatch(/^Report sent Thank you/);
    await dialog.getByRole("button", { name: "Done" }).click();

    // Something else is half written meanwhile. It must not end up in the answer.
    const openMine = async () => {
      await page.getByRole("button", { name: "Report a problem" }).first().click();
      return dialog.getByRole("button", { name: /Your reports/ });
    };
    await openMine();
    await dialog.locator("textarea").fill("Another problem.");
    await dialog.getByRole("button", { name: /Your reports/ }).click();
    await dialog.getByText("Needs more details").waitFor();
    expect(JSON.parse(seen.asked[0])).toEqual({ reports: [{ id: SENT.id, key: KEY }] });
    await dialog.getByText(/The product name from the shop/).waitFor();
    await dialog.getByRole("button", { name: "Send more details" }).click();

    await dialog.getByText(`About your report ${SENT.id}`).waitFor();
    expect(await dialog.getByText(/The product name from the shop/).isVisible()).toBe(true);
    const answer = dialog.getByLabel("Your answer");
    expect(await answer.inputValue()).toBe("");
    expect(await hasFocus(answer)).toBe(true);
    await dialog.getByRole("button", { name: "Send report" }).click();
    expect(seen.sent).toHaveLength(1);
    await answer.fill("AirPods Pro 3 V7 TB");
    answers.send = [201, { ...SENT, id: "AR-9HJ4MN" }];
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByRole("button", { name: "Done" }).click();
    expect(seen.sent[1]).toContain(`"context":{"source":"follow-up","message":"${SENT.id}"}`);

    await (await openMine()).click();
    await dialog.getByText("You sent more details").waitFor();
    expect(await dialog.getByRole("button", { name: "Send more details" }).count()).toBe(0);
    await dialog.getByRole("button", { name: "Back" }).click();
    expect(await dialog.locator("textarea").inputValue()).toBe("Another problem.");
    expect(errors).toEqual([]);
    await close();
  });

  it("asks for news when Studio opens, and marks the button", async () => {
    const { page, close } = await openStudio({ storage: { "airreps.myReports": myReport("received").replace(/"checkedAt":\d+/, '"checkedAt":0') } });
    // The harness blocked that first question. Ask again with a server that answers.
    await fakeIntake(page, { status: [{ id: "AR-7F3K2Q", state: "fixed", fixedIn: "1.0.0" }] });
    await page.reload();
    await page.getByRole("button", { name: /There is news about a report/ }).click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("button", { name: /There is news/ }).click();
    await dialog.getByText(/Fixed in Studio 1\.0\.0\. You have that version/).waitFor();
    await dialog.getByRole("button", { name: "Back" }).press("Enter");
    // Seen, and the keyboard is back where it came from.
    const link = dialog.getByRole("button", { name: /See what became of them/ });
    await eventually(() => hasFocus(link)).toBe(true);
    // Escape and the browser's Back button go the same way, and only then close the dialog.
    for (const leave of [() => page.keyboard.press("Escape"), () => page.goBack()]) {
      await page.waitForTimeout(450); // A second tap on the same spot this soon is not taken.
      await link.click();
      await dialog.getByRole("heading", { name: "Your reports" }).waitFor();
      await leave();
      await dialog.getByRole("heading", { name: "Report a problem" }).waitFor();
    }
    await page.goBack();
    await eventually(() => dialog.count()).toBe(0);
    await close();
  });

  it("says so when the server can't be asked, and keeps the last state", async () => {
    const { dialog, close } = await openForm({ storage: { "airreps.myReports": myReport("looking") } });
    await dialog.getByRole("button", { name: /Your reports/ }).click();
    await dialog.getByText(/could not reach the report server/).waitFor();
    expect(await dialog.getByText("We are looking at it").isVisible()).toBe(true);
    // The bin can be taken back until the page is left.
    const bin = dialog.getByRole("button", { name: "Remove AR-7F3K2Q from this list" });
    await bin.click();
    await dialog.getByRole("button", { name: "Undo" }).press("Enter");
    expect(await dialog.getByText("We are looking at it").isVisible()).toBe(true);
    await bin.click();
    await dialog.getByText("Removed from this list: AR-7F3K2Q").waitFor();
    await dialog.getByRole("button", { name: "Back" }).click();
    expect(await dialog.getByRole("button", { name: /Your reports/ }).count()).toBe(0);
    await close();
  });

  it("answers a known problem before it takes a report", async () => {
    const { page, close } = await openStudio({ width: 390, height: 844, touch: true });
    const seen = await fakeIntake(page, { send: [201, SENT] });
    await pretendIPhone(page);
    await page.getByRole("button", { name: "Report a problem" }).first().click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("radio", { name: "Won’t connect" }).check();
    await dialog.getByText("This browser can’t connect on an iPhone or iPad").waitFor();
    expect(await dialog.locator("textarea").count()).toBe(0);

    await dialog.getByRole("button", { name: "That solved it" }).click();
    await eventually(() => dialog.count()).toBe(0);
    expect(seen.sent).toEqual([]);

    await page.getByRole("button", { name: "Report a problem" }).first().click();
    await dialog.getByRole("radio", { name: "Won’t connect" }).check();
    // A double tap: the second one lands on "Cancel", which has just taken the place of the button.
    await dialog.getByRole("button", { name: "Send anyway" }).dblclick();
    await dialog.locator("textarea").fill("Bluefy does not work for me either.");
    await dialog.locator("#report-model").selectOption("AirPods Pro 3 V7 TB");
    // Nobody types that fast: Studio takes a press this soon for a third tap.
    await page.waitForTimeout(450);
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByText(SENT.id).waitFor();
    expect(seen.sent[0]).toContain('"answerShown":"iphone-browser"');
    await close();
  });

  it("never hides what was already written behind an answer", async () => {
    const { page, close } = await openStudio({ width: 390, height: 844, touch: true });
    await pretendIPhone(page);
    await page.getByRole("button", { name: "Report a problem" }).first().click();
    const dialog = page.getByRole("dialog");
    await dialog.locator("textarea").fill("It never finds my earbuds.");
    await dialog.getByRole("radio", { name: "Won’t connect" }).check();
    await dialog.getByText("This browser can’t connect on an iPhone or iPad").waitFor();
    expect(await dialog.locator("textarea").inputValue()).toBe("It never finds my earbuds.");
    expect(await dialog.getByRole("button", { name: "Send report" }).isVisible()).toBe(true);
    await close();
  });

  it("answers from how the last try ended, and leads back to connecting", async () => {
    const { page, close } = await openStudio({
      width: 360, height: 740, touch: true, ...withBluetooth({ device: "windows" }),
    });
    await page.evaluate(() => {
      const serial = (navigator as unknown as { serial: { requestPort: () => Promise<never> } }).serial;
      // A list that was open for a moment and then closed.
      serial.requestPort = () =>
        new Promise((_, reject) =>
          setTimeout(() => {
            reject(new DOMException("No port selected by the user.", "NotFoundError"));
            document.documentElement.dataset.listClosed = "";
          }, 300),
        );
    });
    await page.getByRole("button", { name: "Connect earbuds" }).first().click();
    await page.locator("html[data-list-closed]").waitFor();
    await page.getByRole("button", { name: "Report a problem" }).first().click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("radio", { name: "Won’t connect" }).check();
    await dialog.getByText("Are your earbuds missing from the list?").waitFor();
    await dialog.getByRole("button", { name: "Open Home" }).click();
    await eventually(() => dialog.count()).toBe(0);
    expect(await page.getByRole("button", { name: "Connect earbuds" }).first().isVisible()).toBe(true);
    await close();
  });

  it("asks which earbuds did not connect, whatever kind of problem is chosen", async () => {
    const tried = ["winPair", "winRepair", "winOthers", "linuxPair", "linuxRepair", "stepCloseApps"].map((k) => `guide.${k}`);
    const { page, errors, close } = await openStudio({
      width: 360, height: 740, touch: true, ...withBluetooth({ device: "windows" }),
      // Every step was done, so the help ends with the report.
      storage: {
        "airreps.connectJournal": JSON.stringify({ attempts: [], tried, listed: { webserial: false }, at: Date.now() }),
      },
    });
    const seen = await fakeIntake(page, { send: [201, SENT] });
    await page.evaluate(() => {
      const serial = (navigator as unknown as { serial: { requestPort: () => Promise<never> } }).serial;
      serial.requestPort = () => Promise.reject(new DOMException("No port selected by the user.", "NotFoundError"));
    });
    await page.getByRole("button", { name: "Connect earbuds" }).first().click();
    await page.getByRole("button", { name: "Report this problem" }).first().click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("radio", { name: "Studio itself" }).check();
    await dialog.locator("textarea").fill("It does not find my earbuds.");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByRole("alert").getByText("Choose your earbuds, or “I’m not sure”.").waitFor();
    const model = dialog.locator("#report-model");
    expect(await hasFocus(model)).toBe(true);
    await eventually(() => inView(dialog.getByRole("alert"))).toBe(true);
    expect(seen.sent).toEqual([]);

    await model.selectOption({ label: "Not in this list" });
    expect(await dialog.getByRole("alert").count()).toBe(0);
    // Somebody sent a report about earbuds of another brand (AR-GQY3TE).
    await dialog.getByText(/For earbuds of another brand/).waitFor();
    await dialog.getByLabel("What did the shop call them?").fill("Air Pro 3 ANC");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByText(SENT.id).waitFor();
    expect(seen.sent[0]).toContain('"saidModel":"not in the list"');
    expect(seen.sent[0]).toContain('"saidName":"Air Pro 3 ANC"');
    expect(errors).toEqual([]);
    await close();
  });

  it("offers a copy without the contact when the server does not answer", async () => {
    const { page, dialog, close } = await openForm({});
    await page.context().grantPermissions(["clipboard-read", "clipboard-write"]);
    await dialog.getByRole("radio", { name: "Studio itself" }).check();
    await dialog.locator("textarea").fill("The page stays empty.");
    await dialog.getByLabel("How can we reach you?").fill("someone_01");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByRole("alert").getByText(/was not sent/).waitFor();
    await dialog.getByRole("button", { name: "Copy the report" }).click();
    await dialog.getByRole("button", { name: "Report copied" }).waitFor();
    const copy = await page.evaluate(() => navigator.clipboard.readText());
    expect(copy).toContain("The page stays empty.");
    expect(copy).not.toContain("someone_01");
    await close();
  });

  it("says what to do when no more reports are taken today", async () => {
    const { dialog, close } = await openForm({}, { send: [429, { ok: false, error: "daily_limit" }] });
    await dialog.getByRole("radio", { name: "Studio itself" }).check();
    await dialog.locator("textarea").fill("The page stays empty.");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByText(/You can send more tomorrow\. Copy or download the report now\./).waitFor();
    await close();
  });

  it("shows on a small phone what is missing", async () => {
    const { dialog, close } = await openForm({ width: 320, height: 568, touch: true });
    const send = dialog.getByRole("button", { name: "Send report" });
    await send.click();
    await eventually(() => inView(dialog.getByText("Choose the kind of problem first."))).toBe(true);
    await dialog.getByRole("radio", { name: "Studio itself" }).check();
    await send.click();
    await eventually(() => inView(dialog.getByText("Describe in a few words what happened."))).toBe(true);
    await eventually(() => inView(dialog.locator("textarea"))).toBe(true);
    await close();
  });

  it("says that a stopped report may have arrived", async () => {
    const { page, dialog, close } = await openForm({});
    // A server that takes its time.
    await page.route(INTAKE, () => {});
    await dialog.getByRole("radio", { name: "Studio itself" }).check();
    await dialog.locator("textarea").fill("The page stays empty.");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByRole("button", { name: "Sending…" }).waitFor();
    await dialog.getByRole("button", { name: "Cancel" }).click();
    await dialog.getByText(/may already have reached us/).waitFor();
    expect(await dialog.locator("textarea").inputValue()).toBe("The page stays empty.");
    await close();
  });

  it("takes a pasted image, and keeps it when the form is closed", async () => {
    const { page, dialog, close } = await openForm({});
    await dialog.locator("textarea").focus();
    // Word and Excel add a picture of the text to every copy. The text was meant.
    expect(await hand(page, "paste", { text: "It stops at 40%", image: true })).toBe(false);
    expect(await hand(page, "paste", { image: true })).toBe(true);
    await dialog.getByText(/Image ready/).waitFor();
    await page.keyboard.press("Escape");
    await eventually(() => dialog.count()).toBe(0);
    // A tap on the spot of the last one, right after a dialog closed, counts as a double tap.
    await page.waitForTimeout(450);
    await page.getByRole("button", { name: "Report a problem" }).first().click();
    await dialog.getByText(/Image ready/).waitFor();
    await dialog.getByRole("button", { name: "Remove the image" }).click();
    await dialog.getByRole("button", { name: "Add a screenshot or photo" }).waitFor();
    await close();
  });

  it("says so when a dropped file is no image", async () => {
    const { page, dialog, close } = await openForm({ height: 600 });
    expect(await hand(page, "drop", { pdf: true })).toBe(true);
    const message = dialog.getByText(/could not read this file as an image/);
    await message.waitFor();
    await eventually(() => inView(message)).toBe(true);
    await close();
  });
});
