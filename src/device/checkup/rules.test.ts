import { describe, expect, it } from "vitest";
import {
  answersFor,
  evaluate,
  problemsFor,
  readableCauses,
  SKIP,
  STEPS,
  type Answers,
  type Case,
  type Facts,
  type Problem,
  type StepId,
} from "./rules";

/** A pair that told everything, and everything is as it should be. */
const FINE: Facts = {
  headset: false,
  bothReachable: true,
  sidesMatch: true,
  firmwareOld: false,
  level: { left: 80, right: 78 },
  drain: null,
  spatialFixed: false,
  noiseOff: false,
  noiseSwitch: true,
  inEar: true,
  quietWhenTalking: true,
  tapOff: { left: false, right: false },
  pressLow: { left: false, right: false },
};
/** A pair that told nothing at all. */
const SILENT: Facts = {
  ...FINE,
  bothReachable: null,
  sidesMatch: null,
  firmwareOld: null,
  level: { left: null, right: null },
  spatialFixed: null,
  noiseOff: null,
  inEar: null,
  quietWhenTalking: null,
  tapOff: { left: null, right: null },
  pressLow: { left: null, right: null },
};

const facts = (over: Partial<Facts> = {}): Facts => ({ ...FINE, ...over });
const check = (problem: Problem, f: Facts, answers: Answers = [], dismissed: Case["dismissed"] = []) =>
  evaluate({ problem, facts: f, answers, dismissed });
/** The verdict in short: `quiet right`. */
function verdict(problem: Problem, f: Facts, answers: Answers, dismissed?: Case["dismissed"]): string {
  const end = check(problem, f, answers, dismissed);
  if ("ask" in end) return `asks ${end.ask}`;
  const { id, side } = end.result.verdict;
  return side ? `${id} ${side}` : id;
}

const HEARD: Answers = [["output", "yes"], ["channels", "both"]];
const FINE_SOUND: Answers = [...HEARD, ["balance", "same"], ["sweep", "smooth"]];
const NOT_THE_PHONE: Answers = [["phone-balance", "middle"], ["clean", "same"]];

describe("one side is quiet", () => {
  it("asks one question at a time, in an order that needs no going back", () => {
    const asked: string[] = [];
    let answers: Answers = [];
    const right: Partial<Record<StepId, string>> = {
      output: "yes", channels: "both", balance: "left", swap: "right", "phone-balance": "middle", clean: "same",
    };
    for (let i = 0; i < 10; i++) {
      const next = check("quiet", facts(), answers);
      if ("result" in next) break;
      asked.push(next.ask);
      answers = [...answers, [next.ask, right[next.ask]!] as const];
    }
    expect(asked).toEqual(["output", "channels", "balance", "swap", "phone-balance", "clean"]);
    expect(verdict("quiet", facts(), answers)).toBe("quiet right");
  });

  it("blames an earbud only when the quiet sound moves with it", () => {
    const louderLeft: Answers = [...HEARD, ["balance", "left"]];
    expect(verdict("quiet", facts(), [...louderLeft, ["swap", "right"], ...NOT_THE_PHONE])).toBe("quiet right");
    // It stayed at the same ear, or was gone: the way it sits, not the earbud.
    expect(verdict("quiet", facts(), [...louderLeft, ["swap", "left"]])).toBe("fit right");
    expect(verdict("quiet", facts(), [...louderLeft, ["swap", "same"]])).toBe("fit right");
  });

  it("rules out the phone and dirt before it says hardware", () => {
    const silent: Answers = [["output", "yes"], ["channels", "left"]];
    expect(verdict("quiet", facts(), [...silent, ["phone-balance", "moved"]])).toBe("phone-balance");
    expect(verdict("quiet", facts(), [...silent, ["phone-balance", "unknown"]])).toBe("balance-unknown");
    expect(verdict("quiet", facts(), [...silent, ["phone-balance", "middle"], ["clean", "better"]])).toBe("cleaned");
    expect(verdict("quiet", facts(), [...silent, ...NOT_THE_PHONE])).toBe("silent right");
  });

  it("lets a silent earbud wake up and charge first when nothing told whether it is connected", () => {
    const silent: Answers = [["output", "yes"], ["channels", "right"], ...NOT_THE_PHONE];
    expect(verdict("quiet", SILENT, silent)).toBe("asks wake");
    expect(verdict("quiet", SILENT, [...silent, ["wake", "better"]])).toBe("partner-back");
    expect(verdict("quiet", SILENT, [...silent, ["wake", "same"], ["partner-charge", "not-yet"]])).toBe("charge-first");
    expect(verdict("quiet", SILENT, [...silent, ["wake", "same"], ["partner-charge", "missing"]])).toBe("silent left");
  });

  it("draws no conclusion from sounds that never reached the earbuds", () => {
    const nothing: Answers = [["output", "no"], ["output-help", "no"]];
    expect(verdict("quiet", facts(), nothing)).toBe("no-sound");
    expect(verdict("quiet", facts(), [["output", "no"], ["output-help", "yes"], ["channels", "none"]])).toBe("no-sound");
  });

  it("tells swapped sides, rattling on one side and rattling from volume apart", () => {
    expect(verdict("quiet", facts(), [["output", "yes"], ["channels", "swapped"]])).toBe("swapped");
    const even: Answers = [...HEARD, ["balance", "same"]];
    expect(verdict("quiet", facts(), [...even, ["sweep", "both"]])).toBe("volume");
    expect(verdict("quiet", facts(), [...even, ["sweep", "left"], ["clean-rattle", "better"]])).toBe("cleaned");
    expect(verdict("quiet", facts(), [...even, ["sweep", "left"], ["clean-rattle", "same"]])).toBe("rattle left");
    expect(verdict("quiet", facts(), FINE_SOUND)).toBe("fine");
  });
});

