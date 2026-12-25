import type { DeviceView } from "../../deviceView";
import type { I18nContextValue, MessageKey } from "../../i18n";
import { drainRate } from "../../lib/batteryHistory";
import type { Chipset } from "../../session";
import { modelLabel } from "../modelLabel";
import { cardFileName, shortSerial } from "../qcCardContent";
import { READ_STAGES } from "./facts";
import { findingText, KIND_LABEL, settingChange } from "./findings";
import { SKIP, type Case, type FindingId, type Result, type Side } from "./rules";
import { STEP_VIEW } from "./steps";
import type { Changed } from "./store";

type Translate = I18nContextValue["t"];

/** Where a line comes from. An owner's impression is never dressed up as a measurement. */
export type Source = "read" | "answer" | "unread" | "skipped";
/** Said to the owner. On the card for the seller, "your answer" would be the seller's. */
export const SOURCE_LABEL: Record<Source, MessageKey> = {
  read: "check.source.read",
  answer: "check.source.answer",
  unread: "check.source.unread",
  skipped: "check.source.skipped",
};

export interface TestedRow {
  test: string;
  result: string;
  source: Source;
}

/**
 * Everything that was looked at: first what Studio read, then the questions in their order.
 * A setting the check changed says what it was and what it is now.
 */
export function testedRows(
  { problem, facts, answers }: Case,
  changed: readonly Changed[],
  chipset: Chipset,
  locale: string,
  t: Translate,
): TestedRow[] {
  const rows: TestedRow[] = [];
  const read = (test: MessageKey, result: string | null, unread: MessageKey = "check.v.unread") =>
    rows.push(
      result === null
        ? { test: t(test), result: t(unread), source: "unread" }
        : { test: t(test), result, source: "read" },
    );
  const choice = (value: boolean | null, yes: MessageKey, no: MessageKey) => (value === null ? null : t(value ? yes : no));
  const setting = (test: MessageKey, id: FindingId, result: string | null) => {
    const change = changed.filter(({ finding }) => finding.id === id).at(-1);
    read(test, change ? settingChange(change.finding, t).text : result);
  };
  const about = (...problems: Array<Case["problem"]>) => problems.includes(problem) || problem === "all";
  const sides = (state: Record<Side, boolean | null>, fine: MessageKey, hit: MessageKey) => {
    if (state.left === null || state.right === null) return null;
    if (!state.left && !state.right) return t(fine);
    const where = state.left && state.right ? "check.side.both" : state.left ? "check.side.left" : "check.side.right";
    return t(hit, { where: t(where) });
  };

  // Bluetrum earbuds only tell it on the Firmware page. A line without an answer would look odd.
  if (!facts.headset && (chipset !== "bluetrum" || facts.bothReachable !== null)) {
    read("check.t.link", choice(facts.bothReachable, "check.v.bothReachable", "check.v.oneReachable"));
  }
  if (READ_STAGES[chipset].includes("firmware") && !facts.headset && problem !== "battery") {
    read("check.t.versions", choice(facts.sidesMatch, "check.v.same", "check.v.different"));
  }
  if (READ_STAGES[chipset].includes("battery")) {
    const { left, right } = facts.level;
    const percent = (n: number | null) => (n === null ? "–" : `${n}%`);
    read(
      "check.t.level",
      left === null && right === null
        ? null
        : facts.headset
          ? percent(right ?? left)
          : t("check.v.sides", { left: percent(left), right: percent(right) }),
    );
  }
  if (about("battery") && !facts.headset && chipset !== "bluetrum") {
    const { drain } = facts;
    const rate = (n: number) => t("check.v.perHour", { rate: drainRate(n, locale) });
    read(
      "check.t.drain",
      drain && t("check.v.sides", { left: rate(drain.left), right: rate(drain.right) }),
      "check.v.fewReadings",
    );
  }
  if (about("quiet") && facts.spatialFixed !== null) {
    setting("check.t.spatial", "spatial-fixed", choice(facts.spatialFixed, "check.v.fixed", "check.v.notFixed"));
  }
  if (problem === "noise") setting("check.t.noiseMode", "noise-off", choice(facts.noiseOff, "check.v.off", "check.v.on"));
  if (problem === "drops") {
    setting("controls.inEarDetection", "in-ear", choice(facts.inEar, "check.v.on", "check.v.off"));
    setting("check.t.talking", "talking", choice(facts.quietWhenTalking, "check.v.on", "check.v.off"));
  }
  if (about("taps") && !facts.headset) {
    setting("check.t.tapSetting", "tap-off", sides(facts.tapOff, "check.v.on", "check.v.offWhere"));
    if (facts.pressLow.left !== null) {
      setting("check.t.press", "press-low", sides(facts.pressLow, "check.v.normal", "check.v.lowWhere"));
    }
  }

  for (const [step, answer] of answers) {
    const { test, options } = STEP_VIEW[step];
    rows.push(
      answer === SKIP
        ? { test: t(test), result: t("check.v.skipped"), source: "skipped" }
        : { test: t(test), result: t((options as Record<string, MessageKey>)[answer]), source: "answer" },
    );
  }
  return rows;
}

/**
 * What goes to the seller. Like the quality card: never a Bluetooth address or a custom name,
 * and the full serial number only when the owner adds it.
 */
export interface SellerCard {
  heading: string;
  model: string;
  facts: Array<{ label: string; value: string }>;
  kind: string;
  title: string;
  tested: Array<TestedRow & { from: string }>;
  note: string;
  footer: string;
  demo: boolean;
  fileName: string;
}

export function sellerCard(
  view: DeviceView,
  checked: Case,
  result: Result,
  changed: readonly Changed[],
  opts: { showSerial: boolean; when: Date; locale: string },
  t: Translate,
): SellerCard {
  const model = modelLabel(view, t);
  const facts = [
    { label: t("identity.firmware"), value: view.firmware ?? t("common.notReported") },
    { label: t("identity.chip"), value: view.chipLabel },
  ];
  if (view.serial) {
    facts.push({ label: t("device.serial.title"), value: opts.showSerial ? view.serial : shortSerial(view.serial) });
  }
  const date = opts.when.toLocaleDateString(opts.locale, { dateStyle: "medium" });
  return {
    heading: t("check.card.heading"),
    model,
    facts,
    kind: t(KIND_LABEL[result.verdict.kind]),
    title: findingText(result.verdict, checked.facts, t).title,
    tested: testedRows(checked, changed, view.chipset, opts.locale, t).map((row) => ({
      ...row,
      from: t(row.source === "answer" ? "check.source.owner" : SOURCE_LABEL[row.source]),
    })),
    note: t("check.card.note"),
    footer: t(view.isDemo ? "check.card.footerDemo" : "check.card.footer", { date }),
    demo: view.isDemo,
    fileName: cardFileName(`check-${model}`, opts.when),
  };
}

export function sellerCardText(card: SellerCard): string {
  return [
    card.heading,
    card.model,
    ...card.facts.map(({ label, value }) => `${label}: ${value}`),
    "",
    `${card.kind}: ${card.title}`,
    "",
    ...card.tested.map(({ test, result, from }) => `- ${test}: ${result} (${from})`),
    "",
    card.note,
    card.footer,
  ].join("\n");
}
