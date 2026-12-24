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
import type { HostOs } from "../lib/connectGuidance";
import type { TabId } from "../navigation";
import type { ReportCategory, ReportDiagnostics } from "./schema";

export interface ProblemFacts {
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
  goTo?: { tab: TabId; label: MessageKey };
  /** The public issue where this is being worked on. */
  issue?: number;
  matches: (facts: ProblemFacts) => boolean;
}

/** They want to connect, and nothing is connected. */
function cannotConnect({ category, diagnostics }: ProblemFacts): boolean {
  return category === "connect" && diagnostics.connection.state === "disconnected";
}

/** The last attempt went over this route and ended in one of these ways. */
function lastTryWas({ diagnostics }: ProblemFacts, transport: string, reasons: readonly string[]): boolean {
  const failure = diagnostics.connection.failure;
  return failure?.transport === transport && reasons.includes(failure.reason);
}

/** Real earbuds are connected. Demo earbuds have no problems. */
function connectedDevice({ diagnostics }: ProblemFacts) {
  const { state, demo } = diagnostics.connection;
  return state === "connected" && !demo ? diagnostics.device : null;
}

function otherEarbudMissing(facts: ProblemFacts): boolean {
  const device = connectedDevice(facts);
  if (!device || device.flags.singleUnit !== false) return false;
  const { partnerLinked, leftConnected, rightConnected, twsConnected } = device.flags;
  return [partnerLinked, leftConnected, rightConnected, twsConnected].includes(false);
}

const NOT_MAC_OR_IPHONE: readonly HostOs[] = ["windows", "linux", "chromeos", "android"];

const TO_CONNECT = { tab: "home", label: "reports2.goTo.connect" } as const;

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
    id: "iphone-connection",
    title: "reports2.known.iphoneConnection.title",
    body: "reports2.known.iphoneConnection.body",
    steps: ["reports2.known.iphoneConnection.caseFirst", "reports2.known.useComputer"],
    issue: 60,
    matches: (f) =>
      cannotConnect(f) && f.os === "ios" && lastTryWas(f, "webbluetooth", ["ble-connect", "ble-nothing-found"]),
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
      f.diagnostics.connection.failure?.reason === "picker-not-shown",
  },
  {
    id: "bridge-outdated",
    title: "reports2.known.oldBridge.title",
    body: "reports2.known.oldBridge.body",
    steps: ["reports2.known.oldBridge.step"],
    goTo: TO_CONNECT,
    matches: (f) => {
      const { bridge, failure } = f.diagnostics.connection;
      return cannotConnect(f) && f.os === "macos" && !!bridge && !!failure && isBridgeOutdated(bridge.version);
    },
  },
  {
    id: "bridge-finds-nothing",
    title: "reports2.known.bridgeEmpty.title",
    body: "reports2.known.bridgeEmpty.body",
    steps: ["reports2.known.bridgeEmpty.settings", "reports2.known.otherChip"],
    goTo: TO_CONNECT,
    matches: (f) => cannotConnect(f) && lastTryWas(f, "bridge", ["bridge-no-devices"]),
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
      (lastTryWas(f, "webserial", ["picker-dismissed", "port-open", "handshake"]) ||
        lastTryWas(f, "webbluetooth", ["picker-dismissed", "ble-connect", "ble-no-service"])),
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
      lastTryWas(f, "webserial", ["handshake"]) &&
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
      lastTryWas(f, "webbluetooth", ["picker-dismissed", "ble-connect", "ble-no-service"]),
  },
  {
    id: "not-in-list",
    title: "reports2.known.notInList.title",
    body: "reports2.known.notInList.body",
    steps: ["reports2.known.pairFirst", "reports2.known.notInList.otherPhone", "reports2.known.otherChip"],
    goTo: TO_CONNECT,
    matches: (f) =>
      cannotConnect(f) && NOT_MAC_OR_IPHONE.includes(f.os) && lastTryWas(f, "webserial", ["picker-dismissed"]),
  },
  {
    id: "one-earbud",
    title: "reports2.known.oneEarbud.title",
    body: "reports2.known.oneEarbud.body",
    steps: ["reports2.known.oneEarbud.takeOut", "reports2.known.oneEarbud.case", "reports2.known.oneEarbud.lost"],
    matches: (f) => ["connect", "firmware", "sound"].includes(f.category) && otherEarbudMissing(f),
  },
  {
    id: "iphone-refuses",
    title: "reports2.known.refused.title",
    body: "reports2.known.refused.body",
    steps: ["reports2.known.refused.firmware"],
    goTo: { tab: "firmware", label: "reports2.goTo.firmware" },
    issue: 36,
    matches: (f) => {
      const device = connectedDevice(f);
      return f.category === "connect" && (device?.flags.airpodsMax === true || device?.family === "hr");
    },
  },
  {
    id: "apple-mode-off",
    title: "reports2.known.appleMode.title",
    body: "reports2.known.appleMode.body",
    steps: ["reports2.known.appleMode.check"],
    goTo: { tab: "identity", label: "reports2.goTo.device" },
    matches: (f) =>
      ["connect", "settings", "other"].includes(f.category) &&
      (connectedDevice(f)?.flags.appleModeOff === true || f.diagnostics.identityCheck?.verdict === "mode-off"),
  },
  {
    id: "update-on-iphone",
    title: "reports2.known.iphoneUpdate.title",
    body: "reports2.known.iphoneUpdate.body",
    steps: ["reports2.known.useComputer"],
    matches: (f) => f.category === "firmware" && f.os === "ios",
  },
];

/** The answer to show before the form, or null. Never during an update: the earbuds are half written. */
export function findKnownProblem(facts: ProblemFacts): KnownProblem | null {
  if (facts.diagnostics.connection.firmwareUpdateInProgress) return null;
  return KNOWN_PROBLEMS.find((p) => p.matches(facts)) ?? null;
}