describe("one earbud does not answer", () => {
  const gone = facts({ bothReachable: false });

  it("comes before every other question, whatever the problem is", () => {
    for (const problem of ["quiet", "noise", "drops", "taps", "battery", "all"] as const) {
      expect(verdict(problem, gone, []), problem).toBe("asks partner-case");
    }
  });

  it("is a fault only after a reset in the case and a charge", () => {
    expect(verdict("quiet", gone, [["partner-case", "back"]])).toBe("partner-back");
    expect(verdict("quiet", gone, [["partner-case", "missing"], ["partner-charge", "not-yet"]])).toBe("charge-first");
    expect(verdict("quiet", gone, [["partner-case", "missing"], ["partner-charge", "missing"]])).toBe("partner-gone");
  });

  it("ends a full check there, the other tests would say nothing", () => {
    expect(verdict("all", gone, [["partner-case", "missing"], ["partner-charge", "missing"]])).toBe("partner-gone");
  });
});

describe("what the earbuds told explains it", () => {
  it("offers the setting before the first question", () => {
    expect(verdict("quiet", facts({ spatialFixed: true }), [])).toBe("spatial-fixed");
    expect(verdict("noise", facts({ noiseOff: true }), [])).toBe("noise-off");
    expect(verdict("taps", facts({ tapOff: { left: true, right: false } }), [])).toBe("tap-off left");
    expect(verdict("taps", facts({ pressLow: { left: true, right: true } }), [])).toBe("press-low both");
    expect(verdict("quiet", facts({ sidesMatch: false }), [])).toBe("sides-differ");
  });

  it("goes on with the questions when the owner looks past it", () => {
    expect(verdict("quiet", facts({ spatialFixed: true }), [], ["spatial-fixed"])).toBe("asks output");
    // It stays on the list of what was noticed.
    const end = check("quiet", facts({ spatialFixed: true }), FINE_SOUND, ["spatial-fixed"]);
    expect("result" in end && end.result.also.map((f) => f.id)).toEqual(["spatial-fixed"]);
  });

  it("does not mention a setting that has nothing to do with the problem", () => {
    const f = facts({ spatialFixed: true, noiseOff: true, tapOff: { left: true, right: true } });
    expect(readableCauses({ problem: "drops", facts: f })).toEqual([]);
    expect(readableCauses({ problem: "battery", facts: { ...f, sidesMatch: false } })).toEqual([]);
  });

  it("never treats an unread value as a cause", () => {
    for (const problem of ["quiet", "noise", "drops", "taps", "battery", "all"] as const) {
      expect(readableCauses({ problem, facts: SILENT }), problem).toEqual([]);
    }
  });
});

