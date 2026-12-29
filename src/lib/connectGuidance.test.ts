import { describe, expect, it } from "vitest";
import { CONCLUSIONS } from "../connect/helper";
import { STEP_LOOK } from "../connect/steps";
import { translate, type MessageKey } from "../i18n";
import { MESSAGES } from "../testing/messages";
import {
  bareNumericRejectionCode,
  IOS_CONNECT_PREP,
  BRAVE_WEB_BLUETOOTH_FLAG,
  ConnectError,
  classifyConnectError,
  connectFailureReportText,
  connectGuidance,
  detectHostEnv,
  detectHostOs,
  firefoxCanListEarbuds,
  isBraveNavigator,
  isChooserDismissal,
  pickerNeverShown,
  isIosNavigator,
  probeBluetoothAvailability,
  shouldShowBraveBluetoothNotice,
  type ConnectFailureReason,
  type ConnectGuidance,
  type ConnectGuidanceInput,
  type ConnectTransport,
  type HostOs,
  type NavigatorLike,
} from "./connectGuidance";

const CHROME = "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36";

/** User-agent and capability fixtures for every host the Connect panel has to recognise. */
const HOSTS = {
  macChrome: {
    userAgent: `Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) ${CHROME}`,
    platform: "MacIntel",
    maxTouchPoints: 0,
  },
  // iPadOS Safari in its default "desktop website" mode: a Mac user agent with a touch screen.
  ipadDesktopMode: {
    userAgent:
      "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.0 Safari/605.1.15",
    platform: "MacIntel",
    maxTouchPoints: 5,
  },
  iphoneBluefy: {
    userAgent:
      "Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Mobile/15E148 Bluefy/3.8",
    platform: "iPhone",
    maxTouchPoints: 5,
  },
  windowsChrome: {
    userAgent: `Mozilla/5.0 (Windows NT 10.0; Win64; x64) ${CHROME}`,
    platform: "Win32",
    maxTouchPoints: 0,
  },
  windowsBrave: {
    userAgent: `Mozilla/5.0 (Windows NT 10.0; Win64; x64) ${CHROME}`,
    platform: "Win32",
    maxTouchPoints: 0,
    brave: { isBrave: async () => true },
  },
  androidChrome: {
    userAgent: `Mozilla/5.0 (Linux; Android 14; Pixel 8) ${CHROME.replace("Safari", "Mobile Safari")}`,
    platform: "Linux armv81",
    maxTouchPoints: 5,
  },
  // Android Chrome with "Desktop site" ticked: no "Android" in the user agent.
  androidDesktopSite: {
    userAgent: `Mozilla/5.0 (X11; Linux x86_64) ${CHROME}`,
    platform: "Linux aarch64",
    maxTouchPoints: 5,
  },
  androidBrave: {
    userAgent: `Mozilla/5.0 (Linux; Android 14; Pixel 8) ${CHROME.replace("Safari", "Mobile Safari")}`,
    platform: "Linux armv81",
    maxTouchPoints: 5,
    userAgentData: { brands: [{ brand: "Chromium" }, { brand: "Brave" }] },
  },
  linuxChrome: {
    userAgent: `Mozilla/5.0 (X11; Linux x86_64) ${CHROME}`,
    platform: "Linux x86_64",
    maxTouchPoints: 0,
  },
  chromeOs: {
    userAgent: `Mozilla/5.0 (X11; CrOS x86_64 14541.0.0) ${CHROME}`,
    platform: "Linux x86_64",
    maxTouchPoints: 0,
  },
} satisfies Record<string, NavigatorLike>;

function guide(over: Partial<ConnectGuidanceInput>): ConnectGuidance {
  return connectGuidance({
    os: "windows",
    brave: false,
    transport: "webserial",
    reason: "picker-dismissed",
    serialSupported: true,
    bleSupported: true,
    bridgeRunning: false,
    ...over,
  });
}

/** Everything a piece of guidance shows as text, in English. */
function textOf(g: ConnectGuidance): string {
  return [g.title, g.summary, ...g.steps]
    .map((key) => translate("en", key, { flag: BRAVE_WEB_BLUETOOTH_FLAG }))
    .join("\n");
}

describe("host detection", () => {
  it("recognises each operating system from its user agent and platform", () => {
    expect(detectHostOs(HOSTS.macChrome)).toBe("macos");
    expect(detectHostOs(HOSTS.windowsChrome)).toBe("windows");
    expect(detectHostOs(HOSTS.linuxChrome)).toBe("linux");
    expect(detectHostOs(HOSTS.chromeOs)).toBe("chromeos");
    expect(detectHostOs(HOSTS.androidChrome)).toBe("android");
    expect(detectHostOs(HOSTS.androidDesktopSite)).toBe("android");
    expect(detectHostOs(HOSTS.iphoneBluefy)).toBe("ios");
    expect(detectHostOs({})).toBe("unknown");
  });

  it("treats a desktop-mode iPad as iOS, never as a Mac", () => {
    expect(isIosNavigator(HOSTS.ipadDesktopMode)).toBe(true);
    expect(detectHostOs(HOSTS.ipadDesktopMode)).toBe("ios");
    // A real Mac has the same user agent but no touch screen.
    expect(isIosNavigator(HOSTS.macChrome)).toBe(false);
  });

  it("detects Brave by navigator.brave or its user-agent brand, and nothing else", () => {
    expect(isBraveNavigator(HOSTS.windowsBrave)).toBe(true);
    expect(isBraveNavigator(HOSTS.androidBrave)).toBe(true);
    expect(isBraveNavigator(HOSTS.windowsChrome)).toBe(false);
    expect(isBraveNavigator(HOSTS.macChrome)).toBe(false);
    expect(detectHostEnv(HOSTS.androidBrave)).toEqual({
      os: "android",
      brave: true,
    });
  });
});

