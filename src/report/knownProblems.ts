/**
 * Problems we already have an answer for. The report form shows the answer before it asks for a
 * report, because nearly half of the reports were about a problem with a known cause.
 *
 * A rule may only use facts Studio has recorded: the system, the browser's abilities, how the last
 * connect attempt ended, what the earbuds reported. It never reads what the owner typed, and when
 * a fact is missing it stays silent. A wrong answer costs more than none.
 */

import type { MessageKey } from "../i18n";
import { isBridgeOutdated } from "../lib/bridge";
import type { ConnectFailureReason, ConnectTransport, HostOs } from "../lib/connectGuidance";
import type { Place } from "../navigation";
import type { ReportCategory, ReportDiagnostics } from "./schema";

export interface ProblemFacts {
  /** The button that opened the form, see `ReportOpenRequest`. */
  source: string;
  os: HostOs;
  /** What the owner says it is about. */
  category: ReportCategory;
  diagnostics: ReportDiagnostics;
}

export interface KnownProblem {
  /** Goes into the report when the answer did not help. */
  id: string;
  title: MessageKey;
  /** What is going on, and why. */
  body: MessageKey;
  /** What to do, most promising first. */
  steps: readonly MessageKey[];
  /** The page in Studio where the answer continues. */
  goTo?: Place & { label: MessageKey };
  /** The public issue where this is being worked on. */
  issue?: number;
  matches: (facts: ProblemFacts) => boolean;
}

/** They want to connect, and nothing is connected. */
function cannotConnect({ category, diagnostics }: ProblemFacts): boolean {
  return category === "connect" && diagnostics.connection.state === "disconnected";
}

/** The last attempt ended in one of these ways, and went over this route if one is given. */
function lastTryWas(
  { diagnostics }: ProblemFacts,
  reasons: readonly ConnectFailureReason[],
  route?: ConnectTransport,
): boolean {
  const { failure } = diagnostics.connection;
  if (!failure || (route && failure.transport !== route)) return false;
  return (reasons as readonly string[]).includes(failure.reason);
}

/** Real earbuds are connected. Demo earbuds have no problems. */
function connectedDevice({ diagnostics }: ProblemFacts) {
  const { state, demo } = diagnostics.connection;
  return state === "connected" && !demo ? diagnostics.device : null;
}

/** One earbud answers and the other one does not. An unanswered question is no proof of that. */
function otherEarbudMissing(facts: ProblemFacts): boolean {
  const device = connectedDevice(facts);
  if (!device || device.flags.singleUnit !== false) return false;
  const { partnerLinked, leftConnected, rightConnected, twsConnected } = device.flags;
  const { left, right, chargingLeft, chargingRight } = device.battery;
  // Bluetrum
  if (twsConnected === false) return true;
  // Huilian and HR read both sides from the battery reply. No side at all means there was no reply.
  if (leftConnected !== rightConnected) return true;
  // TigerBuilder earbuds are asked for their partner once, and a slow answer looks like none, so
  // the battery has to say it as well: one side without a level, or one side in the case.
  const levels = [left, right].filter((level) => typeof level === "number").length;
  return partnerLinked === false && (levels === 1 || (levels === 2 && Boolean(chargingLeft || chargingRight)));
}

const NOT_MAC_OR_IPHONE: readonly HostOs[] = ["windows", "linux", "chromeos", "android"];

const TO_CONNECT = { tab: "home", section: null, label: "reports2.goTo.connect" } as const;

/** Connected to Studio, so it is the iPhone that turns them away. Help knows what there is for this version. */
const IPHONE_REFUSES = {
  title: "reports2.known.refused.title",
  body: "reports2.known.refused.body",
  steps: ["reports2.known.refused.lookUp"],
  goTo: { tab: "help", section: "iphone", label: "help.hint.open" },
} as const;

