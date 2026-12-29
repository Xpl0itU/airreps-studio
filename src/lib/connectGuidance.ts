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
import type { TextParams } from "../i18n/format";
import { StudioError } from "./say";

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
  /** Major version of Firefox on a computer; absent in every other browser. */
  firefox?: number;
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

/** Firefox on a computer, by its major version. On phones it has neither API Studio needs. */
export function desktopFirefoxVersion(
  nav: NavigatorLike | undefined = currentNavigator(),
): number | null {
  const os = detectHostOs(nav);
  if (os === "ios" || os === "android") return null;
  const m = /\bFirefox\/(\d+)/.exec(nav?.userAgent ?? "");
  return m ? Number(m[1]) : null;
}

/**
 * Firefox has Web Serial since 151, after a prompt to install an add-on. Before 156 its list
 * ignored the Bluetooth service filter Studio relies on, and on Linux it still does
 * (bugzilla.mozilla.org 2036153, checked 2026-12-24). Nobody has connected earbuds with it yet.
 */
export function firefoxCanListEarbuds(version: number, os: HostOs): boolean {
  return version >= 156 && (os === "windows" || os === "macos");
}

export function detectHostEnv(
  nav: NavigatorLike | undefined = currentNavigator(),
): HostEnv {
  const firefox = desktopFirefoxVersion(nav);
  return {
    os: detectHostOs(nav),
    brave: isBraveNavigator(nav),
    ...(firefox === null ? {} : { firefox }),
  };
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
  /** The same, because the earbuds are not connected to this computer or phone right now. */
  | "earbuds-away"
  /** The link opened but no supported chipset answered its handshake. */
  | "handshake"
  /** The link opened and was lost again before the earbuds had been read. */
  | "link-dropped"
  /** The browser has Web Bluetooth switched off for every site (Brave's default). */
  | "ble-disabled"
  /** Bluetooth is off, missing, or the browser may not use it. */
  | "ble-unavailable"
  /** A BLE device was chosen but the GATT connection failed or timed out. */
  | "ble-connect"
  /** iOS (Bluefy): refused at once, after an earlier try on this page ran out of time. */
  | "ble-refused"
  /** The chosen BLE device has neither the Airoha nor the Huilian control service. */
  | "ble-no-service"
  /**
   * iOS (Bluefy): the device list closed with a bare numeric code instead of a
   * `NotFoundError`, i.e. nothing usable was found or picked.
   */
  | "ble-nothing-found"
  /** iOS (Bluefy): the request ended at once, so its device list was never on screen. */
  | "ios-list-never-opened"
  /** Nothing answers on this Mac where the Bridge listens. */
  | "bridge-not-running"
  /** The browser may not reach programs on this Mac, so a running Bridge stays out of reach. */
  | "bridge-blocked"
  /** The Bridge runs but macOS keeps it away from Bluetooth, or Bluetooth is off. */
  | "bridge-no-bluetooth"
  /** The macOS Bridge is running but sees no connected earbuds. */
  | "bridge-no-devices"
  /** The Bridge sees an audio device that is connected, and has no entry Studio knows. */
  | "bridge-no-entry"
  /** The browser has no usable API for this transport. */
  | "unsupported"
  | "unknown";

/**
 * An error that already knows why the connect attempt failed. On screen it reads as `key` in the
 * owner's language. `log` replaces the English message for logs and problem reports, where more
 * detail helps than an owner needs.
 */
export class ConnectError extends StudioError {
  readonly reason: ConnectFailureReason;

  constructor(reason: ConnectFailureReason, key: MessageKey, params?: TextParams, log?: string) {
    super(key, params);
    this.name = "ConnectError";
    this.reason = reason;
    if (log) this.message = log;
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
 * Bluefy on iOS does it too: 38 of 146 lists ended after 3 to 70 ms, the next one after 746 ms.
 * Not used on a Mac, where every route leads to the Bridge.
 */
export function pickerNeverShown(elapsedMs: number, os: HostOs): boolean {
  return os !== "macos" && elapsedMs < PICKER_MIN_MS;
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
/** The summaries after which "nothing was changed on your earbuds" is worth saying. */
export const LEFT_ALONE: ReadonlySet<MessageKey> = new Set<MessageKey>([
  "guide.genericSummary",
  "guide.handshakeSummary",
  "connect2.iosSilentSummary",
  "guide.standardEntrySummary",
  "guide.tbListSummary",
  "guide.noListSummary",
  "guide.macHandshakeSummary",
  "guide.bridgeFailedSummary",
  "guide.winPickerSummary",
  "guide.linuxPickerSummary",
  "guide.androidPickerSummary",
  "guide.androidBleConnectSummary",
  "guide.portOpenSummary",
  "guide.bleConnectSummary",
  "connect2.awaySummary",
  "connect2.droppedSummary",
]);

export const IOS_CONNECT_PREP: readonly MessageKey[] = [
  "guide.iosNoSystemLink",
  "guide.iosCaseFirst",
  "guide.iosPickName",
  "guide.iosTakeOutNext",
  "guide.iosNoBtBrowsers",
];

/**
 * `known` goes back to earbuds the browser already allows, without a list. `serial-tb` reopens the
 * serial list with TigerBuilder control channels only, `ble-all` the Bluetooth LE list without its
 * filter, `ble-same` goes to the device picked last without any list, `bridge-other` tries the next
 * channel of the same earbuds, `other-device` hands Studio's address to a computer or an Android phone.
 */
export type ConnectAction =
  | "serial"
  | "known"
  | "serial-tb"
  | "ble"
  | "ble-all"
  | "ble-same"
  | "bridge"
  | "bridge-other"
  | "reload"
  | "other-device";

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
  transport: ConnectTransport | "demo" | "emulator";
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
  /** Studio went straight back to earbuds that were connected before, without asking which ones. */
  knownEntry?: boolean;
  /** The Bridge listed another channel of the same earbuds that has not been tried yet. */
  bridgeOther?: boolean;
  /** An update was cut off, and an earbud may not start again once it has been in the case. */
  keepOutOfCase?: boolean;
}

export interface ConnectGuidance {
  /** `hint` for a dismissed chooser (nothing failed yet), `error` otherwise. */
  tone: "error" | "hint";
  title: MessageKey;
  /** One or two sentences: what happened and, where known, why. */
  summary: MessageKey;
  /** Ordered next steps for this platform and transport. */
  steps: MessageKey[];
  /** The steps are one instruction in several parts, not alternatives to try one by one. */
  together?: boolean;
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
      together: true,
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
    together: true,
    bridge: "hidden",
    braveFlag: true,
    actions,
  };
}

/** The Bridge itself was the way in, or was meant to be. */
function bridgeGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const outdated = i.bridgeRunning && i.bridgeOutdated === true;
  const base = { tone: "error", bridge: "hidden", braveFlag: false, actions: ["bridge"] } as const;
  switch (i.reason) {
    case "bridge-not-running":
      return {
        ...base,
        tone: "hint",
        // Found since then: people start it in Terminal and come back to this page.
        title: i.bridgeRunning ? "connect2.bridgeFoundTitle" : "connect2.bridgeMissingTitle",
        summary: i.bridgeRunning ? "connect2.bridgeFoundSummary" : "guide.bridgeWhy",
        steps: [],
        bridge: outdated ? "update" : i.bridgeRunning ? "ready" : "setup",
        actions: ["bridge"],
      };
    case "bridge-blocked":
      return {
        ...base,
        title: "connect2.bridgeBlockedTitle",
        summary: "connect2.bridgeBlockedSummary",
        steps: ["connect2.bridgeBlockedStep1", "connect2.bridgeBlockedStep2", "connect2.bridgeBlockedStep3"],
        together: true,
        actions: ["reload", "bridge"],
      };
    case "bridge-no-bluetooth":
      return {
        ...base,
        title: "connect2.bridgeNoBtTitle",
        summary: "connect2.bridgeNoBtSummary",
        steps: ["guide.btOn", "connect2.macBtTerminal", "guide.bridgeRestartStep"],
        together: true,
        actions: ["bridge"],
      };
    case "bridge-no-entry":
      return {
        ...base,
        title: "connect.couldntConnect",
        summary: "connect2.bridgeNoEntry",
        steps: ["guide.bridgeNoDevicesStep", "connect2.macRepair", "guide.bridgeOtherChipStep"],
        actions: ["bridge"],
      };
    case "bridge-no-devices":
      return {
        ...base,
        title: "connect.couldntConnect",
        summary: "guide.bridgeNoDevicesSummary",
        steps: [
          "guide.bridgeNoDevicesStep",
          "guide.stepBudsOut",
          "guide.stepCloseApps",
          // An old Bridge lists nothing when macOS keeps Bluetooth from Terminal, without saying so.
          "connect2.macBtTerminal",
          "guide.bridgeOtherChipStep",
        ],
        bridge: outdated ? "update" : "hidden",
        actions: ["bridge"],
      };
    default:
      return {
        ...base,
        title: "connect.couldntConnect",
        summary: "guide.bridgeFailedSummary",
        steps: [
          i.bridgeOther ? "connect2.bridgeOtherChannel" : "guide.stepBudsOut",
          ...(i.bridgeOther ? (["guide.stepBudsOut"] as MessageKey[]) : []),
          "guide.stepCloseApps",
          ...(i.bridgeOther ? [] : (["guide.tryOtherEntry"] as MessageKey[])),
          // Running the same old Bridge again would not help.
          ...(outdated ? [] : (["guide.bridgeRestartStep"] as MessageKey[])),
        ],
        bridge: outdated ? "update" : "hidden",
        actions: i.bridgeOther ? ["bridge-other", "bridge"] : ["bridge"],
      };
  }
}

/** macOS: every browser-side failure leads to the Bridge. */
function macGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  if (i.transport === "bridge") return bridgeGuidance(i);
  const outdated = i.bridgeRunning && i.bridgeOutdated === true;

  const dismissed = i.reason === "picker-dismissed";
  const viaBle = i.transport === "webbluetooth";
  const summary: MessageKey = viaBle
    ? "guide.macBleSummary"
    : dismissed
      ? "guide.macPickerSummary"
      : i.reason === "port-open" || i.reason === "earbuds-away"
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

/** Pairing in the system's own Bluetooth settings: connecting there, and starting over there. */
function pairingSteps(os: HostOs): { pair: MessageKey; repair: MessageKey } {
  if (os === "windows") return { pair: "guide.winPair", repair: "guide.winRepair" };
  if (os === "android") return { pair: "guide.androidPair", repair: "guide.androidRepair" };
  return { pair: "guide.linuxPair", repair: "guide.linuxRepair" };
}

/**
 * The entry is allowed, and the earbuds are somewhere else. The usual start of a later visit,
 * because in the meantime they went back to the phone.
 */
function awayGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const { pair, repair } = pairingSteps(i.os);
  const mac = i.os === "macos";
  return {
    tone: "hint",
    title: "connect2.awayTitle",
    summary: "connect2.awaySummary",
    steps: [
      mac ? "guide.bridgeNoDevicesStep" : pair,
      "connect2.droppedOtherDevice",
      i.os === "android" ? "guide.androidPortBusy" : "guide.portBusy",
      ...(mac ? [] : [repair]),
    ],
    bridge: "hidden",
    braveFlag: false,
    actions: i.transport === "bridge" ? ["bridge"] : mac ? ["serial", "bridge"] : ["serial"],
  };
}