describe("Firefox", () => {
  const firefox = (os: string, version: number): NavigatorLike => ({
    userAgent: `Mozilla/5.0 (${os}; rv:${version}.0) Gecko/20100101 Firefox/${version}.0`,
  });

  it("is told apart by its version, on computers only", () => {
    expect(detectHostEnv(firefox("Windows NT 10.0; Win64; x64", 156))).toEqual({
      os: "windows",
      brave: false,
      firefox: 156,
    });
    expect(detectHostEnv(firefox("Android 15; Mobile", 156)).firefox).toBeUndefined();
    expect(detectHostEnv(HOSTS.windowsChrome).firefox).toBeUndefined();
  });

  it("only counts as able to list earbuds where its filter for Bluetooth services works", () => {
    expect(firefoxCanListEarbuds(156, "windows")).toBe(true);
    expect(firefoxCanListEarbuds(160, "macos")).toBe(true);
    expect(firefoxCanListEarbuds(155, "windows")).toBe(false);
    expect(firefoxCanListEarbuds(160, "linux")).toBe(false);
  });
});

describe("classifyConnectError", () => {
  const notFound = (message: string) => new DOMException(message, "NotFoundError");

  it("tells a dismissed chooser apart from a chooser that never opened", () => {
    const cancelled = notFound("User cancelled the requestDevice() chooser.");
    expect(isChooserDismissal(cancelled)).toBe(true);
    expect(classifyConnectError(cancelled)).toBe("picker-dismissed");
    expect(classifyConnectError(notFound("No port selected by the user."))).toBe(
      "picker-dismissed",
    );
    expect(
      classifyConnectError(new DOMException("The user aborted a request.", "AbortError")),
    ).toBe("picker-dismissed");

    // Brave's default: Chromium reports it as NotFoundError too, but it is not a cancel.
    const disabled = notFound("Web Bluetooth API globally disabled.");
    expect(isChooserDismissal(disabled)).toBe(false);
    expect(classifyConnectError(disabled)).toBe("ble-disabled");

    for (const message of [
      "Bluetooth adapter not available.",
      "User or their enterprise policy has disabled Web Bluetooth.",
      "User denied the browser permission to scan for Bluetooth devices.",
    ]) {
      expect(isChooserDismissal(notFound(message)), message).toBe(false);
      expect(classifyConnectError(notFound(message)), message).toBe(
        "ble-unavailable",
      );
    }
  });

  it("tells a list that never appeared from one somebody closed, by the time it took", () => {
    // Yandex Browser on Android (AR-C998KY, AR-KRXRTW); the quickest real one took 386 ms.
    for (const ms of [20, 28, 84]) expect(pickerNeverShown(ms, "android"), String(ms)).toBe(true);
    for (const ms of [386, 619, 1046, 4892]) expect(pickerNeverShown(ms, "windows"), String(ms)).toBe(false);
    // Bluefy on iOS: 38 of 146 lists ended after 3 to 70 ms, the quickest real one took 746 ms.
    for (const ms of [3, 7, 70]) expect(pickerNeverShown(ms, "ios"), String(ms)).toBe(true);
    for (const ms of [746, 3000]) expect(pickerNeverShown(ms, "ios"), String(ms)).toBe(false);
    // A Mac leads to the Bridge either way.
    expect(pickerNeverShown(20, "macos")).toBe(false);
  });

  it("names another browser when no list appeared, not pairing steps", () => {
    for (const transport of ["webserial", "webbluetooth"] as const) {
      const android = guide({ os: "android", transport, reason: "picker-not-shown" });
      expect(android.tone).toBe("error");
      expect(android.title).toBe("guide.noListTitle");
      expect(android.steps).toEqual([
        "guide.noListChromeAndroid",
        "guide.noListSettings",
        "guide.androidPerms",
      ]);
      expect(android.actions).toContain(transport === "webserial" ? "serial" : "ble");
      expect(textOf(android)).toMatch(/Open Studio in Google Chrome\. Some Android browsers, such as Yandex Browser/);
      for (const os of ["windows", "linux", "chromeos"] as const) {
        const g = guide({ os, transport, reason: "picker-not-shown" });
        expect(g.steps, os).toEqual(["guide.noListChrome", "guide.noListSettings"]);
        expect(textOf(g), os).not.toMatch(/Android|Pair the earbuds/);
      }
    }
    expect(guide({ os: "android", reason: "picker-not-shown", bleSupported: false }).actions).toEqual(["serial"]);
    expect(
      guide({ os: "android", transport: "webbluetooth", reason: "picker-not-shown", serialSupported: false }).actions,
    ).toEqual(["ble"]);
  });

  it("keeps the reason a transport already attached, and splits the rest by stage", () => {
    expect(classifyConnectError(new ConnectError("port-open", "connect2.errLinkLost"))).toBe("port-open");
    expect(classifyConnectError(new ConnectError("ble-no-service", "connect2.errNoGatt"), true)).toBe(
      "ble-no-service",
    );
    expect(classifyConnectError(new Error("Timeout waiting for response"), true)).toBe(
      "handshake",
    );
    expect(classifyConnectError(new Error("boom"), false)).toBe("unknown");
    expect(
      classifyConnectError(new DOMException("Must be handling a user gesture.", "SecurityError")),
    ).toBe("unknown");
  });
});

