/**
 * Connect troubleshooting: pure host detection, failure classification and the
 * "what to try next" guidance shown when a connect attempt fails or the device
 * picker is closed without a choice.
 *
 * Nothing in here touches the DOM or a transport, so every branch is covered by
 * fixtures in `connectGuidance.test.ts` (macOS, Windows, Linux, Android,
 * desktop-mode iPad and Brave).
 */

import type { MessageKey } from "../i18n";

export type HostOs =
  | "macos"
  | "windows"
  | "linux"
  | "chromeos"
  | "android"
  | "ios"
  | "unknown";

/** The slice of `navigator` that host detection reads (injectable for tests). */
export interface NavigatorLike {
  userAgent?: string;
  platform?: string;
  maxTouchPoints?: number;
  /** Brave exposes `navigator.brave` (with `isBrave()`); other Chromium browsers do not. */
  brave?: unknown;
  userAgentData?: { brands?: ReadonlyArray<{ brand: string }> };
}

export interface HostEnv {
  os: HostOs;
  brave: boolean;
}

function currentNavigator(): NavigatorLike | undefined {
  return typeof navigator === "undefined"
    ? undefined
    : (navigator as unknown as NavigatorLike);
}

/**
 * iPhone, iPad or iPod. iPadOS in desktop mode reports a Mac user agent and
 * `MacIntel`, so it is recognised by its touch points; it cannot run the macOS Bridge.
 */
export function isIosNavigator(
  nav: NavigatorLike | undefined = currentNavigator(),
): boolean {
  if (!nav) return false;
  return (
    /iPhone|iPad|iPod/i.test(nav.userAgent ?? "") ||
    (nav.platform === "MacIntel" && (nav.maxTouchPoints ?? 0) > 1)
  );
}

export function detectHostOs(
  nav: NavigatorLike | undefined = currentNavigator(),
): HostOs {
  if (!nav) return "unknown";
  const ua = nav.userAgent ?? "";
  const platform = nav.platform ?? "";
  if (isIosNavigator(nav)) return "ios";
  if (/Android/i.test(ua)) return "android";
  // Android Chrome in "Desktop site" mode drops "Android" from the user agent but keeps
  // an ARM Linux platform and a touch screen.
  if (
    /Linux (arm|aarch64)/i.test(platform) &&
    (nav.maxTouchPoints ?? 0) > 0
  ) {
    return "android";
  }
  if (/Mac|Macintosh/i.test(platform || ua)) return "macos";
  if (/Win/i.test(platform) || /Windows/i.test(ua)) return "windows";
  if (/CrOS/i.test(ua)) return "chromeos";
  if (/Linux|X11/i.test(platform) || /Linux|X11/i.test(ua)) return "linux";
  return "unknown";
}

export function isBraveNavigator(
  nav: NavigatorLike | undefined = currentNavigator(),
): boolean {
  if (!nav) return false;
  if (nav.brave) return true;
  return Boolean(
    nav.userAgentData?.brands?.some((b) => /brave/i.test(b.brand)),
  );
}

export function detectHostEnv(
  nav: NavigatorLike | undefined = currentNavigator(),
): HostEnv {
  return { os: detectHostOs(nav), brave: isBraveNavigator(nav) };
}

/**
 * Brave ships with Web Bluetooth disabled (`kBraveWebBluetoothAPI` is off by default in
 * brave-core, and its Bluetooth delegate then answers "globally disabled"). This is the
 * flag that turns it on, on desktop and Android. Pages cannot link to `brave://` URLs,
 * so the UI offers it as text to copy.
 */
export const BRAVE_WEB_BLUETOOTH_FLAG = "brave://flags/#brave-web-bluetooth-api";

export type BluetoothAvailability = "available" | "unavailable" | "unknown";

/**
 * Ask the browser whether Web Bluetooth can be used right now, without a user gesture.
 * Chromium resolves `getAvailability()` to `false` when the embedder has the API globally
 * disabled (Brave's default) and when there is no Bluetooth adapter.
 */
export async function probeBluetoothAvailability(
  nav: unknown = typeof navigator === "undefined" ? undefined : navigator,
): Promise<BluetoothAvailability> {
  const bt = (
    nav as { bluetooth?: { getAvailability?: () => Promise<boolean> } } | undefined
  )?.bluetooth;
  if (!bt) return "unavailable";
  if (typeof bt.getAvailability !== "function") return "unknown";
  try {
    return (await bt.getAvailability()) ? "available" : "unavailable";
  } catch (e) {
    return isBluetoothGloballyDisabledMessage(messageOf(e))
      ? "unavailable"
      : "unknown";
  }
}

