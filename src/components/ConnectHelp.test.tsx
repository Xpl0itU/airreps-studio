import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { ConnectFailureView } from "../connect/FailureHelp";
import { clearJournal, noteListed } from "../connect/journal";
import { I18nProvider, type Locale } from "../i18n";
import { SessionProvider, type ConnectFailure } from "../session";
import { beginRun, clearRun, currentRun, type RunFailure, type RunStart } from "../firmware/run";
import { MESSAGES } from "../testing/messages";
import { BridgeUpdateView } from "./ConnectHelp";
import { ConnectPanel } from "./ConnectPanel";

const BRIDGE_DOWNLOAD = "releases/download/bridge-v1.15.0/airreps-macos-bridge";
const CHROME = "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36";
const NAV = {
  mac: {
    platform: "MacIntel",
    userAgent: `Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) ${CHROME}`,
    maxTouchPoints: 0,
    serial: {},
    bluetooth: {},
  },
  windows: {
    platform: "Win32",
    userAgent: `Mozilla/5.0 (Windows NT 10.0; Win64; x64) ${CHROME}`,
    maxTouchPoints: 0,
    serial: {},
    bluetooth: {},
  },
  // Chrome on Android: Web Serial over Bluetooth and Web Bluetooth.
  androidChrome: {
    platform: "Linux armv81",
    userAgent: `Mozilla/5.0 (Linux; Android 10; K) ${CHROME}`,
    maxTouchPoints: 5,
    serial: {},
    bluetooth: {},
  },
  // Brave on Android with its default flags: no Web Serial and no navigator.bluetooth.
  androidBrave: {
    platform: "Linux armv81",
    userAgent: `Mozilla/5.0 (Linux; Android 14; Pixel 8) ${CHROME}`,
    maxTouchPoints: 5,
    brave: { isBrave: async () => true },
  },
  iphoneBluefy: {
    platform: "iPhone",
    userAgent:
      "Mozilla/5.0 (iPhone; CPU iPhone OS 18_1 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Mobile/15E148 Bluefy",
    maxTouchPoints: 5,
    bluetooth: {},
  },
  ipadDesktopMode: {
    platform: "MacIntel",
    userAgent: "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7)",
    maxTouchPoints: 5,
    bluetooth: {},
  },
};

function stubHost(nav: object) {
  vi.stubGlobal("window", { isSecureContext: true, location: { search: "" } });
  vi.stubGlobal("navigator", nav);
}

function renderFailure(nav: object, failure: ConnectFailure, locale: Locale = "en") {
  stubHost(nav);
  return renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <SessionProvider>
        <ConnectFailureView connectFailure={failure} />
      </SessionProvider>
    </I18nProvider>,
  );
}

function renderPanel(nav: object) {
  stubHost(nav);
  return renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <SessionProvider>
        <ConnectPanel />
      </SessionProvider>
    </I18nProvider>,
  );
}

const UPDATE: RunStart = {
  family: "huilian",
  build: { name: "own.up", entryId: null, sha256: "aa", soundsOnly: false, newSounds: false, tester: false },
  device: { modelId: "m", modelName: "Pro", image: "", units: "one-by-one", versionBefore: "1" },
  link: { kind: "webserial", demoProfile: null, sessionId: 1 },
};
const BROKEN_OFF: RunFailure = { error: new Error("x"), stopped: false, aftermath: "partly-written", halfWritten: "left", canContinue: false };

