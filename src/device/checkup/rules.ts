import type { DrainComparison } from "../../lib/batteryHistory";

/**
 * The rules of "Check my earbuds". Pure: what is wrong, what the earbuds told and what the
 * owner answered go in; the next question or a verdict comes out.
 *
 * A hardware verdict needs a fault that stays with one earbud after everything else that
 * could cause it was ruled out (or a whole pair that empties in no time). When something
 * could not be read or ruled out, the answer is "not clear", never "broken".
 */
export type Problem = "quiet" | "noise" | "drops" | "taps" | "battery" | "all";
const PROBLEMS: readonly Problem[] = ["quiet", "noise", "drops", "taps", "battery", "all"];

export type Side = "left" | "right";
const other = (side: Side): Side => (side === "left" ? "right" : "left");
const SIDE_OF: Record<"l" | "r", Side> = { l: "left", r: "right" };

/** What the earbuds told. `null` means "not known" and is never treated as "fine". */
export interface Facts {
  /** Headphones: one unit, so nothing to compare, swap or put in a case. */
  headset: boolean;
  /** Silicone tips, which seal the ear and come off for cleaning. Open earbuds have none. */
  tips: boolean;
  bothReachable: boolean | null;
  /** The same firmware on both earbuds. */
  sidesMatch: boolean | null;
  /** Studio knows a newer version of what is installed. */
  firmwareOld: boolean | null;
  level: Record<Side, number | null>;
  /** From the battery history. */
  drain: DrainComparison | null;
  spatialFixed: boolean | null;
  noiseOff: boolean | null;
  /** Studio can switch noise cancelling, so on and off can be compared. */
  noiseSwitch: boolean;
  /** Music pauses when an earbud is taken out. */
  inEar: boolean | null;
  /** Music gets quiet when the owner speaks. */
  quietWhenTalking: boolean | null;
  tapOff: Record<Side, boolean | null>;
  pressLow: Record<Side, boolean | null>;
}

/** Every question, and the answers it offers in the order they are shown. */
export const STEPS = {
  "partner-case": ["back", "missing"],
  wake: ["better", "same"],
  "partner-charge": ["not-yet", "missing"],
  output: ["yes", "no"],
  "output-help": ["yes", "no"],
  channels: ["both", "left", "right", "swapped", "none"],
  balance: ["left", "same", "right"],
  swap: ["left", "same", "right"],
  "phone-balance": ["middle", "moved", "unknown"],
  clean: ["better", "same"],
  sweep: ["smooth", "left", "right", "both"],
  "clean-rattle": ["better", "same"],
  seal: ["same", "stronger"],
  noise: ["both", "left", "right", "none"],
  "clean-noise": ["better", "same"],
  taps: ["both", "left", "right", "none"],
  "taps-again": ["both", "left", "right", "none"],
  drops: ["left", "right", "both", "pauses", "quieter"],
  "other-phone": ["no", "yes", "unknown"],
  "pair-again": ["better", "same"],
  charge: ["both", "left", "right", "unknown"],
  contacts: ["better", "same"],
  runtime: ["normal", "left", "right", "shorter", "short"],
} as const;
export type StepId = keyof typeof STEPS;
export type AnswerTo<S extends StepId> = (typeof STEPS)[S][number];
/** In the order they were given. `skip` is always possible. */
export type Answers = ReadonlyArray<readonly [StepId, string]>;
export const SKIP = "skip";

export type VerdictKind = "setting" | "update" | "hardware" | "care" | "unsure" | "fine";
export type FindingId =
  | "spatial-fixed" | "noise-off" | "tap-off" | "press-low" | "in-ear" | "talking"
  | "sides-differ" | "firmware-old"
  | "partner-gone" | "silent" | "quiet" | "rattle" | "noise-side" | "taps-side" | "drops-side"
  | "charge-side" | "battery-side" | "battery-both"
  | "partner-back" | "charge-first" | "swapped" | "fit" | "phone-balance" | "cleaned" | "volume"
  | "tips" | "restarted" | "phone" | "paired-again" | "contacts"
  | "no-sound" | "balance-unknown" | "noise-both" | "taps-both" | "taps-unknown" | "drops-both"
  | "drops-unknown" | "drops-other" | "battery-short" | "drain-even" | "drain-uneven"
  | "partner-open" | "unfinished-side" | "unfinished" | "not-tested"
  | "fine";

