import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { I18nProvider, type Locale } from "../i18n";
import { MESSAGES } from "../testing/messages";
import { IOS_CHECKLIST, IOS_CHECKLIST_WHY } from "./IosConnectChecklist";
import { SessionProvider } from "../session";
import { ConnectPanel } from "./ConnectPanel";

describe("ConnectPanel on Apple devices", () => {
  afterEach(() => vi.unstubAllGlobals());

  function renderPanel(maxTouchPoints: number, ble = false, locale: Locale = "en", stored: Record<string, string> = {}) {
    const localStorage = { getItem: (key: string) => stored[key] ?? null };
    vi.stubGlobal("window", { isSecureContext: true, location: { search: "" }, localStorage });
    vi.stubGlobal("navigator", {
      platform: "MacIntel",
      userAgent: "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7)",
      maxTouchPoints,
      ...(ble ? { bluetooth: {} } : {}),
    });
    return renderToStaticMarkup(
      <I18nProvider initialLocale={locale}>
        <SessionProvider>
          <ConnectPanel />
        </SessionProvider>
      </I18nProvider>,
    );
  }

  it("offers Bluefy without the macOS Bridge on iPadOS in desktop mode", () => {
    const html = renderPanel(5);
    // Without Bluetooth the main action is Bluefy itself, plus the link to open in it.
    expect(html).toContain("Get Bluefy for free");
    expect(html).toContain("https://studio.airpodsreplicas.com");
    expect(html).not.toContain("Connect via macOS Bridge");
  });

  it("offers BLE without Mac instructions in a Bluetooth-enabled iPad browser", () => {
    const html = renderPanel(5, true);
    expect(html).not.toContain("macOS");
    // The main action opens the full list: in Bluefy the filtered one never found earbuds.
    expect(html).toContain("Find my earbuds");
    expect(html).toContain("pick the row with the name of your earbuds");
    expect(html).not.toContain("Show all devices");
    expect(html).not.toContain("Lists only devices that look like earbuds.");
  });

  it("limits Chinese macOS Bridge guidance to Macs", () => {
    expect(renderPanel(5, true, "zh")).not.toContain("macOS");
    expect(renderPanel(0, true, "zh")).toContain(MESSAGES.zh["connect.connectBridge"]);
  });

  it("keeps the Bridge available on macOS", () => {
    const html = renderPanel(0, true);
    expect(html).toContain("Bluetooth LE on a Mac");
    expect(html).toContain("Connect via macOS Bridge");
    expect(html).not.toContain("Get Bluefy for free");
    // Computers keep the full device list and no filtered-list hint.
    expect(html).not.toContain("Show all devices");
  });

  it("greets owners who have connected before, also with a version that did not keep the name", () => {
    const before = renderPanel(5, true, "en", { "airreps.chipset": "yfy" });
    expect(before).toContain("Connect again");
    expect(before).toContain("What do you want to do?");
    expect(before).not.toContain("studio-known");
    const earbuds = { chipset: "yfy", via: "webbluetooth", name: "AirPods Pro 3 V7 TB", headset: false, icon: "" };
    const known = renderPanel(5, true, "en", { "airreps.lastEarbuds": JSON.stringify(earbuds) });
    expect(known).toContain("Connect again");
    expect(known).toContain("AirPods Pro 3 V7 TB");
  });

  it("offers no other Bluetooth way next to the known pair where there is none", () => {
    // `bridge`: the one way Studio can go straight back without looking first.
    const earbuds = { chipset: "yfy", via: "bridge", name: "AirPods Pro 3 V7 TB", headset: false, icon: "" };
    const html = renderPanel(5, true, "en", { "airreps.lastEarbuds": JSON.stringify(earbuds) });
    expect(html).toContain("Connect again");
    expect(html).not.toContain(MESSAGES.en["connect.connectBle"]);
    expect(html).not.toContain(MESSAGES.en["connect2.bleRare"]);
  });

  it("does not promise a Mac or an iPhone that there is nothing to install", () => {
    for (const html of [renderPanel(0, true), renderPanel(5, true), renderPanel(5)]) {
      expect(html).not.toContain("Nothing to install");
    }
  });

  it.each(["en", "zh"] as const)(
    "shows the iPhone checklist in Bluefy and in the no-Bluetooth card (%s)",
    (locale) => {
      const m = MESSAGES[locale];
      for (const ble of [true, false]) {
        const html = renderPanel(5, ble, locale);
        for (const { titleKey, bodyKey } of IOS_CHECKLIST) {
          expect(html, `${titleKey} ble=${ble}`).toContain(m[titleKey]);
          expect(html, `${bodyKey} ble=${ble}`).toContain(m[bodyKey]);
        }
        for (const key of IOS_CHECKLIST_WHY) expect(html, `${key} ble=${ble}`).toContain(m[key]);
        expect(html).toContain("data-ios-connect-prep");
      }
      // Never on a Mac.
      const mac = renderPanel(0, true, locale);
      expect(mac).not.toContain("data-ios-connect-prep");
      expect(mac).not.toContain(m["connect.iosTilePickBody"]);
    },
  );
});