describe("noise cancelling", () => {
  it("points at one side only after cleaning, and never at both", () => {
    expect(verdict("noise", facts(), [["noise", "both"]])).toBe("fine");
    expect(verdict("noise", facts(), [["noise", "left"], ["clean-noise", "better"]])).toBe("cleaned");
    expect(verdict("noise", facts(), [["noise", "left"], ["clean-noise", "same"]])).toBe("noise-side right");
    expect(verdict("noise", facts(), [["noise", "none"], ["output", "yes"], ["seal", "stronger"]])).toBe("tips");
    expect(verdict("noise", facts(), [["noise", "none"], ["output", "yes"], ["seal", "same"]])).toBe("noise-both");
  });
});

describe("taps", () => {
  it("looks at the setting of the dead side, then asks again after a rest", () => {
    const left: Answers = [["taps", "left"]];
    expect(verdict("taps", facts(), left)).toBe("asks taps-again");
    expect(verdict("taps", facts(), [...left, ["taps-again", "both"]])).toBe("restarted");
    expect(verdict("taps", facts(), [...left, ["taps-again", "left"]])).toBe("taps-side right");
    expect(verdict("taps", facts(), [...left, ["taps-again", "none"]])).toBe("taps-both");
  });

  it("is not a fault when Studio could not see whether the tap is switched on", () => {
    expect(verdict("taps", SILENT, [["taps", "left"], ["taps-again", "left"]])).toBe("taps-unknown right");
  });
});

describe("sound cuts out", () => {
  it("knows the two settings that do that on purpose", () => {
    expect(verdict("drops", facts(), [["drops", "pauses"]])).toBe("in-ear");
    expect(verdict("drops", facts(), [["drops", "quieter"]])).toBe("talking");
    // Off, or not read: then it is something else.
    for (const f of [facts({ inEar: false, quietWhenTalking: false }), SILENT]) {
      expect(verdict("drops", f, [["drops", "pauses"]])).toBe("drops-other");
      expect(verdict("drops", f, [["drops", "quieter"]])).toBe("drops-other");
    }
  });

  it("blames one earbud only when it happens everywhere and pairing again did not help", () => {
    const left: Answers = [["drops", "left"]];
    expect(verdict("drops", facts(), [...left, ["other-phone", "no"]])).toBe("phone");
    expect(verdict("drops", facts(), [...left, ["other-phone", "unknown"]])).toBe("drops-unknown");
    const everywhere: Answers = [...left, ["other-phone", "yes"]];
    expect(verdict("drops", facts(), [...everywhere, ["pair-again", "better"]])).toBe("paired-again");
    expect(verdict("drops", facts(), [...everywhere, ["pair-again", "same"]])).toBe("drops-side left");
    expect(verdict("drops", facts(), [["drops", "both"], ["other-phone", "yes"], ["pair-again", "same"]])).toBe("drops-both");
  });
});

describe("battery", () => {
  const charged: Answers = [["charge", "both"]];

  it("separates charging from running down", () => {
    expect(verdict("battery", facts(), [["charge", "unknown"]])).toBe("charge-first");
    expect(verdict("battery", facts(), [["charge", "left"], ["contacts", "better"]])).toBe("contacts");
    expect(verdict("battery", facts(), [["charge", "left"], ["contacts", "same"]])).toBe("charge-side right");
    expect(verdict("battery", facts(), [...charged, ["runtime", "normal"]])).toBe("fine");
    expect(verdict("battery", facts(), [...charged, ["runtime", "short"]])).toBe("battery-both");
    // Short, but a loud evening with noise cancelling does that to a healthy pair too.
    expect(verdict("battery", facts(), [...charged, ["runtime", "shorter"]])).toBe("battery-short");
    expect(verdict("battery", facts(), [...charged, ["runtime", "left"]])).toBe("battery-side left");
  });

  it("believes its own readings before an impression", () => {
    const even = facts({ drain: { left: 12, right: 12, faster: null } });
    expect(verdict("battery", even, [...charged, ["runtime", "left"]])).toBe("drain-even");
  });
});

