import type { MessageKey } from "../i18n";
import type { Place } from "../navigation";
import type { GoalId } from "./goals";

/** Where an answer leads: a place in Studio, a goal that may need a connection first, or the report form. */
export type Action = { label: MessageKey } & ({ place: Place } | { goal: GoalId } | { report: true });

export interface Entry {
  /** Also the `section` of a link that opens this one: `?tab=help&section=android`. */
  id: string;
  title: MessageKey;
  answer: MessageKey;
  action?: Action;
}

const page = (section: string): Place => ({ tab: "help", section });
const LOOK_UP: Action = { label: "help.do.check", place: page("iphone") };
const REPORT: Action = { label: "help.do.report", report: true };

/** The ten things people ask most in the AirReps community. */
export const QUESTIONS: readonly Entry[] = [
  { id: "wont-pair", title: "help.q.pair", answer: "help.q.pairA", action: LOOK_UP },
  { id: "ios27", title: "help.q.ios27", answer: "help.q.ios27A", action: LOOK_UP },
  { id: "model", title: "help.q.which", answer: "help.q.whichA", action: { label: "help.do.which", place: page("which") } },
  { id: "android", title: "help.q.android", answer: "help.q.androidA" },
  { id: "only-iphone", title: "help.q.iphone", answer: "help.q.iphoneA" },
  { id: "latest", title: "help.q.latest", answer: "help.q.latestA", action: { label: "help.do.firmware", goal: "update" } },
  { id: "stay", title: "help.q.stay", answer: "help.q.stayA" },
  {
    id: "case-sounds",
    title: "help.q.case",
    answer: "help.q.caseA",
    action: { label: "help.do.controls", place: { tab: "controls", section: "wear" } },
  },
  { id: "one-side", title: "help.q.side", answer: "help.q.sideA", action: { label: "help.do.problems", place: page("problems") } },
  {
    id: "unknown",
    title: "help.q.unknown",
    answer: "help.q.unknownA",
    action: { label: "help.do.device", place: { tab: "identity", section: "iphone" } },
  },
];

/** "Something is wrong": the same shape, sorted by what people notice. */
export const PROBLEMS: readonly Entry[] = [
  { id: "wont-pair", title: "help.goal.pair", answer: "help.q.pairA", action: LOOK_UP },
  {
    id: "connect",
    title: "help.p.connect",
    answer: "help.p.connectA",
    action: { label: "help.do.start", place: { tab: "home", section: null } },
  },
  { id: "side", title: "help.p.side", answer: "help.p.sideA", action: { label: "help.do.soundCheck", goal: "broken" } },
  {
    id: "hiss",
    title: "help.p.hiss",
    answer: "help.p.hissA",
    action: { label: "help.do.controls", place: { tab: "controls", section: "expert" } },
  },
  { id: "update", title: "help.p.update", answer: "help.p.updateA", action: { label: "help.do.firmware", goal: "update" } },
  {
    id: "popup",
    title: "help.p.popup",
    answer: "help.p.popupA",
    action: { label: "help.do.controls", place: { tab: "controls", section: "devices" } },
  },
  {
    id: "unknown",
    title: "help.q.unknown",
    answer: "help.q.unknownA",
    action: { label: "help.do.device", place: { tab: "identity", section: "iphone" } },
  },
  { id: "other", title: "help.p.other", answer: "help.p.otherA", action: REPORT },
];