export type ConnectTransport = "webserial" | "webbluetooth" | "bridge";

export type ConnectFailureReason =
  /** The device chooser was closed without a selection (empty list, or the user cancelled). */
  | "picker-dismissed"
  /** The browser ended the request at once, so a list never appeared (see `pickerNeverShown`). */
  | "picker-not-shown"
  /** A serial port was chosen but `port.open()` failed. */
  | "port-open"
  /** The link opened but no supported chipset answered its handshake. */
  | "handshake"
  /** The browser has Web Bluetooth switched off for every site (Brave's default). */
  | "ble-disabled"
  /** Bluetooth is off, missing, or the browser may not use it. */
  | "ble-unavailable"
  /** A BLE device was chosen but the GATT connection failed or timed out. */
  | "ble-connect"
  /** The chosen BLE device has neither the Airoha nor the Huilian control service. */
  | "ble-no-service"
  /**
   * iOS (Bluefy): the device list closed with a bare numeric code instead of a
   * `NotFoundError`, i.e. nothing usable was found or picked.
   */
  | "ble-nothing-found"
  /** The macOS Bridge is running but sees no connected earbuds. */
  | "bridge-no-devices"
  /** The browser has no usable API for this transport. */
  | "unsupported"
  | "unknown";

/** An error that already knows why the connect attempt failed. */
export class ConnectError extends Error {
  readonly reason: ConnectFailureReason;

  constructor(reason: ConnectFailureReason, message: string) {
    super(message);
    this.name = "ConnectError";
    this.reason = reason;
  }
}

function messageOf(e: unknown): string {
  if (e instanceof Error) return e.message;
  if (e && typeof e === "object" && "message" in e) {
    return String((e as { message: unknown }).message);
  }
  return String(e);
}

function nameOf(e: unknown): string {
  return e && typeof e === "object" && "name" in e
    ? String((e as { name: unknown }).name)
    : "";
}

/** Chromium's `requestDevice()` rejection when the embedder disabled Web Bluetooth. */
export function isBluetoothGloballyDisabledMessage(message: string): boolean {
  return /Web Bluetooth API globally disabled/i.test(message);
}

/**
 * `requestDevice()` rejections that are NOT a dismissed chooser although Chromium reports
 * them as `NotFoundError` too: no adapter, Bluetooth disabled by the user or a policy,
 * or the OS scan permission was denied.
 */
function isBluetoothUnavailableMessage(message: string): boolean {
  return /adapter not available|disabled Web Bluetooth|denied the browser permission|Bluetooth permission has been blocked/i.test(
    message,
  );
}

/**
 * True when a device chooser was closed without a selection. Chromium rejects with
 * `NotFoundError` both for that and for "chooser never shown" conditions, which are
 * real failures and must not be swallowed as a cancel.
 */
export function isChooserDismissal(e: unknown): boolean {
  const name = nameOf(e);
  if (name !== "NotFoundError" && name !== "AbortError") return false;
  const message = messageOf(e);
  return (
    !isBluetoothGloballyDisabledMessage(message) &&
    !isBluetoothUnavailableMessage(message)
  );
}

/** A device list that "closed" sooner than this was never on screen. */
export const PICKER_MIN_MS = 250;

/**
 * True when the browser ended a device request without ever showing its list. It rejects exactly as
 * if someone had closed the list, only the time gives it away: Yandex Browser on Android offers
 * both APIs and answers after 20 to 84 ms (AR-C998KY, AR-KRXRTW), while the quickest of 31 other
 * reports took 386 ms. A site that is blocked from Bluetooth or serial ports ends the same way.
 * Not used on a Mac, where every route leads to the Bridge, or on iOS, where Bluefy has its own codes.
 */
export function pickerNeverShown(elapsedMs: number, os: HostOs): boolean {
  return os !== "macos" && os !== "ios" && elapsedMs < PICKER_MIN_MS;
}

/**
 * The code when a rejection is nothing but a number: Bluefy on iOS rejects
 * `requestDevice()` with a bare `"2"` (or similar) instead of a `NotFoundError` when its
 * list closes without a usable device. `null` for anything else.
 */
