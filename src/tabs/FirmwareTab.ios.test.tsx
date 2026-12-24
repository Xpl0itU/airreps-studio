import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { I18nProvider, type Locale } from "../i18n";
import { MESSAGES } from "../testing/messages";
import { SessionProvider } from "../session";
import { FirmwareTab } from "./FirmwareTab";

describe("FirmwareTab iOS notice", () => {
  afterEach(() => vi.unstubAllGlobals());

  function renderTab(nav: object, locale: Locale = "en") {
    vi.stubGlobal("window", { isSecureContext: true, location: { search: "" } });
    vi.stubGlobal("navigator", nav);
    return renderToStaticMarkup(
      <I18nProvider initialLocale={locale}>
        <SessionProvider>
          <FirmwareTab />
        </SessionProvider>
      </I18nProvider>,
    );
  }

  it.each(["en", "zh"] as const)(
    "warns disconnected iPhone/iPad users before they fight BLE to update firmware (%s)",
    (locale) => {
      const bluefy = renderTab(
        {
          platform: "iPhone",
          userAgent:
            "Mozilla/5.0 (iPhone; CPU iPhone OS 18_7 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Mobile/15E148 Bluefy/3.9.3",
          maxTouchPoints: 5,
          bluetooth: {},
        },
        locale,
      );
      expect(bluefy).toContain("data-ios-firmware-notice");
      expect(bluefy).toContain(MESSAGES[locale]["firmware.gateBleIos"]);

      const ipadDesktop = renderTab(
        {
          platform: "MacIntel",
          userAgent: "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7)",
          maxTouchPoints: 5,
        },
        locale,
      );
      expect(ipadDesktop).toContain("data-ios-firmware-notice");
      expect(ipadDesktop).toContain(MESSAGES[locale]["firmware.gateBleIos"]);

      const macDesktop = renderTab(
        {
          platform: "MacIntel",
          userAgent:
            "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) AppleWebKit/537.36 Chrome/143.0.0.0 Safari/537.36",
          maxTouchPoints: 0,
          serial: {},
          bluetooth: {},
        },
        locale,
      );
      expect(macDesktop).not.toContain("data-ios-firmware-notice");
    },
  );
});
