import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { I18nProvider, translate, type Locale } from "../i18n";
import { say } from "../lib/say";
import type { RestoreItem } from "../lib/settingsBackup";
import { RestoreProblems, restoreToast } from "./RestoreProblems";
import { SamePairQuestion } from "./SamePairQuestion";

const render = (children: React.ReactNode, locale: Locale = "en") =>
  renderToStaticMarkup(<I18nProvider initialLocale={locale}>{children}</I18nProvider>);
const t = (key: Parameters<typeof translate>[1], params?: Parameters<typeof translate>[2]) =>
  translate("en", key, params);

const slot = (n: number, outcome: RestoreItem["outcome"], why: RestoreItem["why"] = null): RestoreItem => ({
  ...say("flash.setting.slot", { slot: n }),
  outcome,
  why,
});

describe("the result of a restore", () => {
  const skipped = slot(2, "skipped", say("flash.restore.slotUsed"));
  const missing = slot(4, "skipped", say("flash.restore.notOffered"));

  it("is not a plain success when a sound was left out, and the reason is in it", () => {
    const { tone, body } = restoreToast(t, [slot(1, "restored"), skipped, missing]);
    expect(tone).toBe("warning");
    expect(body).toBe(
      t("flash.restore.line", {
        item: t("flash.setting.slot", { slot: 2 }),
        reason: t("flash.restore.slotUsed"),
      }),
    );
  });

  it("is a success when only a setting the firmware does not have is missing", () => {
    expect(restoreToast(t, [slot(1, "restored"), missing])).toEqual({
      tone: "success",
      title: t("postFlashRestore.restoreDone"),
    });
  });

  it("lists every item that is not back with its reason", () => {
    expect(render(<RestoreProblems items={[slot(1, "restored")]} />)).toBe("");
    for (const locale of ["en", "zh"] as const) {
      const html = render(<RestoreProblems items={[slot(1, "restored"), skipped, missing]} />, locale);
      expect(html.match(/<li>/g)).toHaveLength(2);
      expect(html).toContain(translate(locale, "flash.restore.slotUsed"));
    }
  });
});

it("names the saved pair when it asks whether this is it", () => {
  const html = render(<SamePairQuestion name="Test pair" serial="TESTSERIAL01" onAnswer={() => {}} />);
  expect(html).toContain("Test pair");
  expect(html.match(/<button/g)).toHaveLength(2);
  const nameless = render(<SamePairQuestion name={null} serial="TESTSERIAL01" onAnswer={() => {}} />, "zh");
  expect(nameless).toContain("TESTSERIAL01");
  expect(nameless).not.toContain("null");
});