describe("earbuds that connect to an iPhone and stay silent", () => {
  it("names HR and the way that works for them, before anything else", () => {
    const g = guide({ os: "ios", transport: "webbluetooth", reason: "handshake", serialSupported: false });
    expect(g.summary).toBe("connect2.iosSilentSummary");
    expect(g.steps[0]).toBe("guide.iosHrComputer");
    expect(g.steps).toContain("guide.iosPickName");
    expect(guide({ os: "android", transport: "webbluetooth", reason: "handshake" }).summary).toBe("guide.handshakeSummary");
  });
});

describe("connectGuidance on macOS", () => {
  const macReasons: ConnectFailureReason[] = [
    "picker-dismissed",
    "port-open",
    "handshake",
    "unknown",
  ];

  it("leads every failed or empty serial connect straight to the Bridge steps", () => {
    for (const reason of macReasons) {
      const g = guide({ os: "macos", reason });
      expect(g.bridge, reason).toBe("setup");
      expect(g.actions[0], reason).toBe("bridge");
      expect(g.tone, reason).toBe(reason === "picker-dismissed" ? "hint" : "error");
    }
    expect(guide({ os: "macos", reason: "picker-dismissed" }).title).toBe(
      "guide.macPickerTitle",
    );
  });

  it("says the Bridge is already running instead of repeating the setup", () => {
    const g = guide({ os: "macos", reason: "port-open", bridgeRunning: true });
    expect(g.bridge).toBe("ready");
    expect(g.actions[0]).toBe("bridge");
  });

  it("sends a failed BLE attempt to the Bridge too, and never to another operating system", () => {
    const reasons: ConnectFailureReason[] = [
      "picker-dismissed",
      "ble-connect",
      "ble-no-service",
      "ble-unavailable",
    ];
    for (const reason of reasons) {
      const g = guide({ os: "macos", transport: "webbluetooth", reason });
      expect(g.bridge, reason).toBe("setup");
      expect(g.actions, reason).toEqual(["bridge", "ble"]);
    }
    for (const transport of ["webserial", "webbluetooth", "bridge"] as const) {
      for (const reason of [...macReasons, ...reasons, "bridge-no-devices"] as const) {
        const text = textOf(guide({ os: "macos", transport, reason }));
        expect(text, `${transport}/${reason}`).not.toMatch(/Windows|Linux|Android/);
      }
    }
  });

  it("explains a Bridge that found no earbuds, or could not reach them", () => {
    const none = guide({ os: "macos", transport: "bridge", reason: "bridge-no-devices" });
    expect(none.summary).toBe("guide.bridgeNoDevicesSummary");
    expect(none.steps[0]).toBe("guide.bridgeNoDevicesStep");
    // Connected to the Mac and still not listed means there is no channel Studio can use.
    expect(none.steps[none.steps.length - 1]).toBe("guide.bridgeOtherChipStep");
    expect(none.actions).toEqual(["bridge"]);
    expect(none.bridge).toBe("hidden");

    // It knows better: they are paired with this Mac, and connected to something else.
    const away = guide({ os: "macos", transport: "bridge", reason: "earbuds-away" });
    expect(away.title).toBe("connect2.awayTitle");
    expect(away.steps.slice(0, 2)).toEqual(["guide.bridgeNoDevicesStep", "connect2.droppedOtherDevice"]);
    expect(away.actions).toEqual(["bridge"]);
    const noEntry = guide({ os: "macos", transport: "bridge", reason: "bridge-no-entry" });
    expect(noEntry.steps).toEqual(["guide.bridgeNoDevicesStep", "connect2.macRepair", "guide.bridgeOtherChipStep"]);

    const failed = guide({ os: "macos", transport: "bridge", reason: "handshake" });
    expect(failed.summary).toBe("guide.bridgeFailedSummary");
    expect(failed.steps).toContain("guide.bridgeRestartStep");
  });

  it("tells a Bridge that is not running from one the browser may not reach", () => {
    const missing = guide({ os: "macos", transport: "bridge", reason: "bridge-not-running" });
    expect(missing.bridge).toBe("setup");
    expect(missing.tone).toBe("hint");

    // Starting it again would not help: the browser is the one saying no.
    const blocked = guide({ os: "macos", transport: "bridge", reason: "bridge-blocked" });
    expect(blocked.bridge).toBe("hidden");
    expect(textOf(blocked)).not.toContain("paste this command");
    expect(blocked.actions[0]).toBe("reload");

    const noBluetooth = guide({ os: "macos", transport: "bridge", reason: "bridge-no-bluetooth" });
    expect(noBluetooth.steps).toContain("connect2.macBtTerminal");
  });

  it("tries the other channel of the same earbuds before anything else", () => {
    const g = guide({ os: "macos", transport: "bridge", reason: "handshake", bridgeOther: true });
    expect(g.steps[0]).toBe("connect2.bridgeOtherChannel");
    expect(g.actions[0]).toBe("bridge-other");
    // Studio picks it, so the owner need not look for an entry.
    expect(g.steps).not.toContain("guide.tryOtherEntry");
  });

  it("asks for a newer Bridge when the running one is old, whatever failed", () => {
    for (const transport of ["bridge", "webserial", "webbluetooth"] as const) {
      const g = guide({
        os: "macos",
        transport,
        reason: "handshake",
        bridgeRunning: true,
        bridgeOutdated: true,
      });
      expect(g.bridge, transport).toBe("update");
      expect(g.actions[0], transport).toBe("bridge");
      // "Run the command again" would restart the same old version.
      expect(g.steps, transport).not.toContain("guide.bridgeRestartStep");
    }
    // No earbuds connected to the Mac is not the Bridge's fault.
    expect(
      guide({
        os: "macos",
        transport: "bridge",
        reason: "bridge-no-devices",
        bridgeRunning: true,
        bridgeOutdated: true,
      }).summary,
    ).toBe("guide.bridgeNoDevicesSummary");
  });

  it("never offers the Bridge on a desktop-mode iPad", () => {
    const os = detectHostOs(HOSTS.ipadDesktopMode);
    for (const reason of ["picker-dismissed", "ble-connect", "handshake"] as const) {
      const g = guide({ os, transport: "webbluetooth", reason, serialSupported: false });
      expect(g.bridge, reason).toBe("hidden");
      // A device that was picked is tried again without the list, which is the hard part in Bluefy.
      expect(g.actions, reason).toEqual(reason === "ble-connect" ? ["ble-same", "ble"] : ["ble"]);
      expect(textOf(g), reason).not.toMatch(/macOS|Bridge|Terminal/);
    }
  });
});