describe("check everything", () => {
  const SEAL_OK: Answers = [["seal", "same"]];
  const REST: Answers = [...SEAL_OK, ["noise", "both"], ["taps", "both"]];

  it("walks through every part and ends well", () => {
    expect(verdict("all", facts(), [...FINE_SOUND, ...REST])).toBe("fine");
  });

  it("puts the worst thing first and keeps the rest", () => {
    const end = check("all", facts({ spatialFixed: true, sidesMatch: false }), [
      ...HEARD, ["balance", "same"], ["sweep", "left"], ["clean-rattle", "same"], ...REST,
    ]);
    if (!("result" in end)) throw new Error(`still asks ${end.ask}`);
    expect(end.result.verdict.id).toBe("rattle");
    expect(end.result.also.map((f) => f.id)).toEqual(["sides-differ", "spatial-fixed"]);
  });

  it("calls uneven readings worth watching, not a fault", () => {
    const end = check("all", facts({ drain: { left: 24, right: 12, faster: "l" } }), [...FINE_SOUND, ...REST]);
    expect("result" in end && end.result.verdict).toEqual({ id: "drain-uneven", kind: "unsure", side: "left" });
  });

  it("says that something was left out", () => {
    const end = check("all", facts(), [...HEARD, ["balance", "same"], ["sweep", SKIP], ...REST]);
    expect("result" in end && end.result).toMatchObject({ verdict: { id: "fine" }, incomplete: true });
  });

  it("is no good news when everything was skipped", () => {
    let answers: Answers = [];
    for (let i = 0; i < 20; i++) {
      const next = check("all", facts({ firmwareOld: true }), answers);
      if ("result" in next) {
        expect(next.result).toMatchObject({ verdict: { id: "not-tested" }, incomplete: true });
        return;
      }
      answers = [...answers, [next.ask, SKIP] as const];
    }
    throw new Error("never ended");
  });
});

describe("an old firmware", () => {
  const old = facts({ firmwareOld: true });

  it("is offered only when there is no better explanation", () => {
    const unsure: Answers = [["noise", "none"], ["output", "yes"], ["seal", "same"]];
    const end = check("noise", old, unsure);
    if (!("result" in end)) throw new Error(`still asks ${end.ask}`);
    expect(end.result.verdict).toEqual({ id: "firmware-old", kind: "update", side: null });
    expect(end.result.also.map((f) => f.id)).toEqual(["noise-both"]);
    expect(verdict("noise", old, [["noise", "left"], ["clean-noise", "same"]])).toBe("noise-side right");
    expect(verdict("noise", old, [["noise", "both"]])).toBe("fine");
    expect(verdict("noise", SILENT, unsure)).toBe("noise-both");
  });
});

describe("headphones", () => {
  const headset = facts({ headset: true, bothReachable: null });

  it("are never asked to go into a case, lose one side or change a tip", () => {
    for (const problem of problemsFor(headset)) {
      const seen = new Set<StepId>();
      const walk = (answers: Answers) => {
        const next = check(problem, headset, answers);
        if ("result" in next) return;
        seen.add(next.ask);
        for (const value of answersFor(next.ask, headset)) walk([...answers, [next.ask, value]]);
      };
      walk([]);
      for (const step of ["partner-case", "partner-charge", "wake", "seal", "charge", "contacts", "clean", "taps"] as const) {
        expect(seen.has(step), `${problem}: ${step}`).toBe(false);
      }
    }
    expect(answersFor("drops", headset)).toEqual(["both", "pauses", "quieter"]);
    expect(problemsFor(headset)).not.toContain("taps");
  });
});

describe("every way through", () => {
  it("ends, and a fault is never found on what nobody knows", () => {
    // A hardware verdict without a word from the earbuds needs answers that rule out the rest.
    const ruledOut: Partial<Record<string, StepId[]>> = {
      silent: ["phone-balance", "clean", "wake", "partner-charge"],
      quiet: ["swap", "phone-balance", "clean"],
      rattle: ["clean-rattle"],
      "noise-side": ["clean-noise"],
      "drops-side": ["other-phone", "pair-again"],
      "charge-side": ["contacts"],
      "battery-side": ["charge", "runtime"],
      "battery-both": ["charge", "runtime"],
    };
    let ends = 0;
    for (const problem of ["quiet", "noise", "drops", "taps", "battery"] as const) {
      const walk = (answers: Answers) => {
        expect(answers.length).toBeLessThan(12);
        const next = check(problem, SILENT, answers);
        if ("ask" in next) {
          for (const value of [...STEPS[next.ask], SKIP]) walk([...answers, [next.ask, value]]);
          return;
        }
        ends++;
        const { verdict: v } = next.result;
        if (v.kind !== "hardware") return;
        const given = new Set(answers.filter(([, value]) => value !== SKIP).map(([step]) => step));
        expect(ruledOut[v.id], v.id).toBeDefined();
        for (const step of ruledOut[v.id]!) expect(given.has(step), `${v.id} without ${step}`).toBe(true);
      };
      walk([]);
    }
    expect(ends).toBeGreaterThan(100);
  });
});
