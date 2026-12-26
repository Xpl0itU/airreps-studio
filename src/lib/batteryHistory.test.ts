import { describe, expect, it } from "vitest";
import {
  HISTORY_MAX_AGE_MS,
  HISTORY_REPEAT_MS,
  HISTORY_STORAGE_PREFIX,
  appendBatteryPoint,
  chartStart,
  compareDrain,
  drainRate,
  drainsAlike,
  estimateBudsDrain,
  estimateDrain,
  loadBatteryHistory,
  parseHistory,
  pruneHistory,
  recordBatteryReading,
  serializeHistory,
  splitHoursMinutes,
  type BatteryPoint,
} from "./batteryHistory";

const MIN = 60_000;
const HOUR = 60 * MIN;
const T0 = Date.UTC(2026, 0, 1);

function pt(
  t: number,
  l: number | null,
  r: number | null = l,
  c: number | null = 80,
  charging = false,
): BatteryPoint {
  return { t, l, r, c, chL: charging, chR: charging, chC: false };
}

function memoryStorage() {
  const data = new Map<string, string>();
  return {
    data,
    getItem: (k: string) => data.get(k) ?? null,
    setItem: (k: string, v: string) => void data.set(k, v),
  };
}

describe("battery history ring buffer", () => {
  it("skips unchanged, empty and out-of-order readings", () => {
    let h: BatteryPoint[] = [];
    h = appendBatteryPoint(h, pt(T0, 90));
    expect(appendBatteryPoint(h, pt(T0 + MIN, 90))).toBe(h);
    expect(appendBatteryPoint(h, pt(T0 + MIN, null, null, null))).toBe(h);
    expect(appendBatteryPoint(h, pt(T0 - MIN, 50))).toBe(h);
    h = appendBatteryPoint(h, pt(T0 + 2 * MIN, 89));
    expect(h.map((p) => p.l)).toEqual([90, 89]);
    // A charging change alone is a new reading.
    h = appendBatteryPoint(h, { ...pt(T0 + 3 * MIN, 89), chL: true });
    expect(h).toHaveLength(3);
  });

  it("caps by point count and by age", () => {
    let h: BatteryPoint[] = [];
    for (let i = 0; i < 30; i++) {
      h = appendBatteryPoint(h, pt(T0 + i * MIN, i % 2 ? 50 : 51), { maxPoints: 10 });
    }
    expect(h).toHaveLength(10);
    expect(h[0].t).toBe(T0 + 20 * MIN);

    const old = [pt(T0, 90), pt(T0 + HOUR, 80)];
    const pruned = pruneHistory(old, T0 + HISTORY_MAX_AGE_MS + 30 * MIN);
    expect(pruned.map((p) => p.l)).toEqual([80]);
  });

  it("round-trips through compact storage and survives junk", () => {
    const h: BatteryPoint[] = [
      { t: T0, l: 90, r: null, c: 55, chL: false, chR: null, chC: true },
      { t: T0 + MIN, l: 88, r: 87, c: null, chL: true, chR: false, chC: null },
    ];
    expect(parseHistory(serializeHistory(h))).toEqual(h);
    expect(parseHistory("not json")).toEqual([]);
    expect(parseHistory('{"a":1}')).toEqual([]);
    expect(parseHistory('[[1,500,null,null,0],["x"],[2,50,50,50,0]]')).toEqual([
      { t: 2, l: 50, r: 50, c: 50, chL: null, chR: null, chC: null },
    ]);
  });

  it("stores per device under its own key", () => {
    const s = memoryStorage();
    recordBatteryReading("dev-a", pt(T0, 90), s);
    recordBatteryReading("dev-a", pt(T0 + MIN, 90), s);
    recordBatteryReading("dev-a", pt(T0 + 2 * MIN, 85), s);
    recordBatteryReading("dev-b", pt(T0, 40), s);
    expect(s.data.has(`${HISTORY_STORAGE_PREFIX}dev-a`)).toBe(true);
    expect(loadBatteryHistory("dev-a", T0 + 3 * MIN, s).map((p) => p.l)).toEqual([90, 85]);
    expect(loadBatteryHistory("dev-b", T0 + 3 * MIN, s).map((p) => p.l)).toEqual([40]);
  });
});