describe("connectGuidance on Windows and Linux", () => {
  it("gives Windows the picker guidance macOS already had", () => {
    const g = guide({ os: detectHostOs(HOSTS.windowsChrome) });
    expect(g.tone).toBe("hint");
    expect(g.title).toBe("guide.pickerTitle");
    expect(g.steps).toEqual([
      "guide.winPair",
      "guide.pickEntry",
      "guide.winRepair",
      "guide.winOthers",
      "guide.stepCloseApps",
    ]);
    // Bluetooth LE never connected a single pair off the Mac in the reports.
    expect(g.actions).toEqual(["serial"]);
    expect(g.bridge).toBe("hidden");

    const text = textOf(g);
    // Pair first so the port exists, which entry to pick, and what to do with an empty list.
    expect(text).toContain("Windows Settings → Bluetooth & devices");
    expect(text).toContain("0099-aabbccddeeff");
    expect(text).toContain("No compatible devices found");
    expect(text).toContain("Remove device");
    expect(text).not.toMatch(/macOS|Bridge/);
  });

  it("explains the nameless rows in the Bluetooth LE chooser", () => {
    const g = guide({ os: "windows", transport: "webbluetooth" });
    expect(g.tone).toBe("hint");
    expect(g.steps).toEqual([
      "guide.serialAlt",
      "guide.bleStepName",
      "guide.bleStepPairingMode",
      "guide.bleStepChipsets",
    ]);
    expect(g.actions).toEqual(["serial", "ble"]);
    expect(textOf(g)).toContain("Unknown or unsupported device");
  });

  it("covers a port that will not open and a port that opens but stays silent", () => {
    const open = guide({ os: "windows", reason: "port-open" });
    expect(open.tone).toBe("error");
    expect(open.summary).toBe("guide.portOpenSummary");
    expect(open.steps[0]).toBe("guide.portBusy");
    expect(open.steps).toContain("guide.winRepair");

    const silent = guide({ os: "windows", reason: "handshake" });
    expect(silent.summary).toBe("guide.handshakeSummary");
    expect(silent.steps).toContain("guide.handshakeWrongDevice");
  });

  it("suggests the other entry when the picked channel is dead or silent", () => {
    for (const reason of ["port-open", "handshake"] as const) {
      expect(guide({ os: "windows", reason }).steps, reason).toContain("guide.tryOtherEntry");
      expect(guide({ os: "macos", transport: "bridge", reason }).steps, reason).toContain(
        "guide.tryOtherEntry",
      );
    }
    expect(guide({ os: "windows" }).steps).not.toContain("guide.tryOtherEntry");
  });

  it("names the entry when the standard one stayed silent, and leads to the TigerBuilder one", () => {
    // AR-6FRZV7, AR-PASFZS and AR-7CY45W: every pair that connected had opened the other entry.
    for (const os of ["windows", "linux", "chromeos", "android"] as const) {
      const g = guide({ os, reason: "handshake", serialEntry: "spp" });
      expect(g.tone, os).toBe("error");
      expect(g.summary, os).toBe("guide.standardEntrySummary");
      expect(g.steps[0], os).toBe("guide.standardEntryTb");
      expect(g.steps.at(-1), os).toBe("guide.unknownChip");
      expect(g.actions.slice(0, 2), os).toEqual(["serial-tb", "serial"]);
    }
    // The step names the button it means.
    for (const locale of ["en", "zh"] as const) {
      expect(MESSAGES[locale]["guide.standardEntryTb"]).toContain(MESSAGES[locale]["connect.filterTbOnly"]);
    }
    // The TigerBuilder entry itself staying silent is another problem.
    const own = guide({ os: "windows", reason: "handshake", serialEntry: "airoha" });
    expect(own.summary).toBe("guide.handshakeSummary");
    expect(own.actions).not.toContain("serial-tb");
    expect(guide({ os: "windows", reason: "handshake", serialEntry: "spp", serialSupported: false }).actions).not.toContain("serial-tb");
  });

  it("explains an empty list that only holds TigerBuilder earbuds", () => {
    const g = guide({ os: "windows", serialTbOnly: true });
    expect(g.tone).toBe("hint");
    expect(g.summary).toBe("guide.tbListSummary");
    expect(g.steps).toEqual(["guide.winPair", "guide.tbListEmpty", "guide.winRepair", "guide.winOthers", "guide.unknownChip"]);
    expect(g.actions[0]).toBe("serial");
  });

  it("uses system-neutral wording on Linux and ChromeOS", () => {
    for (const os of ["linux", "chromeos"] as const) {
      const g = guide({ os, bleSupported: false });
      expect(g.steps).toEqual([
        "guide.linuxPair",
        "guide.pickEntry",
        "guide.linuxRepair",
        "guide.stepCloseApps",
      ]);
      expect(g.actions).toEqual(["serial"]);
      expect(textOf(g)).not.toMatch(/Windows|macOS/);
    }
  });
});