describe("connect failure guidance", () => {
  afterEach(() => {
    if (currentRun()?.phase === "writing") beginRun(UPDATE).fail(BROKEN_OFF);
    clearRun();
    clearJournal();
    vi.unstubAllGlobals();
  });

  it("does not say that nothing was changed while an update is unfinished", () => {
    const untouched = /nothing (was|on them was) changed/i;
    const failures = (["port-open", "handshake", "earbuds-away", "link-dropped", "picker-dismissed", "picker-not-shown"] as const).map(
      (reason): ConnectFailure => ({ transport: "webserial", reason, detail: "" }),
    );
    const said = () => failures.filter((f) => untouched.test(renderFailure(NAV.windows, f)));
    expect(said().length).toBeGreaterThan(3);
    const sent = beginRun(UPDATE);
    sent.finish({ expected: "2", restartConfirmed: true, settings: { kept: false, snapshot: null } });
    expect(said()).toEqual([]);
    beginRun(UPDATE).fail(BROKEN_OFF);
    expect(said()).toEqual([]);
  });

  it("does not send a half-written earbud into the case", () => {
    const charge = MESSAGES.en["connect2.droppedCharge"];
    const dropped = () => renderFailure(NAV.windows, { transport: "webserial", reason: "link-dropped", detail: "" });
    expect(dropped()).toContain(charge);
    beginRun(UPDATE).fail(BROKEN_OFF);
    expect(dropped()).not.toContain(charge);
  });

  it("takes a Mac from a failed serial connect straight to the Bridge steps", () => {
    const html = renderFailure(NAV.mac, {
      transport: "webserial",
      reason: "port-open",
      detail: "Failed to open serial port. (service: 00001101-0000-1000-8000-00805f9b34fb)",
    });
    expect(html).toContain('role="alert"');
    expect(html).toContain("Couldn’t connect");
    expect(html).toContain("macOS did not let the browser open");
    // The exact steps, including the Terminal command, without a second click.
    expect(html).toContain("press ⌘ Space, type Terminal and press Return");
    expect(html).toContain(BRIDGE_DOWNLOAD);
    expect(html).toContain("Copy command");
    expect(html).toContain("Leave that Terminal window open");
    expect(html).toContain("Connect via macOS Bridge");
    expect(html).toContain("Technical details");
    expect(html).toContain("Failed to open serial port.");
    expect(html).not.toMatch(/Windows|Linux|Android/);
  });

  it("treats an empty or closed picker on a Mac as a hint towards the Bridge", () => {
    const html = renderFailure(NAV.mac, {
      transport: "webserial",
      reason: "picker-dismissed",
      detail: "",
    });
    expect(html).toContain('role="status"');
    expect(html).toContain("Earbuds not in the list? Use the macOS Bridge");
    expect(html).toContain(BRIDGE_DOWNLOAD);
    expect(html).not.toContain("Technical details");

    const zh = renderFailure(
      NAV.mac,
      { transport: "webserial", reason: "picker-dismissed", detail: "" },
      "zh",
    );
    expect(zh).toContain("列表里没有你的耳机？请使用 macOS Bridge");
    expect(zh).toContain(BRIDGE_DOWNLOAD);
  });

  it("shows how to replace an old Bridge, with the new command", () => {
    for (const [locale, stop] of [
      ["en", "press Ctrl+C to stop it"],
      ["zh", "按 Ctrl+C 停止"],
    ] as const) {
      const html = renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <BridgeUpdateView version="1.12.3" />
        </I18nProvider>,
      );
      expect(html).toContain("v1.12.3");
      expect(html).toContain("1.15.0");
      expect(html).toContain(stop);
      expect(html).toContain(BRIDGE_DOWNLOAD);
    }
  });

  it("does not say why nothing was picked before the owner does", () => {
    for (const listed of [undefined, true]) {
      if (listed) noteListed("webserial", listed);
      const html = renderFailure(NAV.windows, { transport: "webserial", reason: "picker-dismissed", detail: "" });
      expect(html).toContain("No earbuds were picked");
      expect(html).not.toContain("Earbuds not in the list?");
    }
    // A list of TigerBuilder entries only answers that by itself.
    const tb = renderFailure(NAV.windows, {
      transport: "webserial",
      reason: "picker-dismissed",
      detail: "",
      serialTbOnly: true,
    });
    expect(tb).not.toContain("No earbuds were picked");
  });

  it("gives Windows its own picker guidance for the serial list", () => {
    noteListed("webserial", false);
    const html = renderFailure(NAV.windows, {
      transport: "webserial",
      reason: "picker-dismissed",
      detail: "",
    });
    expect(html).toContain("Earbuds not in the list?");
    expect(html).toContain("Windows Settings → Bluetooth &amp; devices");
    // Which of two same-named entries to pick depends on the chipset, and few owners know theirs.
    expect(html).toContain("Try one, then the other");
    expect(html).toContain("ends in 0099-aabbccddeeff");
    expect(html).toContain("No compatible devices found");
    expect(html).toContain("Try again");
    // Off the Mac, Bluetooth LE never got anybody connected, so nothing leads there.
    expect(html).not.toContain("BLE");
    expect(html).not.toMatch(/macOS|Terminal/);
  });

  it("explains the unnamed rows of the Bluetooth LE list on Windows", () => {
    noteListed("webbluetooth", false);
    const html = renderFailure(NAV.windows, {
      transport: "webbluetooth",
      reason: "picker-dismissed",
      detail: "",
    });
    expect(html).toContain("Unknown or unsupported device");
    expect(html).toContain("leave the lid open");
    expect(html).toContain("“Connect earbuds” is faster and more reliable");
    expect(html).not.toMatch(/macOS|Terminal/);
  });

  it("names the Brave flag when Brave refuses Web Bluetooth", () => {
    const html = renderFailure(
      { ...NAV.windows, brave: { isBrave: async () => true } },
      {
        transport: "webbluetooth",
        reason: "ble-disabled",
        detail: "Web Bluetooth API globally disabled.",
      },
    );
    expect(html).toContain("Brave has Web Bluetooth turned off");
    expect(html).toContain("brave://flags/#brave-web-bluetooth-api");
    expect(html).toContain("Copy address");
    expect(html).toContain("“Connect earbuds” works in Brave as it is");
  });

  it("warns Brave on Android before the first click, where Bluetooth is the only way in", () => {
    const html = renderPanel(NAV.androidBrave);
    expect(html).toContain("Brave has Web Bluetooth turned off");
    expect(html).toContain("brave://flags/#brave-web-bluetooth-api");
    expect(html).toContain("open Studio in Chrome or Edge");

    // Desktop Brave connects over Web Serial as it is: no notice.
    expect(
      renderPanel({ ...NAV.windows, brave: { isBrave: async () => true } }),
    ).not.toContain("Brave has Web Bluetooth turned off");
    expect(renderPanel(NAV.windows)).not.toContain("brave://");
  });

  it("tells Android to pair in the phone's settings before opening the serial list", () => {
    const html = renderPanel(NAV.androidChrome);
    expect(html).toContain("Pair with this phone");
    expect(html).toContain("Connect your earbuds in Android’s Bluetooth settings first.");
    // Without Web Serial the list is a Bluetooth LE scan, which needs the permissions.
    const ble = renderPanel({ ...NAV.androidBrave, bluetooth: {} });
    expect(ble).toContain("Allow nearby devices and location");
    expect(ble).not.toContain("Pair with this phone");
  });

  it("offers the report action once per failure, on every platform and in both languages", () => {
    const count = (html: string, text: string) => html.split(text).length - 1;
    const failed: ConnectFailure = {
      transport: "webserial",
      reason: "port-open",
      detail: "Failed to open serial port.",
    };
    for (const nav of [NAV.mac, NAV.windows, NAV.ipadDesktopMode]) {
      expect(count(renderFailure(nav, failed), "Report this problem")).toBe(1);
    }
    expect(count(renderFailure(NAV.windows, failed, "zh"), "反馈这个问题")).toBe(1);

    // A closed or empty picker is a hint, not an error, but "my earbuds are not in the
    // list" is still worth reporting: the action is there as a quiet link.
    const hint = renderFailure(NAV.windows, {
      transport: "webserial",
      reason: "picker-dismissed",
      detail: "",
    });
    expect(hint).toContain('role="status"');
    expect(count(hint, "Report this problem")).toBe(1);

    // The Connect panel itself no longer carries a second copy.
    expect(renderPanel(NAV.windows)).not.toContain("Report this problem");
  });

  it("keeps Mac instructions away from a desktop-mode iPad", () => {
    for (const reason of ["picker-dismissed", "ble-connect", "ble-unavailable"] as const) {
      const html = renderFailure(NAV.ipadDesktopMode, {
        transport: "webbluetooth",
        reason,
        detail: "",
      });
      expect(html, reason).not.toMatch(/macOS|Bridge|Terminal/);
      expect(html, reason).toContain("Try again");
    }
  });
});