describe("drain rate", () => {
  it("fits a steady discharge in %/h and estimates time left", () => {
    // 10 %/h: 100 → 80 over two hours.
    const h = [0, 30, 60, 90, 120].map((m, i) => pt(T0 + m * MIN, 100 - i * 5));
    const est = estimateDrain(h, "l");
    expect(est).not.toBeNull();
    expect(est!.ratePerHour).toBeCloseTo(10, 5);
    expect(est!.level).toBe(80);
    expect(est!.hoursLeft).toBeCloseTo(8, 5);
  });

  it("returns null while charging, with too little data, or when flat", () => {
    expect(estimateDrain([pt(T0, 90)], "l")).toBeNull();
    expect(estimateDrain([pt(T0, 90), pt(T0 + 2 * MIN, 85)], "l")).toBeNull();
    expect(
      estimateDrain([pt(T0, 90), pt(T0 + HOUR, 80), pt(T0 + 2 * HOUR, 81, 81, 80, true)], "l"),
    ).toBeNull();
    expect(estimateDrain([pt(T0, 90), pt(T0 + HOUR, 90, 90, 81)], "l")).toBeNull();
  });

  it("only uses the run since the last charge", () => {
    const h = [
      pt(T0, 40),
      pt(T0 + HOUR, 20),
      pt(T0 + 2 * HOUR, 60, 60, 80, true),
      pt(T0 + 3 * HOUR, 100),
      pt(T0 + 5 * HOUR, 90),
    ];
    expect(estimateDrain(h, "l")!.ratePerHour).toBeCloseTo(5, 5);
  });

  it("stops at a level rise even without a charging flag, and at long gaps", () => {
    const rise = [pt(T0, 50), pt(T0 + HOUR, 40), pt(T0 + 2 * HOUR, 90), pt(T0 + 3 * HOUR, 84)];
    expect(estimateDrain(rise, "l")!.ratePerHour).toBeCloseTo(6, 5);
    const gap = [pt(T0, 90), pt(T0 + 10 * HOUR, 80), pt(T0 + 11 * HOUR, 76)];
    expect(estimateDrain(gap, "l")!.ratePerHour).toBeCloseTo(4, 5);
  });

  it("uses the faster bud for the earbud estimate", () => {
    const h = [pt(T0, 100, 100), pt(T0 + 2 * HOUR, 80, 90)];
    const est = estimateBudsDrain(h)!;
    expect(est.ratePerHour).toBeCloseTo(10, 5);
    expect(est.hoursLeft).toBeCloseTo(8, 5);
  });

  it("splits durations for display", () => {
    expect(splitHoursMinutes(3.5)).toEqual({ h: 3, m: 30 });
    // A guess from a few readings: no "3 h 41 min".
    expect(splitHoursMinutes(3.68)).toEqual({ h: 3, m: 30 });
    expect(splitHoursMinutes(3.8)).toEqual({ h: 4, m: 0 });
    expect(splitHoursMinutes(0.98)).toEqual({ h: 1, m: 0 });
    expect(splitHoursMinutes(0.6)).toEqual({ h: 0, m: 40 });
    expect(splitHoursMinutes(0.001)).toEqual({ h: 0, m: 10 });
  });

  it("writes the drain with the decimal mark of the language", () => {
    expect(["en", "zh", "es", "ru"].map((locale) => drainRate(4.52, locale))).toEqual(["4.5", "4.5", "4,5", "4,5"]);
    expect(drainRate(12.4, "ru")).toBe("12");
  });
});

describe("an unchanged level", () => {
  it("is stored again once it is news that nothing changed", () => {
    const h = appendBatteryPoint([], pt(T0, 80));
    expect(appendBatteryPoint(h, pt(T0 + HISTORY_REPEAT_MS - 1, 80))).toBe(h);
    expect(appendBatteryPoint(h, pt(T0 + HISTORY_REPEAT_MS, 80))).toHaveLength(2);
  });
});