/**
 * Windows, Linux, ChromeOS and Android over Web Serial (Bluetooth Classic).
 *
 * `guide.winOthers`: Chromium on Windows reads the stored services of every Bluetooth device Windows
 * remembers, and lists none of them when that fails for one (`DiscoverServices` in its
 * bluetooth_task_manager_win.cc, read 2026-12-27, #104). It looks again twice a second, so nothing
 * has to be restarted. Not yet confirmed on a real PC.
 *
 * `guide.androidRestart`: Chrome on Android lists the devices once and later looks at one again only
 * when it pairs or connects (`BluetoothSerialDeviceEnumerator`, read 2026-12-28, #69). A new pair has
 * no services yet at that moment, so it stays out until it connects once more or Chrome starts again.
 * Not yet confirmed on a phone.
 */
function serialGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const win = i.os === "windows";
  const android = i.os === "android";
  const { pair, repair } = pairingSteps(i.os);
  // On a phone the browser needs the very Bluetooth the desktop tip says to switch off.
  const closeApps: MessageKey = android ? "guide.phoneCloseApps" : "guide.stepCloseApps";
  const others: MessageKey[] = win ? ["guide.winOthers"] : android ? ["guide.androidRestart"] : [];
  // No Bluetooth LE here: outside the Mac it has not connected a single pair in the reports.
  const actions: ConnectAction[] = ["serial"];
  const base = { bridge: "hidden", braveFlag: false, actions } as const;

  switch (i.reason) {
    case "picker-dismissed":
      if (i.serialTbOnly) {
        return {
          ...base,
          tone: "hint",
          title: "guide.pickerTitle",
          summary: "guide.tbListSummary",
          steps: [pair, "guide.tbListEmpty", repair, ...others, "guide.unknownChip"],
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
          ...others,
          closeApps,
          ...(android ? (["guide.androidOtherChip"] as MessageKey[]) : []),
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
        ],
      };
    case "unsupported":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.unsupportedSummary",
        steps: ["guide.useChromeEdge"],
        together: true,
        actions: i.bleSupported ? ["ble"] : [],
      };
    default:
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.genericSummary",
        steps: ["guide.stepBudsOut", closeApps, repair],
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
  // Where the serial list exists it is the way that works, so it comes first.
  const actions: ConnectAction[] = serialWorks ? ["serial", "ble"] : ["ble"];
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
          ...serialAlt,
          ...mobilePrep,
          // iOS already says to pick the named row and to use the open case.
          ...(ios ? [] : (["guide.bleStepName"] as MessageKey[])),
          ...(ios ? [] : (["guide.bleStepPairingMode"] as MessageKey[])),
          "guide.bleStepChipsets",
        ]),
      };
    case "ios-list-never-opened":
      return {
        ...base,
        tone: "error",
        title: "connect2.iosNoListTitle",
        summary: "connect2.iosNoListSummary",
        steps: ["connect2.iosReload", "connect2.iosAllowBluefy", "connect2.iosRestartBluefy", "guide.iosUseComputer"],
        actions: ["reload", "ble"],
      };
    case "ble-refused":
      return {
        ...base,
        tone: "error",
        title: "connect2.iosRefusedTitle",
        summary: "connect2.iosRefusedSummary",
        steps: ["connect2.iosReload", "guide.iosCaseFirst", "connect2.iosRestartBluefy", "guide.iosUseComputer"],
        actions: ["reload", "ble"],
      };
    case "ble-unavailable":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.bleUnavailableSummary",
        steps: ["guide.btOn", "guide.btPermission", ...serialAlt],
        together: true,
      };
    case "ble-no-service":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        // Bluefy can't say whether the device has no such connection or did not answer in time.
        summary: ios ? "connect2.iosNoServiceSummary" : "guide.bleNoServiceSummary",
        steps: ios
          ? ["guide.iosPickName", "guide.iosCaseFirst", "guide.iosUseComputer", "guide.bleStepChipsets"]
          : [...serialAlt, "guide.bleStepName", "guide.bleStepChipsets"],
      };
    case "handshake":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        // Both silent iPhone reports came from HR earbuds (AR-M6NVJF, AR-NCQD7E), none from others.
        summary: ios ? "connect2.iosSilentSummary" : "guide.handshakeSummary",
        steps: [
          ...serialAlt,
          // On an iPhone the case is where they connect, so don't send people out of it here.
          ...(ios
            ? (["guide.iosHrComputer", "guide.iosPickName"] as MessageKey[])
            : i.os === "android"
              ? (["guide.androidBuds"] as MessageKey[])
              : (["guide.stepBudsOut"] as MessageKey[])),
          closeApps,
          "guide.bleKeepClose",
        ],
      };
    case "unsupported":
      return {
        ...base,
        tone: "error",
        title: "connect.couldntConnect",
        summary: "guide.unsupportedSummary",
        steps: ios ? ["guide.iosBluefy", ...IOS_CONNECT_PREP] : ["guide.useChromeEdge"],
        together: true,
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
              ...serialAlt,
              i.os === "android" ? "guide.androidBuds" : "guide.stepBudsOut",
              closeApps,
              "guide.bleKeepClose",
              "guide.bleStepPairingMode",
            ]),
        // Opening Bluefy's list anew is the hard part, so go back to the same device first.
        ...(ios ? { actions: ["ble-same", "ble"] as ConnectAction[] } : {}),
      };
  }
}

