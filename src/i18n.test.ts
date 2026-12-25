import { describe, expect, it } from "vitest";
import { LOCALE_STORAGE_KEY, detectInitialLocale, translate, type Locale, type MessageKey } from "./i18n";
import { LOCALE_IDS, matchLocale } from "./i18n/locales";
import { MESSAGES } from "./testing/messages";

function extractPlaceholders(s: string): string[] {
  const matches = s.match(/\{[a-zA-Z0-9_]+\}/g) ?? [];
  return Array.from(new Set(matches)).sort();
}

describe("i18n dictionary & helpers", () => {
  const enKeys = Object.keys(MESSAGES.en) as MessageKey[];

  it.each(LOCALE_IDS)("%s has a text for every key, with the same placeholders", (locale) => {
    expect(enKeys.length).toBeGreaterThan(200);
    expect(Object.keys(MESSAGES[locale]).sort()).toEqual([...enKeys].sort());
    for (const key of enKeys) {
      const text = MESSAGES[locale][key];
      expect(typeof text, `${locale}[${key}] should be a string`).toBe("string");
      expect(text.trim().length, `${locale}[${key}] should be non-empty`).toBeGreaterThan(0);
      expect(extractPlaceholders(text), `Placeholder mismatch for "${key}"`).toEqual(
        extractPlaceholders(MESSAGES.en[key]),
      );
    }
  });

  it("matches browser languages to the ones we have", () => {
    expect(matchLocale("zh-Hant-TW")).toBe("zh");
    expect(matchLocale("EN-gb")).toBe("en");
    expect(matchLocale("xx")).toBeNull();
    expect(matchLocale("")).toBeNull();
  });

  it("interpolates parameters and falls back cleanly on unknown locale or key", () => {
    expect(translate("en", "eq.slot", { n: 2 })).toBe("Slot 2");
    expect(translate("zh", "eq.slot", { n: 2 })).toBe("槽位 2");

    // Unknown locale falls back to en
    expect(
      translate("fr" as Locale, "connect.connectEarbuds"),
    ).toBe(MESSAGES.en["connect.connectEarbuds"]);

    // Unknown key returns the key itself
    expect(
      translate("zh", "nonexistent.key" as MessageKey),
    ).toBe("nonexistent.key");
  });

  it("detects initial locale from storage first, then navigator language, defaulting to en", () => {
    const mkStorage = (val: string | null) => ({
      getItem: (k: string) => (k === LOCALE_STORAGE_KEY ? val : null),
    });

    expect(
      detectInitialLocale({
        storage: mkStorage("zh"),
        navigatorLanguage: "en-US",
      }),
    ).toBe("zh");

    expect(
      detectInitialLocale({
        storage: mkStorage("en"),
        navigatorLanguage: "zh-CN",
      }),
    ).toBe("en");

    expect(
      detectInitialLocale({
        storage: mkStorage(null),
        navigatorLanguage: "zh-CN",
      }),
    ).toBe("zh");

    expect(
      detectInitialLocale({
        storage: mkStorage(null),
        navigatorLanguage: "zh-Hans-SG",
      }),
    ).toBe("zh");

    expect(
      detectInitialLocale({
        storage: mkStorage(null),
        navigatorLanguage: "",
        navigatorLanguages: ["zh-TW", "en-US"],
      }),
    ).toBe("zh");

    expect(
      detectInitialLocale({
        storage: mkStorage(null),
        navigatorLanguage: "en-GB",
      }),
    ).toBe("en");

    // Gracefully handles storage throwing
    expect(
      detectInitialLocale({
        storage: {
          getItem: () => {
            throw new Error("SecurityError");
          },
        },
        navigatorLanguage: "zh-CN",
      }),
    ).toBe("zh");
  });

  it("describes press sensitivity as higher % = lighter press, default 75%", () => {
    // Verified on Pro 3 V7 TB: 1% = firmest press, 100% = lightest press.
    expect(MESSAGES.en["controls.firm"]).toBe("Firm");
    expect(MESSAGES.en["controls.light"]).toBe("Light");
    for (const locale of ["en", "zh"] as const) {
      expect(MESSAGES[locale]["controls.pressSensDesc"]).toContain("75%");
    }
    expect(MESSAGES.en["controls.pressSensDesc"]).toMatch(/Higher % = more sensitive/);
    expect(MESSAGES.zh["controls.pressSensDesc"]).toContain("数值越高越灵敏");
  });

  it("has no setting whose text is the same in English and Chinese", () => {
    const keys = enKeys.filter((k) => /^(controls2?|extras|dsp)\./.test(k));
    expect(keys.length).toBeGreaterThan(100);
    // Only a number with its unit.
    const same = keys.filter((k) => MESSAGES.zh[k] === MESSAGES.en[k] && k !== "controls2.percent");
    expect(same).toEqual([]);
  });

  it("keeps command names and setting numbers out of the texts of Controls", () => {
    const shown = enKeys.filter((k) => /^(controls2?|extras|dsp)\./.test(k) && !k.startsWith("controls2.find."));
    for (const locale of LOCALE_IDS) {
      for (const key of shown.filter((k) => k !== "controls2.tech.setting")) {
        expect(MESSAGES[locale][key], `${locale}[${key}]`).not.toMatch(
          /NVKEY|0x[0-9A-F]|FlyCC|\bEMP\b|A2DP|\bRAM\b|Airoha|BullSuper|(setting|设置项) \d/i,
        );
      }
    }
  });

  it("says a refused EQ preview is not a refused curve, and that saving still works", () => {
    for (const locale of ["en", "zh"] as const) {
      const body = translate(locale, "eq.rejectedCurveBody");
      expect(body).toMatch(locale === "en" ? /save the curve to a slot/ : /保存到槽位/);
      expect(translate(locale, "eq.rejectedCurve")).not.toMatch(/rejected the EQ curve|拒绝了该 EQ/);
    }
  });

  it("uses idiomatic Simplified Chinese AirReps terminology", () => {
    expect(MESSAGES.zh["chipset.tigerbuilder"]).toBe("悦虎 (TigerBuilder)");
    expect(MESSAGES.zh["chipset.huilian"]).toBe("慧联 (Huilian)");
    expect(MESSAGES.zh["chipset.hr"]).toBe("洛达 HR (BullSuper)");
    expect(MESSAGES.zh["controls.transparency"]).toBe("通透模式");
    expect(MESSAGES.zh["controls.adaptive"]).toBe("自适应音频");
    expect(MESSAGES.zh["controls.ancOff"]).toBe("关闭");
    expect(MESSAGES.zh["controls.popupTitle"]).toBe("iPhone 弹窗");
    expect(MESSAGES.zh["controls.caseChime"]).toBe("充电仓提示音");
    expect(MESSAGES.zh["controls.inEarDetection"]).toBe("摘下时暂停");
    expect(MESSAGES.zh["controls.multipoint"]).toBe("同时连接两台设备");
    expect(MESSAGES.zh["firmware.flashFirmware"]).toBe("刷入固件");
    expect(MESSAGES.zh["firmware.checkOfficialUpdate"]).toBe("检查官方固件更新");
    expect(MESSAGES.zh["firmware.verifySha256"]).toBe("校验 SHA-256");
    expect(MESSAGES.zh["connect.connectEarbuds"]).toBe("连接耳机");
    expect(MESSAGES.zh["hrFota.macBridge"]).toBe("macOS 蓝牙桥接");
    expect(MESSAGES.zh["tabs.eq"]).toBe("均衡器 (EQ)");
    expect(MESSAGES.zh["controls2.group.hearing"]).toBe("听力辅助");
    expect(MESSAGES.zh["controls.gameMode"]).toBe("游戏模式");
  });
});