describe("comparing both sides", () => {
  /** Readings every ten minutes; each side loses this many points per step. */
  const run = (steps: number, left: number, right: number, start = 90) =>
    Array.from({ length: steps + 1 }, (_, i) => pt(T0 + i * 10 * MIN, start - i * left, start - i * right));

  it("says nothing before there is enough to go on", () => {
    expect(compareDrain([])).toBeNull();
    expect(compareDrain([pt(T0, 90)])).toBeNull();
    // A large drop, but only over 20 minutes.
    expect(compareDrain(run(2, 5, 1))).toBeNull();
    // Long enough, but hardly anything was used.
    expect(compareDrain(run(6, 1, 0))).toBeNull();
  });

  it("names the faster side only when the difference is clear", () => {
    const uneven = compareDrain(run(6, 4, 2));
    expect(uneven).toEqual({ left: 24, right: 12, faster: "l" });
    expect(compareDrain(run(6, 2, 4))?.faster).toBe("r");
    // One earbud always works a little harder: 24 against 18 points is normal.
    expect(compareDrain(run(6, 4, 3))?.faster).toBeNull();
    expect(compareDrain(run(6, 3, 3))).toEqual({ left: 18, right: 18, faster: null });
  });

  it("calls both sides the same only when they are", () => {
    expect(drainsAlike(compareDrain(run(6, 3, 3))!)).toBe(true);
    // Not a weak side yet, but nobody would call 24 against 18 the same.
    expect(drainsAlike(compareDrain(run(6, 4, 3))!)).toBe(false);
  });

  it("does not take one step of a coarse level for a difference", () => {
    // Levels in steps of 10: one side just happened to change first.
    const coarse = [pt(T0, 90, 90), pt(T0 + 40 * MIN, 80, 90), pt(T0 + 80 * MIN, 70, 80)];
    expect(compareDrain(coarse)?.faster).toBeNull();
    const clear = [pt(T0, 90, 90), pt(T0 + 40 * MIN, 70, 90), pt(T0 + 80 * MIN, 50, 80)];
    expect(compareDrain(clear)?.faster).toBe("l");
  });

  it("starts over after charging, a long break or a rise on one side", () => {
    const later = (points: BatteryPoint[], by: number) => points.map((p) => ({ ...p, t: p.t + by }));
    const before = run(6, 4, 2);
    const even = later(run(6, 3, 3), 2 * HOUR);
    expect(compareDrain([...before, { ...pt(T0 + 90 * MIN, 95), chL: true }, ...even])?.faster).toBeNull();
    expect(compareDrain([...before, ...later(run(6, 3, 3, 60), 5 * HOUR)])).toEqual({ left: 18, right: 18, faster: null });
    // Only the left one was in the case: its level rises, so both start again there.
    expect(compareDrain([...before, pt(T0 + 70 * MIN, 95, 76), pt(T0 + 80 * MIN, 93, 74)])).toBeNull();
  });

  it("skips readings in which one side said nothing", () => {
    const gaps = run(6, 4, 2).flatMap((p) => [p, { ...pt(p.t + MIN, null, null, 80) }]);
    expect(compareDrain(gaps)?.faster).toBe("l");
  });
});

describe("chartStart", () => {
  const DAY = 24 * HOUR;
  const at = (...hoursAgo: number[]) => hoursAgo.map((h) => pt(T0 - h * HOUR, 80));

  it("begins at the first reading, or where the range does", () => {
    expect(chartStart(at(3, 2, 1, 0), T0, DAY)).toBe(T0 - 3 * HOUR);
    expect(chartStart(at(28, 27, 3, 2, 1), T0, DAY)).toBe(T0 - 3 * HOUR);
    // The level from before still held when the range began.
    expect(chartStart(at(25, 23, 22, 21), T0, DAY)).toBe(T0 - DAY);
  });

  it("has nothing to draw from a few readings, a few minutes, or two short stretches far apart", () => {
    expect(chartStart(at(3, 2), T0, DAY)).toBeNull();
    expect(chartStart(at(0.3, 0.2, 0.1), T0, DAY)).toBeNull();
    expect(chartStart(at(50, 49, 0), T0, 7 * DAY)).toBeNull();
    expect(chartStart(at(50, 49, 48, 27, 26, 25, 2, 1, 0), T0, 7 * DAY)).toBe(T0 - 50 * HOUR);
  });
});