/** Steps that lead into the case. */
const NEEDS_CASE: readonly MessageKey[] = [
  "connect2.droppedCharge",
  "guide.bleStepPairingMode",
  "guide.iosCaseFirst",
];

/**
 * What to tell the user after a failed (or abandoned) connect attempt:
 * always platform- and transport-specific, never "use another operating system".
 */
export function connectGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  if (i.transport === "demo" || i.transport === "emulator") {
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
  const picked = pickGuidance(i);
  const guidance = i.keepOutOfCase
    ? {
        ...picked,
        steps: picked.steps
          .filter((k) => !NEEDS_CASE.includes(k))
          .map((k) => (k === "guide.macBleAlt" ? "guide.macBleAltNoCase" : k)),
      }
    : picked;
  // Never offer a button for an API this browser does not have.
  if (!i.serialSupported) {
    return { ...guidance, actions: guidance.actions.filter((a) => a !== "serial" && a !== "serial-tb") };
  }
  if (!i.knownEntry) return guidance;
  // A serial entry is right when it is only busy or out of reach, so the list is the second choice.
  // Over the Bridge, "once more" must not end at whoever else is connected to this Mac.
  const sameAgain =
    i.transport === "bridge"
      ? guidance.actions.includes("bridge")
      : guidance.actions.includes("serial") && ["earbuds-away", "port-open", "link-dropped"].includes(i.reason);
  return sameAgain ? { ...guidance, actions: ["known", ...guidance.actions] } : guidance;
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
    together: true,
    bridge: "hidden",
    braveFlag: false,
    actions: ble ? ["ble", "serial"] : ["serial"],
  };
}