export function bareNumericRejectionCode(e: unknown): string | null {
  if (typeof e === "number" && Number.isFinite(e)) return String(e);
  const text =
    typeof e === "string"
      ? e
      : e && typeof e === "object" && "message" in e
        ? String((e as { message: unknown }).message)
        : null;
  const m = text === null ? null : /^\s*(-?\d{1,6})\s*$/.exec(text);
  return m ? m[1] : null;
}

/**
 * Work out why a connect attempt failed.
 * `linkOpened` is true once the transport was up and the chipset handshakes had started.
 * `os` lets an iOS (Bluefy) bare-numeric rejection count as "nothing usable was found".
 */
export function classifyConnectError(
  e: unknown,
  linkOpened = false,
  os?: HostOs,
): ConnectFailureReason {
  if (e instanceof ConnectError) return e.reason;
  const message = messageOf(e);
  if (isBluetoothGloballyDisabledMessage(message)) return "ble-disabled";
  if (isBluetoothUnavailableMessage(message)) return "ble-unavailable";
  if (isChooserDismissal(e)) return "picker-dismissed";
  if (os === "ios" && !linkOpened && bareNumericRejectionCode(e) !== null) {
    return "ble-nothing-found";
  }
  return linkOpened ? "handshake" : "unknown";
}

/**
 * What to know before connecting on an iPhone or iPad: shown on the connect panel (in
 * Bluefy and in the no-Web-Bluetooth card) and in iOS connect guidance.
 */
export const IOS_CONNECT_PREP: readonly MessageKey[] = [
  "guide.iosNoSystemLink",
  "guide.iosCaseFirst",
  "guide.iosPickName",
  "guide.iosTakeOutNext",
  "guide.iosHrComputer",
  "guide.iosNoBtBrowsers",
];

/** `serial-tb` reopens the serial list with TigerBuilder control channels only. */
export type ConnectAction = "serial" | "serial-tb" | "ble" | "bridge";

/**
 * Web Serial only: which kind of entry was opened. `spp` is the standard serial port (0x1101)
 * that many Bluetooth earbuds have, also ones Studio can't talk to. TigerBuilder earbuds list it
 * next to their control channel (`airoha`) and never answer on it.
 */
export type SerialEntry = "airoha" | "spp";

export interface ConnectGuidanceInput {
  os: HostOs;
  brave: boolean;
  /** The transport that was attempted. */
  transport: ConnectTransport | "demo";
  reason: ConnectFailureReason;
  serialSupported: boolean;
  bleSupported: boolean;
  /** macOS only: the local Bridge answered a probe. */
  bridgeRunning: boolean;
  /** macOS only: that Bridge is older than the one Studio offers. */
  bridgeOutdated?: boolean;
  /** The entry that was opened, once there is one. */
  serialEntry?: SerialEntry;
  /** The serial list only held TigerBuilder control channels. */
  serialTbOnly?: boolean;
}

export interface ConnectGuidance {
  /** `hint` for a dismissed chooser (nothing failed yet), `error` otherwise. */
  tone: "error" | "hint";
  title: MessageKey;
  /** One or two sentences: what happened and, where known, why. */
  summary: MessageKey;
  /** Ordered next steps for this platform and transport. */
  steps: MessageKey[];
  /**
   * macOS Bridge block: `setup` shows the exact Terminal steps and the command,
   * `ready` says the Bridge is already running, `update` says the running one is too old
   * and shows the command for the new one, `hidden` shows nothing.
   */
  bridge: "hidden" | "setup" | "ready" | "update";
  /** Show the Brave flag address with a copy button. */
  braveFlag: boolean;
  /** Buttons to offer, most useful first. The attempted transport means "try again". */
  actions: ConnectAction[];
}

function isDesktop(os: HostOs): boolean {
  return os !== "android" && os !== "ios";
}

function dedupe<T>(items: T[]): T[] {
  return Array.from(new Set(items));
}