describe("a link that dropped while connecting", () => {
  it("is not blamed on the chip or the entry, on any device", () => {
    for (const [os, transport, again] of [
      ["windows", "webserial", "serial"],
      ["android", "webserial", "serial"],
      ["ios", "webbluetooth", "ble-same"],
      ["macos", "bridge", "bridge"],
    ] as const) {
      const g = guide({ os, transport, reason: "link-dropped" });
      expect(g.title, os).toBe("connect2.droppedTitle");
      expect(g.actions, os).toEqual([again]);
      expect(textOf(g), os).not.toMatch(/TigerBuilder|entry|did not answer/);
    }
    // On a Mac the browser's own way is the shaky one, so the Bridge stays in reach.
    expect(guide({ os: "macos", reason: "link-dropped" }).actions).toEqual(["serial", "bridge"]);
  });
});

describe("connectGuidance on phones", () => {
  const reasons = [
    "picker-dismissed",
    "ble-nothing-found",
    "ble-connect",
    "ble-no-service",
    "handshake",
    "unknown",
  ] as const;

  it.each(["ios", "android"] as const)(
    "never tells %s users to turn off the Bluetooth the page itself needs",
    (os) => {
      for (const reason of reasons) {
        const g = guide({ os, transport: "webbluetooth", reason, serialSupported: false });
        expect(textOf(g), reason).not.toMatch(/turn the phone’s Bluetooth off/);
      }
    },
  );

  it("gives one consistent route when an iPhone connection does not complete", () => {
    const g = guide({
      os: "ios",
      transport: "webbluetooth",
      reason: "ble-connect",
      serialSupported: false,
    });
    expect(g.steps).toEqual([
      "guide.iosCaseFirst",
      "guide.iosPickName",
      "guide.iosTakeOutNext",
      "guide.phoneCloseApps",
      "guide.bleKeepClose",
      "guide.iosUseComputer",
    ]);
  });

  it("starts with the open case on an iPhone, and never calls the case the problem (#60)", () => {
    // Worn and connected, one owner's S705 is almost never found; in the case it is.
    expect(IOS_CONNECT_PREP.indexOf("guide.iosCaseFirst")).toBeLessThan(IOS_CONNECT_PREP.indexOf("guide.iosTakeOutNext"));
    for (const locale of ["en", "zh"] as const) {
      expect(MESSAGES[locale]["guide.iosNothingFoundSummary"]).toMatch(/open case, and for a short time after|打开的充电盒中，以及取出后的短时间内/);
      // Three minutes after taking them out, they were gone from the list.
      expect(MESSAGES[locale]["connect.iosTileTakeOutBody"]).toMatch(/right away|立即/);
      expect(MESSAGES[locale]["connect.iosTileBudsBody"]).toMatch(/lid open|盒盖打开/);
    }
    for (const reason of ["picker-dismissed", "ble-nothing-found", "ble-connect", "handshake"] as const) {
      const g = guide({ os: "ios", transport: "webbluetooth", reason, serialSupported: false });
      // Tested by that owner: disconnecting in iOS Settings doesn't make them show up.
      expect(textOf(g), reason).not.toMatch(/disconnect them in iOS/i);
      expect(g.steps, reason).not.toContain("guide.stepBudsOut");
      expect(g.steps, reason).not.toContain("guide.bleStepPairingMode");
    }
  });
});