const KINDS: Record<VerdictKind, readonly FindingId[]> = {
  setting: ["spatial-fixed", "noise-off", "tap-off", "press-low", "in-ear", "talking"],
  update: ["sides-differ", "firmware-old"],
  hardware: [
    "partner-gone", "silent", "quiet", "rattle", "noise-side", "taps-side", "drops-side", "charge-side",
    "battery-side", "battery-both",
  ],
  care: [
    "partner-back", "charge-first", "swapped", "fit", "phone-balance", "cleaned", "volume", "tips",
    "restarted", "phone", "paired-again", "contacts",
  ],
  unsure: [
    "no-sound", "balance-unknown", "noise-both", "taps-both", "taps-unknown", "drops-both",
    "drops-unknown", "drops-other", "battery-short", "drain-even", "drain-uneven",
    "partner-open", "unfinished-side", "unfinished", "not-tested",
  ],
  fine: ["fine"],
};
/** Verdicts that say what is still to be tested. A newer version does not answer that. */
const OPEN_ENDS: readonly FindingId[] = ["partner-open", "unfinished-side", "unfinished", "not-tested"];
const KIND_OF = new Map(
  (Object.entries(KINDS) as Array<[VerdictKind, readonly FindingId[]]>).flatMap(([kind, ids]) =>
    ids.map((id) => [id, kind] as const),
  ),
);

export interface Finding {
  id: FindingId;
  kind: VerdictKind;
  /** The earbud it is about; `both` when it is about each of them. */
  side: Side | "both" | null;
}
const finding = (id: FindingId, side: Finding["side"] = null): Finding => ({ id, kind: KIND_OF.get(id)!, side });

export interface Case {
  problem: Problem;
  facts: Facts;
  answers: Answers;
  /** Settings and versions the owner looked at and wants to look past. */
  dismissed: readonly FindingId[];
}

export interface Result {
  verdict: Finding;
  /** Other things worth knowing, not the likely cause. */
  also: Finding[];
  /** Something was skipped or could not be tested. */
  incomplete: boolean;
}

type Outcome = { ask: StepId } | { found: Finding } | "ok" | "untested";
type Part = (c: Reader) => Outcome;

/** Reads answers and stops a part at its first open question, so parts read as plain steps. */
class Reader {
  readonly facts: Facts;
  readonly everything: boolean;
  readonly dismissed: readonly FindingId[];
  /** How many answers were used so far: a part that asked nothing also tested nothing. */
  used = 0;
  private readonly given: Map<StepId, string>;
  constructor({ facts, problem, answers, dismissed }: Case) {
    this.facts = facts;
    this.everything = problem === "all";
    this.dismissed = dismissed;
    this.given = new Map(answers);
  }
  answer<S extends StepId>(step: S): AnswerTo<S> {
    const value = this.given.get(step);
    if (value === undefined) throw new Open(step);
    if (value === SKIP) throw new Skipped();
    this.used++;
    return value as AnswerTo<S>;
  }
}
class Open {
  constructor(readonly step: StepId) {}
}
class Skipped {}

function run(part: Part, reader: Reader): Outcome {
  try {
    return part(reader);
  } catch (e) {
    if (e instanceof Open) return { ask: e.step };
    if (e instanceof Skipped) return "untested";
    throw e;
  }
}

/**
 * For the questions after a fault was noticed. Skipping one leaves the cause open, and the
 * fault stays in the result: it must never turn into "nothing wrong found".
 */
function explain(noticed: Finding, questions: () => Outcome): Outcome {
  try {
    return questions();
  } catch (e) {
    if (e instanceof Skipped) return { found: noticed };
    throw e;
  }
}
const unfinished = (side: Side | null) => (side ? finding("unfinished-side", side) : finding("unfinished"));

/** An earbud that does not answer is usually asleep or empty. That comes before "broken". */
const partner: Part = (c) => {
  if (c.facts.headset || c.facts.bothReachable !== false) return "ok";
  return explain(finding("partner-open"), () => {
    if (c.answer("partner-case") === "back") return { found: finding("partner-back") };
    return { found: c.answer("partner-charge") === "not-yet" ? finding("charge-first") : finding("partner-gone") };
  });
};

/** Stops when the test sounds do not come out of the earbuds: nothing heard would mean nothing. */
const audible = (c: Reader): boolean => c.answer("output") === "yes" || c.answer("output-help") === "yes";

const sound: Part = (c) => {
  if (!audible(c)) return { found: finding("no-sound") };
  const heard = c.answer("channels");
  if (heard === "none") return { found: finding("no-sound") };
  if (heard === "swapped") return { found: finding("swapped") };
  if (heard === "both") {
    const louder = c.answer("balance");
    return louder === "same" ? "ok" : explain(unfinished(other(louder)), () => quietSide(c, other(louder)));
  }
  return explain(unfinished(other(heard)), () => silentSide(c, other(heard)));
};

