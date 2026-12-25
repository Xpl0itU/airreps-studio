import type { Page } from "playwright-core";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { openStudio, startBrowser, stopBrowser, type OpenOptions } from "./harness";

beforeAll(startBrowser);
afterAll(stopBrowser);

const INTAKE = "https://reports.airpodsreplicas.com/**";
const KEY = "a".repeat(32);
const SENT = { ok: true, id: "AR-7F3K2Q", statusKey: KEY, dropped: [], retentionDays: 90 };

/** Answers in place of the report server and keeps what the app asked. */
async function fakeIntake(page: Page, answers: { send?: [number, object]; status?: object[] }) {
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
async function openForm(options: OpenOptions, answers: Parameters<typeof fakeIntake>[1] = {}) {
  const studio = await openStudio(options);
  const seen = await fakeIntake(studio.page, answers);
  await studio.page.getByRole("button", { name: "Report a problem" }).first().click();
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

describe("report a problem", () => {
  it("fits a 320 px phone with fields a thumb can hit", async () => {
    const { page, dialog, errors, close } = await openForm({ width: 320, height: 640, touch: true });
    const found = await dialog.evaluate((el) => ({
      sideways: Math.max(el.scrollWidth - el.clientWidth, document.documentElement.scrollWidth - innerWidth),
      small: [...el.querySelectorAll<HTMLElement>("button, select, textarea, label:has(input[type=radio]), input[type=text]:not([tabindex])")]
        .filter((x) => x.getClientRects().length > 0 && x.getBoundingClientRect().height < 40)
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
    expect(await dialog.locator("textarea").evaluate((el) => el === document.activeElement)).toBe(true);
    await page.keyboard.type("It stops at 40%");
    await page.keyboard.press("Escape");
    await expect.poll(() => dialog.count()).toBe(0);
    const opener = page.getByRole("button", { name: "Report a problem" }).first();
    expect(await opener.evaluate((el) => el === document.activeElement)).toBe(true);
    await opener.press("Enter");
    expect(await dialog.locator("textarea").inputValue()).toBe("It stops at 40%");
    await close();
  });

  it("sends a report and then shows what became of it", async () => {
    const { page, dialog, seen, errors, close } = await openForm(
      { demo: "tb" },
      { send: [201, SENT], status: [{ id: SENT.id, state: "needs-answer" }] },
    );
    await dialog.getByRole("radio", { name: "Sound or EQ" }).check();
    await dialog.locator("textarea").fill("The left earbud is much quieter.");
    await dialog.getByLabel("How can we reach you?").fill("someone_01");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByText(SENT.id).waitFor();
    expect(seen.sent[0]).toContain("The left earbud is much quieter.");
    await dialog.getByRole("button", { name: "Done" }).click();

    await page.getByRole("button", { name: "Report a problem" }).first().click();
    await dialog.getByRole("button", { name: /Your reports/ }).click();
    await dialog.getByText("Needs more details").waitFor();
    expect(JSON.parse(seen.asked[0])).toEqual({ reports: [{ id: SENT.id, key: KEY }] });
    await dialog.getByRole("button", { name: "Send more details" }).click();
    expect(await dialog.locator("textarea").inputValue()).toContain(SENT.id);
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
    await dialog.getByText(/Fixed in Studio 1\.0\.0, and you have that version/).waitFor();
    await dialog.getByRole("button", { name: "Back" }).press("Enter");
    // Seen, and the keyboard is back where it came from.
    const link = dialog.getByRole("button", { name: /See what became of them/ });
    await expect.poll(() => link.evaluate((el) => el === document.activeElement)).toBe(true);
    await close();
  });

  it("says so when the server can't be asked, and keeps the last state", async () => {
    const { dialog, close } = await openForm({ storage: { "airreps.myReports": myReport("looking") } });
    await dialog.getByRole("button", { name: /Your reports/ }).click();
    await dialog.getByText(/can’t be reached/).waitFor();
    expect(await dialog.getByText("Being looked at").isVisible()).toBe(true);
    await dialog.getByRole("button", { name: "Remove AR-7F3K2Q from this list" }).click();
    await dialog.getByText("There are no reports in this list.").waitFor();
    await close();
  });

  it("answers a known problem before it takes a report", async () => {
    const { page, close } = await openStudio({ width: 390, height: 844, touch: true });
    const seen = await fakeIntake(page, { send: [201, SENT] });
    await page.addInitScript(() => {
      const ua = "Mozilla/5.0 (iPhone; CPU iPhone OS 26_1 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/26.1 Mobile/15E148 Safari/604.1";
      Object.defineProperty(navigator, "userAgent", { get: () => ua });
      for (const api of ["serial", "bluetooth"]) delete (Navigator.prototype as unknown as Record<string, unknown>)[api];
    });
    await page.reload();
    await page.getByRole("button", { name: "Report a problem" }).first().click();
    const dialog = page.getByRole("dialog");
    await dialog.getByRole("radio", { name: "Won’t connect" }).check();
    await dialog.getByText("This browser can’t connect on an iPhone or iPad").waitFor();
    expect(await dialog.locator("textarea").count()).toBe(0);

    await dialog.getByRole("button", { name: "That solved it" }).click();
    await expect.poll(() => dialog.count()).toBe(0);
    expect(seen.sent).toEqual([]);

    await page.getByRole("button", { name: "Report a problem" }).first().click();
    await dialog.getByRole("radio", { name: "Won’t connect" }).check();
    await dialog.getByRole("button", { name: "Send anyway" }).click();
    await dialog.locator("textarea").fill("Bluefy does not work for me either.");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByText(SENT.id).waitFor();
    expect(seen.sent[0]).toContain('"answerShown":"iphone-browser"');
    await close();
  });

  it("answers from how the last try ended, and leads back to connecting", async () => {
    const { page, close } = await openStudio({ width: 360, height: 740, touch: true });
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
    await dialog.getByRole("button", { name: "Go to Connect" }).click();
    await expect.poll(() => dialog.count()).toBe(0);
    expect(await page.getByRole("button", { name: "Connect earbuds" }).first().isVisible()).toBe(true);
    await close();
  });

  it("offers a copy without the contact when the server does not answer", async () => {
    const { page, dialog, close } = await openForm({});
    await page.context().grantPermissions(["clipboard-read", "clipboard-write"]);
    await dialog.getByRole("radio", { name: "The app itself" }).check();
    await dialog.locator("textarea").fill("The page stays empty.");
    await dialog.getByLabel("How can we reach you?").fill("someone_01");
    await dialog.getByRole("button", { name: "Send report" }).click();
    await dialog.getByRole("alert").getByText(/wasn’t sent/).waitFor();
    await dialog.getByRole("button", { name: "Copy report" }).click();
    await dialog.getByRole("button", { name: "Report copied" }).waitFor();
    const copy = await page.evaluate(() => navigator.clipboard.readText());
    expect(copy).toContain("The page stays empty.");
    expect(copy).not.toContain("someone_01");
    await close();
  });

  it("takes a pasted image", async () => {
    const { page, dialog, close } = await openForm({});
    await dialog.getByRole("radio", { name: "The app itself" }).check();
    await page.evaluate(async () => {
      const canvas = Object.assign(document.createElement("canvas"), { width: 40, height: 30 });
      canvas.getContext("2d")!.fillRect(0, 0, 40, 30);
      const blob = await new Promise<Blob>((done) => canvas.toBlob((b) => done(b!)));
      const clipboardData = new DataTransfer();
      clipboardData.items.add(new File([blob], "shot.png", { type: "image/png" }));
      window.dispatchEvent(new ClipboardEvent("paste", { clipboardData }));
    });
    await dialog.getByText(/Image ready/).waitFor();
    await dialog.getByRole("button", { name: "Remove image" }).click();
    await dialog.getByRole("button", { name: "Add a screenshot or photo" }).waitFor();
    await close();
  });
});
