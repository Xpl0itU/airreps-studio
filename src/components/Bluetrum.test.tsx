import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import { MESSAGES } from "../testing/messages";
import { BluetrumClient, type BluetrumDeviceInfo, type BluetrumSettings } from "../lib/bluetrum";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import { parseBluetrumFotPackage } from "../lib/bluetrumFota";
import { buildDemoBluetrumFot } from "../demoFota";
import type { Flasher } from "../firmware/flasher";
import { useFlashers } from "../firmware/flashers";
import { BluetrumExtras } from "../firmware/ReadyExtras";
import { bluetrumItems } from "../controls/bluetrum";
import { micKept } from "../controls/CallMicrophone";
import { bluetrumWriter } from "../controls/writers";
import { ControlRow } from "../controls/ControlRow";
import { fakeStudio } from "../testing/demo";
import { CHIP_THEME, familyOf } from "./Chipset";
import type { BluetrumSession } from "../session";

const state = vi.hoisted(() => ({
  session: null as unknown,
  pending: {} as Record<string, boolean>,
  act: async () => undefined,
  toast: () => {},
  setFotaLock: () => {},
  patchBluetrumSettings: () => {},
  patchBluetrumInfo: () => {},
}));
vi.mock("../session", () => ({
  useSession: () => state,
  asBluetrum: (s: unknown) => s,
  errorMessage: (e: unknown) => String(e),
}));

const render = (locale: "en" | "zh", node: React.ReactNode) =>
  renderToStaticMarkup(<I18nProvider initialLocale={locale}>{node}</I18nProvider>);

const escapeHtml = (s: string) =>
  s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
const buttonWith = (html: string, label: string) =>
  html.split("<button").slice(1).find((b) => b.includes(escapeHtml(label))) ?? "";

async function demoSession(
  patch: { info?: Partial<BluetrumDeviceInfo>; settings?: Partial<BluetrumSettings> } = {},
): Promise<BluetrumSession> {
  const bt = new BluetrumClient(new BluetrumDemoTransport());
  const { info, settings } = await bt.handshakeAndRead();
  await bt.close();
  return {
    id: 1,
    kind: "demo",
    transportName: "demo",
    demoProfile: "bluetrum-pro3-se",
    connectedAt: 0,
    chipset: "bluetrum",
    bt,
    info: { ...info, ...patch.info },
    settings: { ...settings, ...patch.settings },
  };
}

describe("Bluetrum chipset theme", () => {
  it("has its own violet accent, distinct from TB, Huilian and HR", () => {
    const bt = CHIP_THEME.bluetrum;
    expect(bt.icon).toBe("./chips/bluetrum.svg");
    expect(bt.badge).toBe("badge-bt");
    for (const other of ["airoha-yfy", "huilian", "airoha-hr"] as const) {
      expect(CHIP_THEME[other].color).not.toBe(bt.color);
    }
    expect(familyOf("bluetrum")).toBe("bluetrum");
    expect(familyOf("hr")).toBe("airoha-hr");
  });
});

/** One setting of Controls, as its page shows it. */
function setting(session: BluetrumSession, id: string, locale: "en" | "zh" = "en") {
  const { api } = fakeStudio(session, locale);
  const item = bluetrumItems(api, session).find((i) => i.id === id)!;
  return render(locale, <ControlRow item={item} />);
}

describe("Bluetrum controls", () => {
  it("name what did not change", async () => {
    const session = await demoSession({ settings: { ancMode: "anc" } });
    session.bt.setAnc = async () => {
      throw new Error("no");
    };
    const { api, toasts } = fakeStudio(session);
    await bluetrumWriter(api)("mode", { ancMode: "off" });
    await bluetrumWriter(api)("level", { ancFfTrimSteps: 3 });
    expect(toasts.map((toast) => toast.title)).toEqual([
      MESSAGES.en["bt.ancFailed"],
      MESSAGES.en["controls.updateFailed"],
    ]);
  });

  it("call a microphone setting done only when the earbuds hold it", async () => {
    const before = (await demoSession()).settings.aec!;
    const wanted = { ...before, micPostGain: before.micPostGain + 1 };
    expect(micKept(before, wanted, wanted)).toBe(false);
    expect(micKept(before, wanted, before)).toBe(true);
    // Another value that moved on its own is not what somebody asked for.
    expect(micKept(before, wanted, { ...wanted, echoLevel: before.echoLevel + 1 })).toBe(false);
  });

  it("offers Off, ANC and Transparency, and says that the mode can't be read", async () => {
    const s = await demoSession();
    const html = setting(s, "noise");
    for (const key of ["controls.ancOff", "controls.ancOn", "controls.transparency"] as const) {
      expect(html).toContain(MESSAGES.en[key]);
    }
    expect(html).toContain(MESSAGES.en["controls2.noiseUnknown"]);
    expect(html).not.toContain('aria-checked="true"');
    const set = await demoSession({ settings: { ancMode: "anc" } });
    expect(setting(set, "noise").match(/aria-checked="true"/g)).toHaveLength(1);
  });

  it("holds the fine levels back until a mode is on, because they can only be sent with one", async () => {
    for (const ancMode of ["off", "anc"] as const) {
      const s = await demoSession({ settings: { ancMode } });
      for (const id of ["outerMics", "innerMics"]) {
        const slider = setting(s, id).match(/<input type="range"[^>]*>/)?.[0] ?? "";
        expect(slider, id).toContain('min="-30"');
        if (ancMode === "anc") expect(slider, id).not.toMatch(/disabled/);
        else expect(slider, id).toMatch(/disabled/);
      }
    }
    // Before that nobody knows what they are, so no level is shown at all.
    const unknown = setting(await demoSession(), "outerMics");
    expect(unknown).toContain(MESSAGES.en["controls2.trimUnknown"]);
    expect(unknown).not.toMatch(/type="range"| dB/);
  });

  it("keeps the microphone values until something changed", async () => {
    const html = setting(await demoSession(), "callMicrophone");
    expect(html).toContain(MESSAGES.en["bt.aecTitle"]);
    expect(buttonWith(html, MESSAGES.en["bt.aecApply"])).toMatch(/disabled/);
    // The noise threshold goes up to 65535: a field to type in, not a slider.
    expect(html).not.toMatch(/ max="65535"/);
  });

  it("says so when the firmware has no noise modes or no microphone settings", async () => {
    const bare = await demoSession({ info: { ancSupported: false, aecSupported: false }, settings: { aec: null } });
    expect(setting(bare, "noise", "zh")).toContain(MESSAGES.zh["bt.ancUnsupported"]);
    expect(setting(bare, "callMicrophone", "zh")).toContain(MESSAGES.zh["bt.aecUnsupported"]);
  });
});