describe("connectGuidance on Android", () => {
  it("starts with the permissions Android needs and offers only BLE", () => {
    const g = guide({
      os: detectHostOs(HOSTS.androidChrome),
      transport: "webbluetooth",
      serialSupported: false,
    });
    expect(g.steps).toEqual([
      "guide.androidPerms",
      "guide.androidBuds",
      "guide.bleStepName",
      "guide.bleStepPairingMode",
      "guide.bleStepChipsets",
    ]);
    expect(g.actions).toEqual(["ble"]);
  });

  it("gives phone steps over Web Serial, which Chrome on Android has too", () => {
    const os = detectHostOs(HOSTS.androidChrome);
    const empty = guide({ os });
    expect(empty.steps).toEqual([
      "guide.androidPair",
      "guide.pickEntry",
      "guide.androidRepair",
      "guide.androidRestart",
      "guide.phoneCloseApps",
      "guide.androidOtherChip",
    ]);
    for (const reason of ["picker-dismissed", "port-open", "handshake", "unknown"] as const) {
      const text = textOf(guide({ os, reason }));
      expect(text, reason).not.toMatch(/computer/i);
      // Turning the phone's Bluetooth off would cut the browser off as well.
      expect(text, reason).not.toContain("turn the phone’s Bluetooth off");
    }
  });

  it("offers the serial list after a failed Bluetooth LE connect when the phone has it", () => {
    for (const reason of ["picker-dismissed", "handshake"] as const) {
      const g = guide({ os: "android", transport: "webbluetooth", reason });
      expect(g.actions, reason).toEqual(["serial", "ble"]);
      expect(g.steps[0], reason).toBe("guide.androidSerialAlt");
    }
  });

  it("sends Android from a failed BLE connection to the serial list, by one consistent route", () => {
    for (const reason of ["ble-connect", "unknown"] as const) {
      const g = guide({ os: "android", transport: "webbluetooth", reason });
      expect(g.actions, reason).toEqual(["serial", "ble"]);
      expect(g.steps, reason).toEqual([
        "guide.androidPair",
        "guide.pickEntry",
        "guide.androidRepair",
        "guide.phoneCloseApps",
        "guide.androidOtherChip",
      ]);
      // The serial list needs them connected, so not also "lid open" or "disconnect them".
      expect(textOf(g), reason).not.toMatch(/lid open|disconnect them/i);
    }
    // Without Web Serial, BLE is all there is.
    const bleOnly = guide({
      os: "android",
      transport: "webbluetooth",
      reason: "ble-connect",
      serialSupported: false,
    });
    expect(bleOnly.actions).toEqual(["ble"]);
    expect(bleOnly.steps).toContain("guide.bleStepPairingMode");
  });

  it("says what a picked device was missing", () => {
    const g = guide({
      os: "android",
      transport: "webbluetooth",
      reason: "ble-no-service",
      serialSupported: false,
    });
    expect(g.summary).toBe("guide.bleNoServiceSummary");
    expect(textOf(g)).toContain("HR or Bluetrum");
  });

  it("does not tell iPhone owners that their earbuds are the wrong ones", () => {
    const g = guide({ os: "ios", transport: "webbluetooth", reason: "ble-no-service", serialSupported: false });
    expect(g.summary).toBe("connect2.iosNoServiceSummary");
    expect(g.steps.slice(0, 2)).toEqual(["guide.iosPickName", "guide.iosCaseFirst"]);
    expect(textOf(g)).toContain("HR and Bluetrum");
  });

  it("never sends HR or Bluetrum owners to Bluetooth LE without saying it cannot work", () => {
    const keys: MessageKey[] = [
      "guide.macBleAlt",
      "guide.bleStepChipsets",
      "guide.bleNoServiceSummary",
    ];
    for (const locale of Object.keys(MESSAGES) as (keyof typeof MESSAGES)[]) {
      for (const key of keys) {
        expect(translate(locale, key), `${locale} ${key}`).toMatch(/HR.*(Bluetrum|中科蓝讯)/);
      }
    }
  });
});

describe("connectGuidance on Brave", () => {
  it("names the exact flag and offers the serial path on a desktop", () => {
    const env = detectHostEnv(HOSTS.windowsBrave);
    const g = guide({ ...env, transport: "webbluetooth", reason: "ble-disabled" });
    expect(g.title).toBe("guide.braveTitle");
    expect(g.braveFlag).toBe(true);
    expect(g.steps).toEqual([
      "guide.braveStep1",
      "guide.braveStep2",
      "guide.braveStep3",
      "guide.braveAltSerial",
    ]);
    expect(g.actions).toEqual(["ble", "serial"]);
    expect(textOf(g)).toContain("brave://flags/#brave-web-bluetooth-api");
  });

  it("points Android at another browser, and a Mac at the Bridge", () => {
    const android = guide({
      ...detectHostEnv(HOSTS.androidBrave),
      transport: "webbluetooth",
      reason: "ble-disabled",
      serialSupported: false,
    });
    expect(android.steps.at(-1)).toBe("guide.braveAltOther");
    expect(android.actions).toEqual(["ble"]);

    const mac = guide({
      os: "macos",
      brave: true,
      transport: "webbluetooth",
      reason: "ble-disabled",
    });
    expect(mac.steps.at(-1)).toBe("guide.braveAltBridge");
    expect(mac.actions).toEqual(["ble", "bridge"]);
  });

  it("does not blame Brave when another browser has Web Bluetooth switched off", () => {
    const g = guide({ transport: "webbluetooth", reason: "ble-disabled" });
    expect(g.title).toBe("guide.bleOffTitle");
    expect(g.braveFlag).toBe(false);
    expect(textOf(g)).not.toContain("Brave");
  });

  it("shows the notice up front only when Bluetooth is Brave's one way in", () => {
    const base = {
      brave: true,
      serialSupported: false,
      bleSupported: true,
      bleAvailability: "unavailable",
    } as const;
    expect(shouldShowBraveBluetoothNotice(base)).toBe(true);
    // navigator.bluetooth missing altogether.
    expect(
      shouldShowBraveBluetoothNotice({ ...base, bleSupported: false, bleAvailability: "unknown" }),
    ).toBe(true);
    // The flag is already on.
    expect(shouldShowBraveBluetoothNotice({ ...base, bleAvailability: "available" })).toBe(false);
    expect(shouldShowBraveBluetoothNotice({ ...base, bleAvailability: "unknown" })).toBe(false);
    // Desktop Brave connects over Web Serial, so there is nothing to warn about.
    expect(shouldShowBraveBluetoothNotice({ ...base, serialSupported: true })).toBe(false);
    expect(shouldShowBraveBluetoothNotice({ ...base, brave: false })).toBe(false);
  });
});

