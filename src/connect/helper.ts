/**
 * The step-by-step help. `connectGuidance()` knows what can help after a failure; this picks the
 * one thing to do now, from what failed, what was tried and what the owner said.
 */
import type { MessageKey } from "../i18n";
import type { ConnectAction, ConnectFailureReason, ConnectGuidance, ConnectTransport, HostOs } from "../lib/connectGuidance";
import type { Journal } from "./journal";
import { likelyUnsupported } from "./verdict";

export type HelperCard =
  /** Were the earbuds in the list? The answer decides between pairing and picking. */
  | { kind: "ask" }
  /** Start, use or replace the macOS Bridge. */
  | { kind: "bridge"; mode: "setup" | "ready" | "update" }
  /** Several parts of one instruction. */
  | { kind: "list"; steps: MessageKey[]; action: ConnectAction | null }
  /** `previous`: the step or card before this one, to go back to. */
  | { kind: "step"; step: MessageKey; number: number; of: number; action: ConnectAction; previous: MessageKey | null }
  | { kind: "unlikely"; signs: MessageKey[] }
  /** Nothing left to try here. */
  | { kind: "end" };

export interface HelperInput {
  guidance: ConnectGuidance;
  transport: ConnectTransport;
  reason: ConnectFailureReason;
  os: HostOs;
  /** The Bluetooth LE list held only what looks like earbuds. */
  filtered: boolean;
  journal: Journal;
}

/** Steps about picking the right row, which only help when the earbuds were listed. */
const PICKING: readonly MessageKey[] = ["guide.pickEntry", "guide.bleStepName", "guide.iosPickName"];

/** Steps that lead to one particular way in, whatever was tried before. */
const STEP_ACTION: Partial<Record<MessageKey, ConnectAction>> = {
  "guide.winPair": "serial",
  "guide.winRepair": "serial",
  "guide.winOthers": "serial",
  "guide.linuxPair": "serial",
  "guide.linuxRepair": "serial",
  "guide.androidPair": "serial",
  "guide.androidRepair": "serial",
  "guide.androidRestart": "serial",
  "guide.pickEntry": "serial",
  "guide.standardEntryTb": "serial-tb",
  "guide.tbListEmpty": "serial",
  "guide.androidSerialAlt": "serial",
  "guide.serialAlt": "serial",
  "guide.iosUseComputer": "other-device",
  "guide.iosHrComputer": "other-device",
  "guide.iosPickName": "ble",
  "connect2.bridgeOtherChannel": "bridge-other",
  "connect2.iosReload": "reload",
  "connect.filteredMissed": "ble-all",
  "guide.macBleAlt": "ble",
};

/** Conclusions, not something to do. They are what the end of the steps says. */
export const CONCLUSIONS: readonly MessageKey[] = [
  "guide.unknownChip",
  "guide.androidOtherChip",
  "guide.bridgeOtherChipStep",
  "guide.bleStepChipsets",
  "guide.iosNoSystemLink",
  "guide.iosNoBtBrowsers",
  "guide.bridgeWhy",
];

/** The full list after a filtered one. */
const WIDEN: MessageKey = "connect.filteredMissed";
/** Marks for the two cards that are not a step of `connectGuidance()`. */
export const BRIDGE_STEP: MessageKey = "connect.bridgeTitle";
export const VERDICT_SEEN: MessageKey = "connect2.unlikelyTitle";

/** After these a list is needed, also for earbuds Studio can go straight back to. */
const NEEDS_LIST: readonly MessageKey[] = [
  "guide.pickEntry",
  "guide.tryOtherEntry",
  "guide.winRepair",
  "guide.winOthers",
  "guide.linuxRepair",
  "guide.androidRepair",
  "guide.androidRestart",
];

/** The way that failed, once more. */
function again(transport: ConnectTransport, actions: ConnectAction[]): ConnectAction {
  if (transport === "bridge") return "bridge";
  if (transport === "webserial") return "serial";
  return actions.includes("ble-same") ? "ble-same" : "ble";
}

/** What the button of a step does: its own way in, or the last try once more. */
function actionFor(step: MessageKey, transport: ConnectTransport, actions: ConnectAction[]): ConnectAction {
  const action = STEP_ACTION[step] ?? again(transport, actions);
  const onceMore = action === "serial" || action === "bridge";
  return onceMore && actions.includes("known") && !NEEDS_LIST.includes(step) ? "known" : action;
}

/** Steps that end this page, so that their own button may never be pressed. */
export const CLOSES_PAGE: readonly MessageKey[] = ["guide.androidRestart", "connect2.iosRestartBluefy"];

export function listWasOpen(reason: ConnectFailureReason): boolean {
  return reason === "picker-dismissed" || reason === "ble-nothing-found";
}

export function helperCard({ guidance, transport, reason, os, filtered, journal }: HelperInput): HelperCard {
  const { tried } = journal;
  const listed = journal.listed[transport];
  // A list of nothing but TigerBuilder entries: "not in it" is what it is for, so don't ask.
  const tbList = guidance.summary === "guide.tbListSummary";

  // While the Bridge is not running there is nothing else to do about it, so no way past this card.
  if (guidance.bridge !== "hidden" && (reason === "bridge-not-running" || !tried.includes(BRIDGE_STEP))) {
    return { kind: "bridge", mode: guidance.bridge };
  }
  if (guidance.together) return { kind: "list", steps: guidance.steps, action: guidance.actions[0] ?? null };
  const widen = filtered && (listWasOpen(reason) || reason === "ble-no-service") && !tried.includes(WIDEN);
  if (listWasOpen(reason) && listed === undefined && !tbList && !widen && guidance.bridge === "hidden") {
    return { kind: "ask" };
  }

  const signs = likelyUnsupported(journal, os === "macos");
  if (signs && !tried.includes(VERDICT_SEEN)) return { kind: "unlikely", signs };

  const path = guidance.steps.filter(
    (k) => !CONCLUSIONS.includes(k) && !(listWasOpen(reason) && listed === false && PICKING.includes(k)),
  );
  // They were in the list: picking comes first, pairing them again would not change a thing.
  if (listWasOpen(reason) && listed) path.sort((a, b) => Number(PICKING.includes(b)) - Number(PICKING.includes(a)));
  if (widen) path.unshift(WIDEN);
  const step = path.find((k) => !tried.includes(k));
  if (!step) return { kind: "end" };
  return {
    kind: "step",
    step,
    number: path.filter((k) => tried.includes(k)).length + 1,
    of: path.length,
    action: actionFor(step, transport, guidance.actions),
    previous: tried.filter((k) => path.includes(k) || (k === BRIDGE_STEP && guidance.bridge !== "hidden")).at(-1) ?? null,
  };
}

/** On an iPhone nothing more may help. Say so after two tries instead of after the tenth. */
export function offerOtherDevice(os: HostOs, journal: Journal): boolean {
  return os === "ios" && journal.attempts.length >= 2;
}