/** Brave (or another browser) has Web Bluetooth switched off for every site. */
function bluetoothDisabledGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const serialWorks = i.serialSupported && isDesktop(i.os);
  if (!i.brave) {
    return {
      tone: "error",
      title: "guide.bleOffTitle",
      summary: "guide.bleOffSummary",
      steps: [serialWorks ? "guide.serialAlt" : "guide.useChromeEdge"],
      bridge: "hidden",
      braveFlag: false,
      actions: serialWorks ? ["serial"] : [],
    };
  }
  const actions: ConnectAction[] = ["ble"];
  if (i.os === "macos") actions.push("bridge");
  else if (serialWorks) actions.push("serial");
  return {
    tone: "error",
    title: "guide.braveTitle",
    summary: "guide.braveSummary",
    steps: [
      "guide.braveStep1",
      "guide.braveStep2",
      "guide.braveStep3",
      // The way around the flag: the Bridge on a Mac, Web Serial on other desktops
      // (on by default in Brave), another browser on a phone.
      i.os === "macos"
        ? "guide.braveAltBridge"
        : serialWorks
          ? "guide.braveAltSerial"
          : "guide.braveAltOther",
    ],
    bridge: "hidden",
    braveFlag: true,
    actions,
  };
}

/** macOS: every browser-side failure leads to the Bridge. */
function macGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const outdated = i.bridgeRunning && i.bridgeOutdated === true;
  if (i.transport === "bridge") {
    const noDevices = i.reason === "bridge-no-devices";
    return {
      tone: "error",
      title: "connect.couldntConnect",
      summary: noDevices
        ? "guide.bridgeNoDevicesSummary"
        : "guide.bridgeFailedSummary",
      steps: noDevices
        ? [
            "guide.bridgeNoDevicesStep",
            "guide.stepBudsOut",
            "guide.stepCloseApps",
            "guide.bridgeOtherChipStep",
          ]
        : [
            "guide.stepBudsOut",
            "guide.stepCloseApps",
            "guide.tryOtherEntry",
            // Running the same old Bridge again would not help.
            ...(outdated ? [] : (["guide.bridgeRestartStep"] as MessageKey[])),
          ],
      bridge: outdated ? "update" : "hidden",
      braveFlag: false,
      actions: ["bridge"],
    };
  }

  const dismissed = i.reason === "picker-dismissed";
  const viaBle = i.transport === "webbluetooth";
  const summary: MessageKey = viaBle
    ? "guide.macBleSummary"
    : dismissed
      ? "guide.macPickerSummary"
      : i.reason === "port-open"
        ? "guide.macPortSummary"
        : i.reason === "handshake"
          ? "guide.macHandshakeSummary"
          : "guide.macGenericSummary";
  const steps: MessageKey[] = [];
  if (dismissed || i.reason === "ble-unavailable") {
    steps.push("guide.macBtPermission");
  }
  if (i.bleSupported) steps.push("guide.macBleAlt");
  const actions: ConnectAction[] = ["bridge"];
  if (i.bleSupported) actions.push("ble");
  return {
    tone: dismissed ? "hint" : "error",
    title: dismissed ? "guide.macPickerTitle" : "connect.couldntConnect",
    summary,
    steps,
    bridge: outdated ? "update" : i.bridgeRunning ? "ready" : "setup",
    braveFlag: false,
    actions,
  };
}