/** The first rule that matches wins, so a sure cause stands before a likely one. */
export const KNOWN_PROBLEMS: readonly KnownProblem[] = [
  {
    id: "iphone-browser",
    title: "reports2.known.iphoneBrowser.title",
    body: "reports2.known.iphoneBrowser.body",
    steps: ["reports2.known.useComputer", "reports2.known.iphoneBrowser.bluefy"],
    matches: (f) => cannotConnect(f) && f.os === "ios" && !f.diagnostics.platform.webBluetooth,
  },
  {
    id: "bluetooth-off",
    title: "reports2.known.bluetoothOff.title",
    body: "reports2.known.bluetoothOff.body",
    steps: ["guide.btOn", "reports2.known.bluetoothOff.allow"],
    matches: (f) => cannotConnect(f) && lastTryWas(f, ["ble-unavailable"]),
  },
  {
    id: "browser-bluetooth-off",
    title: "reports2.known.browserOff.title",
    body: "reports2.known.browserOff.body",
    steps: ["reports2.known.browserOff.turnOn", "reports2.known.browserOff.other"],
    goTo: TO_CONNECT,
    matches: (f) => cannotConnect(f) && lastTryWas(f, ["ble-disabled"]),
  },
  {
    id: "iphone-connection",
    title: "reports2.known.iphoneConnection.title",
    body: "reports2.known.iphoneConnection.body",
    steps: ["reports2.known.iphoneConnection.caseFirst", "reports2.known.useComputer"],
    issue: 60,
    matches: (f) =>
      cannotConnect(f) && f.os === "ios" && lastTryWas(f, ["ble-connect", "ble-nothing-found"], "webbluetooth"),
  },
  {
    id: "iphone-silent",
    title: "reports2.known.silent.title",
    body: "connect2.iosSilentSummary",
    steps: ["guide.iosHrComputer", "reports2.known.useComputer"],
    issue: 60,
    matches: (f) => cannotConnect(f) && f.os === "ios" && lastTryWas(f, ["handshake"], "webbluetooth"),
  },
  {
    id: "browser-without-bluetooth",
    title: "reports2.known.browser.title",
    body: "reports2.known.browser.body",
    steps: ["reports2.known.useComputer"],
    matches: (f) => {
      const { secureContext, webSerial, webBluetooth } = f.diagnostics.platform;
      // The Bridge works in every browser.
      const viaBridge = f.diagnostics.connection.bridge !== null;
      return cannotConnect(f) && f.os !== "ios" && secureContext && !webSerial && !webBluetooth && !viaBridge;
    },
  },
  {
    id: "list-never-shown",
    title: "reports2.known.noList.title",
    body: "reports2.known.noList.body",
    steps: ["reports2.known.noList.chrome", "reports2.known.noList.permission"],
    matches: (f) =>
      cannotConnect(f) &&
      // The advice is another browser, which helps neither on an iPhone nor on a Mac.
      NOT_MAC_OR_IPHONE.includes(f.os) &&
      lastTryWas(f, ["picker-not-shown"]),
  },
  {
    id: "bridge-outdated",
    title: "reports2.known.oldBridge.title",
    body: "reports2.known.oldBridge.body",
    steps: ["reports2.known.oldBridge.step"],
    goTo: TO_CONNECT,
    matches: (f) => {
      const { bridge, failure } = f.diagnostics.connection;
      return cannotConnect(f) && f.os === "macos" && !!bridge && !!failure && isBridgeOutdated(bridge.version, failure.reason);
    },
  },
  {
    id: "bridge-finds-nothing",
    title: "reports2.known.bridgeEmpty.title",
    body: "reports2.known.bridgeEmpty.body",
    steps: ["guide.bridgeNoDevicesStep", "reports2.known.otherChip"],
    goTo: TO_CONNECT,
    issue: 128,
    matches: (f) => cannotConnect(f) && lastTryWas(f, ["bridge-no-devices", "bridge-no-entry"], "bridge"),
  },
  {
    // The Bridge may list other earbuds at the same time.
    id: "bridge-earbuds-away",
    title: "connect2.awayTitle",
    body: "connect2.awaySummary",
    steps: ["guide.bridgeNoDevicesStep", "connect2.droppedOtherDevice"],
    goTo: TO_CONNECT,
    matches: (f) => cannotConnect(f) && lastTryWas(f, ["earbuds-away"], "bridge"),
  },
  {
    id: "bridge-silent",
    title: "reports2.known.silent.title",
    body: "reports2.known.bridgeSilent.body",
    steps: ["reports2.known.bridgeSilent.takeOut", "reports2.known.silent.otherEntry", "reports2.known.otherChip"],
    goTo: TO_CONNECT,
    matches: (f) => cannotConnect(f) && lastTryWas(f, ["handshake"], "bridge"),
  },
  {
    id: "mac-needs-bridge",
    title: "reports2.known.mac.title",
    body: "reports2.known.mac.body",
    steps: ["reports2.known.mac.step"],
    goTo: TO_CONNECT,
    matches: (f) =>
      cannotConnect(f) &&
      f.os === "macos" &&
      (lastTryWas(f, ["picker-dismissed", "port-open", "handshake"], "webserial") ||
        lastTryWas(f, ["picker-dismissed", "ble-connect", "ble-no-service"], "webbluetooth")),
  },
  {
    id: "standard-entry-silent",
    title: "reports2.known.silent.title",
    body: "reports2.known.silent.body",
    steps: ["reports2.known.silent.otherEntry", "reports2.known.otherChip"],
    goTo: TO_CONNECT,
    issue: 73,
    matches: (f) =>
      cannotConnect(f) &&
      lastTryWas(f, ["handshake"], "webserial") &&
      f.diagnostics.connection.failure?.entry === "spp",
  },
  {
    id: "bluetooth-le-off-mac",
    title: "reports2.known.le.title",
    body: "reports2.known.le.body",
    steps: ["reports2.known.pairFirst", "reports2.known.le.connect"],
    goTo: TO_CONNECT,
    matches: (f) =>
      cannotConnect(f) &&
      NOT_MAC_OR_IPHONE.includes(f.os) &&
      f.diagnostics.platform.webSerial &&
      lastTryWas(f, ["picker-dismissed", "ble-connect", "ble-no-service"], "webbluetooth"),
  },
  {
    id: "not-in-list-windows",
    title: "reports2.known.notInList.title",
    body: "reports2.known.notInList.body",
    steps: ["reports2.known.pairFirst", "guide.winOthers", "reports2.known.otherChip"],
    goTo: TO_CONNECT,
    issue: 104,
    matches: (f) => cannotConnect(f) && f.os === "windows" && lastTryWas(f, ["picker-dismissed"], "webserial"),
  },
  {
    id: "not-in-list",
    title: "reports2.known.notInList.title",
    body: "reports2.known.notInList.body",
    steps: ["reports2.known.pairFirst", "reports2.known.notInList.otherPhone", "reports2.known.otherChip"],
    goTo: TO_CONNECT,
    matches: (f) =>
      cannotConnect(f) && NOT_MAC_OR_IPHONE.includes(f.os) && lastTryWas(f, ["picker-dismissed"], "webserial"),
  },
  {
    id: "one-earbud",
    title: "reports2.known.oneEarbud.title",
    body: "reports2.known.oneEarbud.body",
    steps: ["reports2.known.oneEarbud.takeOut", "reports2.known.oneEarbud.case", "reports2.known.oneEarbud.lost"],
    matches: (f) => ["connect", "firmware", "sound"].includes(f.category) && otherEarbudMissing(f),
  },
  {
    ...IPHONE_REFUSES,
    id: "iphone-refuses",
    issue: 36,
    matches: (f) => {
      const device = connectedDevice(f);
      return f.category === "connect" && (device?.flags.airpodsMax === true || device?.family === "hr");
    },
  },
  {
    ...IPHONE_REFUSES,
    id: "iphone-refuses-earbuds",
    issue: 78,
    matches: (f) =>
      f.category === "connect" &&
      Object.values(connectedDevice(f)?.firmware ?? {}).some((version) => /^V?130\.6\.52\./.test(version ?? "")),
  },
  {
    id: "apple-mode-off",
    title: "reports2.known.appleMode.title",
    body: "reports2.known.appleMode.body",
    steps: ["reports2.known.appleMode.check"],
    goTo: { tab: "identity", section: "iphone", label: "reports2.goTo.device" },
    matches: (f) =>
      ["connect", "settings", "other"].includes(f.category) &&
      (connectedDevice(f)?.flags.appleModeOff === true || f.diagnostics.identityCheck?.verdict === "mode-off"),
  },
  {
    id: "update-on-iphone",
    title: "reports2.known.iphoneUpdate.title",
    body: "reports2.known.iphoneUpdate.body",
    steps: ["reports2.known.useComputer"],
    // From anywhere else it may well be about an update that is already done.
    matches: (f) => f.category === "firmware" && f.os === "ios" && f.diagnostics.app.tab === "firmware",
  },
];

/**
 * The buttons people press on their own. Every other one stands next to an explanation they have
 * just read, or asks for a report we want.
 */
const UNPROMPTED = ["header", "footer", "link", "help"];

/** The answer to show before the form, or null. Never during an update: the earbuds are half written. */
export function findKnownProblem(facts: ProblemFacts): KnownProblem | null {
  if (!UNPROMPTED.includes(facts.source)) return null;
  if (facts.diagnostics.connection.firmwareUpdateInProgress) return null;
  return KNOWN_PROBLEMS.find((p) => p.matches(facts)) ?? null;
}