/** The update as the "get ready" page sees it. */
function flasherNow(locale: "en" | "zh"): Flasher | null {
  let seen: Flasher | null = null;
  function Probe() {
    seen = useFlashers().current;
    return null;
  }
  render(locale, <Probe />);
  return seen;
}

describe("Bluetrum update", () => {
  it("builds a demo package that passes the real validator", async () => {
    const pkg = await parseBluetrumFotPackage(buildDemoBluetrumFot(4096));
    expect(pkg.valid).toBe(true);
    expect(pkg.chipMagic).toBe("ZOOM");
    expect(pkg.headerCrcValid).toBe(true);
  });

  it("shows risks and keeps installing blocked until a package is loaded", async () => {
    state.session = await demoSession({
      info: {
        fot: {
          versionCode: 0x0010,
          versionLabel: "v0.16 (0x0010)",
          features: 0x0001,
          superTws: true,
          connectState: 0x0001,
          twsConnected: true,
          edrAddress: null,
        },
        twsConnected: true,
      },
    });
    for (const locale of ["en", "zh"] as const) {
      const html = render(locale, <BluetrumExtras />);
      expect(html, locale).toContain(MESSAGES[locale]["btFota.riskNoRollback"]);
      expect(html, locale).toContain(MESSAGES[locale]["btFota.riskWriteOnly"]);
      const flasher = flasherNow(locale)!;
      expect(flasher.checks.map((c) => [c.id, c.state])).toEqual([
        ["buds", "ok"],
        ["support", "ok"],
        ["file", "waiting"],
      ]);
      expect(flasher.canInstall, locale).toBe(false);
      // The confirmation can't be ticked before a valid package exists.
      expect(flasher.confirmations, locale).toMatchObject([
        { text: MESSAGES[locale]["btFota.ack"], checked: false, disabled: true },
      ]);
      // Demo sessions get a synthetic package for QA.
      expect(flasher.files.demo, locale).not.toBeNull();
    }
  });

  it("is not used for other chipsets", () => {
    state.session = { chipset: "hr", info: {} };
    expect(flasherNow("en")?.family).toBe("hr");
  });

  it("resolves AirPods generation automatically from Apple PnP/BLE metadata and stays neutral without it", async () => {
    const { describeSession } = await import("../deviceView");
    const neutral = describeSession(await demoSession());
    expect(neutral.model).toBeNull();
    expect(neutral.modelName).toBe("Bluetrum earbuds");
    expect(neutral.image).toBe("./buds/airpods.webp");

    const pro3 = describeSession(
      await demoSession({ info: { appleProductId: 0x2027, modelNumber: "A3065" } }),
    );
    expect(pro3.modelName).toBe("AirPods Pro 3 (Bluetrum)");
    expect(pro3.image).toBe("./buds/pro.webp");
    expect(pro3.modelNumber).toBe("A3065");

    const pro2Usbc = describeSession(
      await demoSession({ info: { appleProductId: 0x2024 } }),
    );
    expect(pro2Usbc.modelName).toBe("AirPods Pro 2 USB-C (Bluetrum)");
    expect(pro2Usbc.image).toBe("./buds/pro.webp");
    expect(pro2Usbc.modelNumber).toBe("A3048");

    const pro2Lightning = describeSession(
      await demoSession({ info: { appleProductId: 0x2014 } }),
    );
    expect(pro2Lightning.modelName).toBe("AirPods Pro 2 (Bluetrum)");
    expect(pro2Lightning.image).toBe("./buds/pro.webp");

    const ap4 = describeSession(
      await demoSession({ info: { appleProductId: 0x201b } }),
    );
    expect(ap4.modelName).toBe("AirPods 4 (Bluetrum)");
    expect(ap4.image).toBe("./buds/airpods.webp");
  });
});