/** Windows, Linux, ChromeOS and Android over Web Serial (Bluetooth Classic). */
function serialGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const win = i.os === "windows";
  const android = i.os === "android";
  const pair: MessageKey = win
    ? "guide.winPair"
    : android
      ? "guide.androidPair"
      : "guide.linuxPair";
  const repair: MessageKey = win
    ? "guide.winRepair"
    : android
      ? "guide.androidRepair"
      : "guide.linuxRepair";
  // On a phone the browser needs the very Bluetooth the desktop tip says to switch off.
  const closeApps: MessageKey = android ? "guide.phoneCloseApps" : "guide.stepCloseApps";
  const bleAlt: MessageKey[] = i.bleSupported ? ["guide.bleAlt"] : [];
  const actions: ConnectAction[] = i.bleSupported
    ? ["serial", "ble"]
    : ["serial"];
  const base = { bridge: "hidden", braveFlag: false, actions } as const;

  switch (i.reason) {
    case "picker-dismissed":
      if (i.serialTbOnly) {
        return {
          ...base,
          tone: "hint",
          title: "guide.pickerTitle",
          summary: "guide.tbListSummary",
          steps: [pair, "guide.tbListEmpty", repair, "guide.unknownChip"],
        };
      }
      return {
        ...base,
        tone: "hint",
        title: "guide.pickerTitle",
        summary: win
          ? "guide.winPickerSummary"
          : android
            ? "guide.androidPickerSummary"
            : "guide.linuxPickerSummary",
        steps: [
          pair,
          "guide.pickEntry",
          repair,
          closeApps,
          ...(android ? (["guide.androidOtherChip"] as MessageKey[]) : []),
          ...bleAlt,
        ],
      };
    case "port-open":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.portOpenSummary",
        steps: [
          android ? "guide.androidPortBusy" : "guide.portBusy",
          "guide.stepBudsOut",
          "guide.tryOtherEntry",
          repair,
          ...bleAlt,
        ],
      };
    case "handshake":
      if (i.serialEntry === "spp") {
        return {
          ...base,
          tone: "error",
          title: "connect.couldntConnect",
          summary: "guide.standardEntrySummary",
          steps: [
            "guide.standardEntryTb",
            "guide.stepBudsOut",
            closeApps,
            "guide.unknownChip",
          ],
          actions: ["serial-tb", ...actions],
        };
      }
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.handshakeSummary",
        steps: [
          "guide.stepBudsOut",
          closeApps,
          "guide.handshakeWrongDevice",
          "guide.tryOtherEntry",
          ...bleAlt,
        ],
      };
    case "unsupported":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.unsupportedSummary",
        steps: ["guide.useChromeEdge"],
        actions: i.bleSupported ? ["ble"] : [],
      };
    default:
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.genericSummary",
        steps: ["guide.stepBudsOut", closeApps, repair, ...bleAlt],
      };
  }
}

/** Web Bluetooth (BLE GATT) on any platform except macOS. */
function bleGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const desktop = isDesktop(i.os);
  // Chrome on Android has Web Serial over Bluetooth too; iOS never does.
  const serialWorks = i.serialSupported && i.os !== "ios";
  const serialAlt: MessageKey[] = serialWorks
    ? [desktop ? "guide.serialAlt" : "guide.androidSerialAlt"]
    : [];
  const actions: ConnectAction[] = serialWorks ? ["ble", "serial"] : ["ble"];
  const base = { bridge: "hidden", braveFlag: false, actions } as const;
  const ios = i.os === "ios";
  // On a phone the browser needs the very Bluetooth the desktop tip says to switch off.
  const closeApps: MessageKey = desktop ? "guide.stepCloseApps" : "guide.phoneCloseApps";
  /** Platform preamble: what the phone or tablet needs before the list can fill. */
  const mobilePrep: MessageKey[] =
    i.os === "android"
      ? ["guide.androidPerms", "guide.androidBuds"]
      : ios
        ? [...IOS_CONNECT_PREP, closeApps]
        : [];

  switch (i.reason) {
    case "picker-dismissed":
    case "ble-nothing-found":
      return {
        ...base,
        tone: "hint",
        title: "guide.pickerTitle",
        summary:
          i.reason === "ble-nothing-found"
            ? "guide.iosNothingFoundSummary"
            : "guide.blePickerSummary",
        steps: dedupe([
          ...mobilePrep,
          // iOS already says to pick the named row and to use the open case.
          ...(ios ? [] : (["guide.bleStepName"] as MessageKey[])),
          ...(ios ? [] : (["guide.bleStepPairingMode"] as MessageKey[])),
          "guide.bleStepChipsets",
          ...serialAlt,
        ]),
      };
    case "ble-unavailable":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.bleUnavailableSummary",
        steps: ["guide.btOn", "guide.btPermission", ...serialAlt],
      };
    case "ble-no-service":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.bleNoServiceSummary",
        steps: ["guide.bleStepName", "guide.bleStepChipsets", ...serialAlt],
      };
    case "handshake":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.handshakeSummary",
        steps: [
          // On an iPhone the case is where they connect, so don't send people out of it here.
          ios ? "guide.iosPickName" : i.os === "android" ? "guide.androidBuds" : "guide.stepBudsOut",
          closeApps,
          "guide.bleKeepClose",
          ...serialAlt,
        ],
      };
    case "unsupported":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.unsupportedSummary",
        steps: ios ? ["guide.iosBluefy", ...IOS_CONNECT_PREP] : ["guide.useChromeEdge"],
        actions: serialWorks ? ["serial"] : [],
      };
    default:
      // ble-connect and anything unclassified after a device was picked.
      if (i.os === "android" && serialWorks) {
        // Every Android phone that ever connected in a problem report did so over serial, and
        // none that failed here got further by trying BLE again. So give the serial route only:
        // connected in Android, not the opposite advice (pairing mode, disconnected) for BLE.
        return {
          ...base,
          tone: "error",
          title: "connect.couldntConnect",
          summary: "guide.androidBleConnectSummary",
          steps: [
            "guide.androidPair",
            "guide.pickEntry",
            "guide.androidRepair",
            closeApps,
            "guide.androidOtherChip",
          ],
          actions: ["serial", "ble"],
        };
      }
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary:
          i.reason === "ble-connect"
            ? "guide.bleConnectSummary"
            : "guide.genericSummary",
        steps: ios
          ? [
              // Both routes come from one owner's tests (#60): the open case works again and
              // again, and just taken out they can still be found for a short time.
              "guide.iosCaseFirst",
              "guide.iosPickName",
              "guide.iosTakeOutNext",
              closeApps,
              "guide.bleKeepClose",
              "guide.iosUseComputer",
            ]
          : dedupe([
              i.os === "android" ? "guide.androidBuds" : "guide.stepBudsOut",
              closeApps,
              "guide.bleKeepClose",
              "guide.bleStepPairingMode",
              ...serialAlt,
            ]),
      };
  }
}