describe("filtered Bluetooth list fallback", () => {
  afterEach(() => vi.unstubAllGlobals());

  it("leads with Show all devices after a filtered list on iPhone", () => {
    for (const reason of ["picker-dismissed", "ble-nothing-found", "ble-no-service"] as const) {
      const html = renderFailure(NAV.iphoneBluefy, {
        transport: "webbluetooth",
        reason,
        detail: "",
        bleScan: "filtered",
      });
      expect(html, reason).toContain("Show all devices");
      expect(html.indexOf("Show all devices"), reason).toBeLessThan(html.indexOf("Try again"));
    }
  });

  it("does not offer the full list again after the full list", () => {
    const html = renderFailure(NAV.iphoneBluefy, {
      transport: "webbluetooth",
      reason: "picker-dismissed",
      detail: "",
      bleScan: "all",
    });
    expect(html).not.toContain("Show all devices");
    expect(html).toContain("Try again");
  });

  it("has two different buttons for the same earbuds and for the list", () => {
    const html = renderFailure(NAV.iphoneBluefy, { transport: "webbluetooth", reason: "ble-connect", detail: "" });
    const tips = html.slice(html.indexOf("All tips"));
    expect(tips.match(/Try again/g)).toHaveLength(1);
    expect(tips).toContain("Open the list again");
  });

  it("shows the iPhone checklist tiles instead of repeating them as text steps", () => {
    const html = renderFailure(NAV.iphoneBluefy, {
      transport: "webbluetooth",
      reason: "ble-nothing-found",
      detail: "",
      bleScan: "filtered",
    });
    expect(html).toContain("data-ios-connect-prep");
    expect(html).toContain("Both in, lid open");
    expect(html).not.toContain("disconnect them in iOS Settings");
  });
});