describe("probeBluetoothAvailability", () => {
  it("reads getAvailability() and treats a globally disabled API as unavailable", async () => {
    expect(await probeBluetoothAvailability({})).toBe("unavailable");
    expect(await probeBluetoothAvailability({ bluetooth: {} })).toBe("unknown");
    expect(
      await probeBluetoothAvailability({ bluetooth: { getAvailability: async () => true } }),
    ).toBe("available");
    // Brave with the flag off: Chromium resolves false rather than rejecting.
    expect(
      await probeBluetoothAvailability({ bluetooth: { getAvailability: async () => false } }),
    ).toBe("unavailable");
    expect(
      await probeBluetoothAvailability({
        bluetooth: {
          getAvailability: async () => {
            throw new DOMException("Web Bluetooth API globally disabled.", "NotFoundError");
          },
        },
      }),
    ).toBe("unavailable");
    expect(
      await probeBluetoothAvailability({
        bluetooth: {
          getAvailability: async () => {
            throw new Error("something else");
          },
        },
      }),
    ).toBe("unknown");
  });
});

describe("connectFailureReportText", () => {
  it("says what was attempted and how it was classified, with the raw error when there is one", () => {
    expect(
      connectFailureReportText({
        transport: "webserial",
        reason: "port-open",
        detail: "Failed to open serial port.\n",
      }),
    ).toBe("[webserial: port-open] Failed to open serial port.");
    // A dismissed picker has no error text: the tag alone still tells the two apart.
    expect(
      connectFailureReportText({
        transport: "webbluetooth",
        reason: "picker-dismissed",
        detail: "",
      }),
    ).toBe("[webbluetooth: picker-dismissed]");
    expect(
      connectFailureReportText({ transport: "webserial", reason: "handshake", detail: "", serialEntry: "spp" }),
    ).toBe("[webserial: handshake, spp entry]");
    expect(
      connectFailureReportText({ transport: "webserial", reason: "picker-dismissed", detail: "", serialTbOnly: true }),
    ).toBe("[webserial: picker-dismissed, TigerBuilder list]");
  });
});

describe("connectGuidance after an update that was cut off", () => {
  it("never sends a half-written earbud into the case, and still has something to try", () => {
    const into = /\bin the case\b|charge the earbuds/i;
    let left = 0;
    for (const os of ["macos", "windows", "linux", "android", "ios"] as const) {
      for (const transport of ["webserial", "webbluetooth", "bridge"] as const) {
        for (const reason of ["link-dropped", "ble-connect", "picker-dismissed", "handshake", "earbuds-away", "port-open"] as const) {
          const steps = (keepOutOfCase: boolean) =>
            guide({ os, transport, reason, keepOutOfCase }).steps.filter((k) => into.test(MESSAGES.en[k]));
          left += steps(false).length;
          expect(steps(true), `${os} ${transport} ${reason}`).toEqual([]);
          expect(guide({ os, transport, reason, keepOutOfCase: true }).steps.length).toBeGreaterThan(0);
        }
      }
    }
    expect(left).toBeGreaterThan(10);
  });
});

describe("connectGuidance coverage", () => {
  const oses: HostOs[] = ["macos", "windows", "linux", "chromeos", "android", "ios", "unknown"];
  const transports: ConnectTransport[] = ["webserial", "webbluetooth", "bridge"];
  const reasons: ConnectFailureReason[] = [
    "picker-dismissed",
    "picker-not-shown",
    "port-open",
    "handshake",
    "link-dropped",
    "ble-disabled",
    "ble-unavailable",
    "ble-connect",
    "ble-no-service",
    "ble-nothing-found",
    "ble-refused",
    "ios-list-never-opened",
    "bridge-not-running",
    "bridge-blocked",
    "bridge-no-bluetooth",
    "bridge-no-devices",
    "bridge-no-entry",
    "unsupported",
    "unknown",
  ];

  it("always says what to try next, in both languages, for every platform and transport", () => {
    const en = MESSAGES.en as Record<string, string>;
    const zh = MESSAGES.zh as Record<string, string>;
    for (const os of oses) {
      for (const transport of transports) {
        for (const reason of reasons) {
          for (const brave of [false, true]) {
            for (const serialSupported of [false, true]) {
              for (const bleSupported of [false, true]) {
                const g = connectGuidance({
                  os,
                  brave,
                  transport,
                  reason,
                  serialSupported,
                  bleSupported,
                  bridgeRunning: false,
                });
                const where = `${os}/${transport}/${reason}/brave=${brave}`;
                expect(g.steps.length > 0 || g.bridge !== "hidden", where).toBe(true);
                expect(new Set(g.steps).size, where).toBe(g.steps.length);
                const keys: MessageKey[] = [g.title, g.summary, ...g.steps];
                for (const key of keys) {
                  expect(en[key], `${where}: en ${key}`).toBeTruthy();
                  expect(zh[key], `${where}: zh ${key}`).toBeTruthy();
                }
                // The Bridge is a macOS binary: never offer or mention it anywhere else.
                if (os !== "macos") {
                  expect(g.bridge, where).toBe("hidden");
                  expect(g.actions, where).not.toContain("bridge");
                  for (const key of keys) {
                    expect(en[key] + zh[key], `${where}: ${key}`).not.toMatch(
                      /macOS|Terminal/,
                    );
                  }
                }
                // Never offer a button for an API this browser does not have.
                if (!serialSupported) expect(g.actions, where).not.toContain("serial");
                // The step-by-step help shows one step at a time, under a few words of its own.
                if (!g.together) {
                  for (const key of g.steps) {
                    if (!CONCLUSIONS.includes(key)) expect(STEP_LOOK[key], `${where}: ${key}`).toBeDefined();
                  }
                }
              }
            }
          }
        }
      }
    }
  });
});