function silentSide(c: Reader, side: Side): Outcome {
  const unruled = ruleOutPhoneAndDirt(c);
  if (unruled) return { found: unruled };
  // Without a word from the earbuds about their link, it may just be asleep or empty.
  if (!c.facts.headset && !c.facts.bothReachable) {
    if (c.answer("wake") === "better") return { found: finding("partner-back") };
    if (c.answer("partner-charge") === "not-yet") return { found: finding("charge-first") };
  }
  return { found: finding("silent", side) };
}

function quietSide(c: Reader, side: Side): Outcome {
  // Swapped, a weak earbud takes its quiet sound to the other ear. A bad fit stays where it is.
  if (c.answer("swap") !== side) return { found: finding("fit", c.facts.headset ? null : side) };
  return { found: ruleOutPhoneAndDirt(c) ?? finding("quiet", side) };
}

function ruleOutPhoneAndDirt(c: Reader): Finding | null {
  const slider = c.answer("phone-balance");
  if (slider === "moved") return finding("phone-balance");
  if (slider === "unknown") return finding("balance-unknown");
  if (!c.facts.headset && c.answer("clean") === "better") return finding("cleaned");
  return null;
}

const sweep: Part = (c) => {
  if (!audible(c)) return "untested";
  const heard = c.answer("sweep");
  if (heard === "smooth") return "ok";
  if (heard === "both") return { found: finding("volume") };
  if (c.facts.headset) return { found: finding("rattle", heard) };
  return explain(unfinished(heard), () => ({
    found: c.answer("clean-rattle") === "better" ? finding("cleaned") : finding("rattle", heard),
  }));
};

const seal: Part = (c) => {
  if (!c.facts.tips) return "ok";
  if (!audible(c)) return "untested";
  return c.answer("seal") === "stronger" ? { found: finding("tips") } : "ok";
};

const noise: Part = (c) => {
  if (!c.facts.noiseSwitch) return "ok";
  const works = c.answer("noise");
  if (works === "both") return "ok";
  if (works === "none") {
    return explain(unfinished(null), () => {
      const fit = seal(c);
      return typeof fit === "object" ? fit : { found: finding("noise-both") };
    });
  }
  const deaf = other(works);
  if (c.facts.headset) return { found: finding("noise-side", deaf) };
  return explain(unfinished(deaf), () => ({
    found: c.answer("clean-noise") === "better" ? finding("cleaned") : finding("noise-side", deaf),
  }));
};

/** The settings that make a tap do nothing, on these sides. */
const sideSettings = ({ tapOff, pressLow }: Facts, sides: Side[]): Finding[] =>
  ([["tap-off", tapOff], ["press-low", pressLow]] as const).flatMap(([id, state]) => {
    const hit = sides.filter((side) => state[side] === true);
    return hit.length > 0 ? [finding(id, hit.length === 2 ? "both" : hit[0])] : [];
  });

const BOTH_SIDES: Side[] = ["left", "right"];

const taps: Part = (c) => {
  if (c.facts.headset) return "ok";
  const first = c.answer("taps");
  if (first === "both") return "ok";
  const dead = first === "none" ? BOTH_SIDES : [other(first)];
  const cause = sideSettings(c.facts, dead).find(({ id }) => !c.dismissed.includes(id));
  if (cause) return { found: cause };
  return explain(unfinished(first === "none" ? null : dead[0]), () => tapsAfterRest(c));
};

function tapsAfterRest(c: Reader): Outcome {
  const again = c.answer("taps-again");
  if (again === "both") return { found: finding("restarted") };
  // The owner looked past this setting, but it still explains the side that stays dead.
  const [setting] = sideSettings(c.facts, again === "none" ? BOTH_SIDES : [other(again)]);
  if (setting) return { found: setting };
  if (again === "none") return { found: finding("taps-both") };
  const dead = other(again);
  // A tap that is switched off feels just like a broken one.
  return { found: c.facts.tapOff[dead] === false ? finding("taps-side", dead) : finding("taps-unknown", dead) };
}

const drops: Part = (c) => {
  const what = c.answer("drops");
  const setting = (id: FindingId, on: boolean | null) => ({
    found: finding(on && !c.dismissed.includes(id) ? id : "drops-other"),
  });
  if (what === "pauses") return setting("in-ear", c.facts.inEar);
  if (what === "quieter") return setting("talking", c.facts.quietWhenTalking);
  return explain(unfinished(what === "both" ? null : what), () => {
    const elsewhere = c.answer("other-phone");
    if (elsewhere === "no") return { found: finding("phone") };
    if (elsewhere === "unknown") return { found: finding("drops-unknown") };
    if (c.answer("pair-again") === "better") return { found: finding("paired-again") };
    return { found: what === "both" ? finding("drops-both") : finding("drops-side", what) };
  });
};