/** The link opened and went away again. The entry and the chip are not in question. */
function droppedGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  const phone = !isDesktop(i.os);
  // Outside the Mac, Bluetooth LE is only the detour around the serial list.
  const serialToo = i.transport === "webbluetooth" && i.serialSupported && i.os !== "macos" && i.os !== "ios";
  const again: ConnectAction =
    i.transport === "bridge" && i.os === "macos"
      ? "bridge"
      : i.transport === "webbluetooth"
        ? i.os === "ios"
          ? "ble-same"
          : "ble"
        : "serial";
  return {
    tone: "error",
    title: "connect2.droppedTitle",
    summary: "connect2.droppedSummary",
    steps: [
      ...(serialToo ? ([phone ? "guide.androidSerialAlt" : "guide.serialAlt"] as MessageKey[]) : []),
      i.os === "ios" ? "guide.iosCaseFirst" : "connect2.droppedAwake",
      phone ? "guide.phoneCloseApps" : "guide.stepCloseApps",
      "connect2.droppedOtherDevice",
      "connect2.droppedCharge",
      ...(again === "serial" && i.os === "macos" ? (["guide.bridgeWhy"] as MessageKey[]) : []),
    ],
    bridge: "hidden",
    braveFlag: false,
    actions: again === "serial" && i.os === "macos" ? ["serial", "bridge"] : serialToo ? ["serial", again] : [again],
  };
}

function pickGuidance(i: ConnectGuidanceInput): ConnectGuidance {
  if (i.reason === "ble-disabled") return bluetoothDisabledGuidance(i);
  if (i.reason === "link-dropped") return droppedGuidance(i);
  // A Mac whose browser never connected is better off with the Bridge, wherever the earbuds are.
  // The Bridge itself knows that they are paired and somewhere else.
  if (i.reason === "earbuds-away" && (i.os !== "macos" || i.knownEntry || i.transport === "bridge")) return awayGuidance(i);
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
  transport: ConnectTransport | "demo" | "emulator";
  reason: ConnectFailureReason;
  detail: string;
  bleScan?: "filtered" | "all";
  serialEntry?: SerialEntry;
  serialTbOnly?: boolean;
  knownEntry?: boolean;
}): string {
  const scan = failure.bleScan ? `, ${failure.bleScan} list` : failure.serialTbOnly ? ", TigerBuilder list" : "";
  const entry = failure.serialEntry ? `, ${failure.serialEntry} entry` : failure.knownEntry ? ", known entry" : "";
  const tag = `[${failure.transport}: ${failure.reason}${scan}${entry}]`;
  const detail = failure.detail.trim();
  return detail ? `${tag} ${detail}` : tag;
}