/**
 * What to tell the user after a failed (or abandoned) connect attempt:
 * always platform- and transport-specific, never "use another operating system".
 */
export function connectGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  if (i.transport === "demo") {
    return {
      tone: "error",
      title: "connect.couldntConnect",
      summary: "guide.genericSummary",
      steps: [],
      bridge: "hidden",
      braveFlag: false,
      actions: [],
    };
  }
  const guidance = pickGuidance(i);
  // Never offer a button for an API this browser does not have.
  return i.serialSupported
    ? guidance
    : { ...guidance, actions: guidance.actions.filter((a) => a !== "serial" && a !== "serial-tb") };
}

/** The browser never showed a list, so nothing about pairing or picking a device helps. */
function noListGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const ble = i.transport === "webbluetooth";
  return {
    tone: "error",
    title: "guide.noListTitle",
    summary: "guide.noListSummary",
    steps: [
      i.os === "android" ? "guide.noListChromeAndroid" : "guide.noListChrome",
      "guide.noListSettings",
      ...(i.os === "android" ? (["guide.androidPerms"] as MessageKey[]) : []),
    ],
    bridge: "hidden",
    braveFlag: false,
    actions: ble ? ["ble", "serial"] : i.bleSupported ? ["serial", "ble"] : ["serial"],
  };
}

function pickGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  if (i.reason === "ble-disabled") return bluetoothDisabledGuidance(i);
  if (i.os === "macos") return macGuidance(i);
  if (i.reason === "picker-not-shown") return noListGuidance(i);
  if (i.transport === "webbluetooth") return bleGuidance(i);
  // The Bridge only exists on macOS; anything else that reaches here is Web Serial.
  return serialGuidance(i);
}

/**
 * Brave notice shown before the first click: only when Bluetooth is the one way this
 * browser could connect (no Web Serial, e.g. Brave on Android) and the browser says it
 * cannot use Bluetooth right now.
 */
export function shouldShowBraveBluetoothNotice(i: {
  brave: boolean;
  serialSupported: boolean;
  bleSupported: boolean;
  bleAvailability: BluetoothAvailability;
}): boolean {
  if (!i.brave || i.serialSupported) return false;
  return !i.bleSupported || i.bleAvailability === "unavailable";
}

/**
 * The line a problem report carries for a connect failure: what was attempted, how it
 * was classified (that decides which guidance the user saw), and the raw error text
 * when there is one. A dismissed picker has no error text.
 */
export function connectFailureReportText(failure: {
  transport: ConnectTransport | "demo";
  reason: ConnectFailureReason;
  detail: string;
  bleScan?: "filtered" | "all";
  serialEntry?: SerialEntry;
  serialTbOnly?: boolean;
}): string {
  const scan = failure.bleScan ? `, ${failure.bleScan} list` : failure.serialTbOnly ? ", TigerBuilder list" : "";
  const entry = failure.serialEntry ? `, ${failure.serialEntry} entry` : "";
  const tag = `[${failure.transport}: ${failure.reason}${scan}${entry}]`;
  const detail = failure.detail.trim();
  return detail ? `${tag} ${detail}` : tag;
}