const battery: Part = (c) => {
  const { drain, headset } = c.facts;
  // Someone who checks a new pair can't know yet how long it plays, only the readings can.
  if (c.everything) return drain?.faster ? { found: finding("drain-uneven", SIDE_OF[drain.faster]) } : "ok";
  if (!headset) {
    const full = c.answer("charge");
    if (full === "unknown") return { found: finding("charge-first") };
    if (full !== "both") {
      const flat = other(full);
      return explain(unfinished(flat), () => ({
        found: c.answer("contacts") === "better" ? finding("contacts") : finding("charge-side", flat),
      }));
    }
  }
  const empties = c.answer("runtime");
  if (empties === "normal") return "ok";
  if (empties === "short") return { found: finding("battery-both") };
  if (empties === "shorter") return { found: finding("battery-short") };
  // The readings outrank the impression: both sides losing the same is not a weak battery.
  if (drain && drain.faster === null) return { found: finding("drain-even") };
  return { found: finding("battery-side", empties) };
};

const PARTS: Record<Problem, readonly Part[]> = {
  quiet: [partner, sound, sweep],
  noise: [partner, noise],
  drops: [partner, drops],
  taps: [partner, taps],
  battery: [partner, battery],
  all: [partner, sound, sweep, seal, noise, taps, battery],
};

/** What the reads alone explain. Told before any question: it takes one tap to try. */
export function readableCauses({ problem, facts }: Pick<Case, "problem" | "facts">): Finding[] {
  const found: Finding[] = [];
  if (facts.sidesMatch === false && problem !== "battery") found.push(finding("sides-differ"));
  if (facts.spatialFixed && (problem === "quiet" || problem === "all")) found.push(finding("spatial-fixed"));
  if (facts.noiseOff && problem === "noise") found.push(finding("noise-off"));
  if (problem === "taps") found.push(...sideSettings(facts, BOTH_SIDES));
  return found;
}

const ORDER: readonly VerdictKind[] = ["hardware", "update", "setting", "care", "unsure", "fine"];

export function evaluate(c: Case): { ask: StepId } | { result: Result } {
  const everything = c.problem === "all";
  const causes = readableCauses(c);
  const open = causes.filter(({ id }) => !c.dismissed.includes(id));
  const found: Finding[] = everything ? [...open] : open.slice(0, 1);
  let untested = false;
  let passed = false;

  if (everything || found.length === 0) {
    const reader = new Reader(c);
    for (const part of PARTS[c.problem]) {
      const before = reader.used;
      const outcome = run(part, reader);
      if (outcome === "ok") passed ||= reader.used > before;
      else if (outcome === "untested") untested = true;
      else if ("ask" in outcome) return outcome;
      else {
        found.push(outcome.found);
        // Without one earbud the other tests say nothing. A single problem ends at its cause.
        if (!everything || part === partner) break;
      }
    }
  }

  const unique = found.filter((f, i) => found.findIndex(({ id, side }) => id === f.id && side === f.side) === i);
  unique.sort((a, b) => ORDER.indexOf(a.kind) - ORDER.indexOf(b.kind));
  if (unique.length === 0) {
    // Whoever came with a problem gets no "fine" as long as a question about it is open.
    unique.push(finding(passed && (everything || !untested) ? "fine" : "not-tested"));
  }
  // An old version is never the first suspect, but worth a try when there is no other.
  if (c.facts.firmwareOld && unique[0].kind === "unsure" && !OPEN_ENDS.includes(unique[0].id)) {
    unique.unshift(finding("firmware-old"));
  }
  const [verdict, ...rest] = unique;
  const noted = causes.filter((cause) => ![verdict, ...rest].some(({ id }) => id === cause.id));
  return { result: { verdict, also: [...rest, ...noted], incomplete: untested } };
}

/** The answers that make sense for this pair, in the order they are shown. */
export function answersFor(step: StepId, facts: Facts): readonly string[] {
  // Headphones are one unit: one side can't lose the connection by itself.
  return step === "drops" && facts.headset ? ["both", "pauses", "quieter"] : STEPS[step];
}

/** What can go wrong with this pair and be checked from here. */
export const problemsFor = (facts: { headset: boolean; noiseSwitch: boolean }): Problem[] =>
  PROBLEMS.filter((p) => (p !== "taps" || !facts.headset) && (p !== "noise" || facts.noiseSwitch));
