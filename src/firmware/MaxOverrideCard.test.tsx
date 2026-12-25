import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { I18nProvider } from "../i18n";
import { H23_IOS27_CANDIDATE, type MaxLayoutVerdict } from "../lib/maxLayout";
import { MaxOverrideCard } from "./MaxOverrideCard";

const PASSED: MaxLayoutVerdict = {
  ok: true,
  checks: [
    { id: "header-identity", ok: true, detail: "H23_cc pro max · AB1561M · 152.6.23.41." },
    { id: "header-records", ok: true, detail: "6 partition records match." },
    { id: "header-ext-table", ok: true, detail: "3 entries match." },
    { id: "boot-config", ok: true, detail: "Bootloader 0x001000+0x00C000; every package destination fits in between." },
    { id: "fota-partition", ok: true, detail: "Staging 0x2B2000+0x14D000 on storage 0." },
  ],
};

function render(
  props: Partial<Parameters<typeof MaxOverrideCard>[0]> = {},
  locale: "en" | "zh" = "en",
) {
  const html = renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <MaxOverrideCard
        current="152.6.23.41"
        locked={false}
        checking={false}
        verdict={null}
        error={null}
        optIn={false}
        onOptIn={() => {}}
        downloading={false}
        onCheck={() => {}}
        onDownload={() => {}}
        {...props}
      />
    </I18nProvider>,
  );
  const text = html
    .replace(/<[^>]+>/g, " ")
    .replace(/&#x27;/g, "'")
    .replace(/&amp;/g, "&")
    .replace(/\s+/g, " ");
  const buttons = html.match(/<button\b[^>]*>[\s\S]*?<\/button>/g) ?? [];
  const button = (label: string) => {
    const tag = buttons.find((b) => b.replace(/<[^>]+>/g, "").includes(label));
    return tag ? { disabled: /^<button\b[^>]*\sdisabled=""/.test(tag) } : null;
  };
  const checkbox = /<input\b[^>]*type="checkbox"[^>]*>/.exec(html)?.[0] ?? "";
  return { text, button, checkboxDisabled: /\sdisabled=""/.test(checkbox) };
}

describe("MaxOverrideCard", () => {
  it("states the risk in the opt-in", () => {
    const { text } = render();
    expect(text).toContain("The vendor didn't list my version (152.6.23.41) for this update.");
    expect(text).toContain("this is a tester build");
    expect(text).toContain("a Max can't be recovered from a failed flash");
  });

  it("keeps the opt-in and the download disabled until the layout check passes", () => {
    const { checkboxDisabled, button } = render();
    expect(checkboxDisabled).toBe(true);
    expect(button("Download official 152.6.23.50")?.disabled).toBe(true);
    expect(button("Send layout report")).toBeNull();
  });

  it("enables the download only after the check passed and the box is ticked", () => {
    const passedOnly = render({ verdict: PASSED });
    expect(passedOnly.checkboxDisabled).toBe(false);
    expect(passedOnly.button("Download official")?.disabled).toBe(true);
    expect(passedOnly.button("Send layout report")).not.toBeNull();

    const ready = render({ verdict: PASSED, optIn: true });
    expect(ready.button("Download official")?.disabled).toBe(false);

    const failed = render({ verdict: { ...PASSED, ok: false }, optIn: true });
    expect(failed.text).toContain("Layout does not match");
    expect(failed.button("Download official")?.disabled).toBe(true);
  });
});

describe("MaxOverrideCard, iOS 27 pairing fix", () => {
  const cand = { target: H23_IOS27_CANDIDATE, current: "152.6.23.50" };

  it("lets an owner go on after a passed check, and asks for a report only when it failed", () => {
    const passed = render({ ...cand, verdict: PASSED });
    expect(passed.text).toContain("You don't need to send a report");
    expect(passed.text).not.toContain("Send the report first");
    expect(passed.button("Send layout report")).toBeNull();

    const failed = render({ ...cand, verdict: { ...PASSED, ok: false } });
    expect(failed.text).toContain("Don't install this update.");
    expect(failed.button("Send layout report")).not.toBeNull();
    expect(render(cand).text).not.toContain("report");
  });

  it("shows the verified iOS 27 fix copy and Forget & Re-pair guidance in EN", () => {
    const { text } = render(cand, "en");
    expect(text).toContain("H23 152.6.23.50 — iOS 27 pairing fix");
    expect(text).toContain("iOS 27 fix · layout-guarded");
    expect(text).toContain(
      "Official 152.6.23.50 with the vendor's one-byte iOS 27 pairing fix (verified on 5 real H23 headsets)",
    );
    expect(text).toContain("Forget This Device on iPhone and Mac, then pair the iPhone first");
    expect(text).toContain("turn off Bluetooth on the iPhone");
    expect(text).toContain("requires Forget & Re-pair on iPhone/Mac afterwards");
    expect(text).toContain("an AirPods Max can't recover from a failed flash");
    expect(text).toContain("Your headset is on 152.6.23.50");
    expect(text).toContain("3. Download the iOS 27 fix");
    // not the wording of the official-file tester path
    expect(text).not.toContain("didn't list");
    expect(text).not.toContain("untested");
  });

  it("shows the verified iOS 27 fix copy and Forget & Re-pair guidance in ZH", () => {
    const { text, button } = render(cand, "zh");
    expect(text).toContain("H23 152.6.23.50 —— iOS 27 配对修复版");
    expect(text).toContain("iOS 27 修复 · 布局校验");
    expect(text).toContain("忽略此设备，然后先配对 iPhone");
    expect(text).toContain("暂时关闭 iPhone 的蓝牙");
    expect(text).toContain("忽略并重新配对");
    expect(text).toContain("3. 下载 iOS 27 修复版");
    expect(button("下载 152.6.23.50（iOS 27 修复版）")?.disabled).toBe(true);
  });

  it("keeps the opt-in and the download behind the layout check", () => {
    const idle = render(cand);
    expect(idle.checkboxDisabled).toBe(true);
    expect(idle.button("Download 152.6.23.50 (iOS 27 fix)")?.disabled).toBe(true);
    const passedOnly = render({ ...cand, verdict: PASSED });
    expect(passedOnly.checkboxDisabled).toBe(false);
    expect(passedOnly.button("Download 152.6.23.50 (iOS 27 fix)")?.disabled).toBe(true);
    expect(
      render({ ...cand, verdict: PASSED, optIn: true }).button("Download 152.6.23.50 (iOS 27 fix)")
        ?.disabled,
    ).toBe(false);
    expect(
      render({ ...cand, verdict: { ...PASSED, ok: false }, optIn: true }).button(
        "Download 152.6.23.50 (iOS 27 fix)",
      )?.disabled,
    ).toBe(true);
  });
});