describe("Bluefy on iOS", () => {
  it("names Bluefy, not the earbuds, when its list never opened or it refuses at once", () => {
    for (const reason of ["ios-list-never-opened", "ble-refused"] as const) {
      const g = guide({ os: "ios", transport: "webbluetooth", reason, serialSupported: false });
      expect(textOf(g), reason).toContain("Bluefy");
      expect(g.steps[0], reason).toBe("connect2.iosReload");
      expect(g.actions[0], reason).toBe("reload");
      expect(g.steps.at(-1), reason).toBe("guide.iosUseComputer");
    }
  });

  it("treats a bare numeric requestDevice rejection on iOS as nothing usable found", () => {
    for (const e of ["2", 2, new Error("2"), { message: " 2 " }]) {
      expect(bareNumericRejectionCode(e)).toBe("2");
      expect(classifyConnectError(e, false, "ios")).toBe("ble-nothing-found");
      // Elsewhere, or once the link was up, it stays what it was.
      expect(classifyConnectError(e, false, "android")).toBe("unknown");
      expect(classifyConnectError(e, true, "ios")).toBe("handshake");
    }
    expect(bareNumericRejectionCode(new Error("GATT error 2"))).toBeNull();
    expect(classifyConnectError(new Error("boom"), false, "ios")).toBe("unknown");
  });

  it("gives the iOS prep steps for nothing found, a dismissed list and no Bluetooth", () => {
    const base = {
      os: "ios" as const,
      brave: false,
      transport: "webbluetooth" as const,
      serialSupported: false,
      bleSupported: true,
      bridgeRunning: false,
    };
    const nothing = connectGuidance({ ...base, reason: "ble-nothing-found" });
    expect(nothing.tone).toBe("hint");
    expect(nothing.summary).toBe("guide.iosNothingFoundSummary");
    const dismissed = connectGuidance({ ...base, reason: "picker-dismissed" });
    const unsupported = connectGuidance({ ...base, bleSupported: false, reason: "unsupported" });
    for (const g of [nothing, dismissed, unsupported]) {
      for (const key of IOS_CONNECT_PREP) expect(g.steps).toContain(key);
    }
    // Android keeps its own steps.
    const android = connectGuidance({ ...base, os: "android", reason: "picker-dismissed" });
    expect(android.steps).not.toContain("guide.iosPickName");
  });
});

describe("Huilian over BLE copy", () => {
  it("says that two Huilian pairs have connected on an iPhone (AR-BC4D42, AR-M659HJ), and none on a Mac", () => {
    for (const key of ["connect.readyInBleBrowser", "connect.iosBluefyBody", "guide.bleStepChipsets"] as const) {
      expect(MESSAGES.en[key], key).toMatch(/Two pairs of Huilian earbuds have connected (this way|there) so far/);
      expect(MESSAGES.zh[key], key).toMatch(/两副慧联耳机.*连接成功过/);
    }
    expect(MESSAGES.en["guide.macBleAlt"]).toContain("Huilian earbuds have not been tested this way yet");
    expect(MESSAGES.zh["guide.macBleAlt"]).toMatch(/慧联耳机还没有.*测试过/);
  });

  it("says what Huilian earbuds are called in the list, wherever a row has to be picked", () => {
    for (const messages of Object.values(MESSAGES)) {
      for (const key of ["guide.iosPickName", "guide.bleStepName", "guide.iosNothingFoundSummary", "connect.iosTilePickBody", "connect2.askListHuilian"] as const) {
        expect(messages[key], key).toMatch(/Huilian|慧联/);
        expect(messages[key], key).toContain("StarFun BLE");
      }
    }
  });

  it("names both makers that a phone can only reach with an Android browser", () => {
    for (const key of ["connect.iosBluefyBody", "connect.readyInBleBrowser", "guide.iosHrComputer"] as const) {
      expect(MESSAGES.en[key], key).toMatch(/HR.*Bluetrum.*Chrome or Edge on a computer or an Android phone/);
      expect(MESSAGES.zh[key], key).toMatch(/HR.*中科蓝讯.*安卓手机/);
    }
  });
});
