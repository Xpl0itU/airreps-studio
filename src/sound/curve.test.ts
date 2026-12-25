import { describe, expect, it } from "vitest";
import { buildSavePeqCoefPayload, computeFrequencyResponse, createDefaultBands } from "../lib/peq";
import { decodePeqCoefs, storedPeakDb } from "../lib/peqDecode";
import type { StoredTuning } from "../lib/personalTuning";
import { MAKER_CURVES, peaks } from "../lib/testing/makerCurves";
import { QUIET_DB, reduceBoost } from "./curve";
import type { EarbudSound } from "./earbudSounds";
import { combineOnTop, onTopLevelDb } from "./onTop";
import { withTuning } from "./tuning";

const GRID = Array.from({ length: 200 }, (_, i) => 25 * (18000 / 25) ** (i / 199));

/** A maker's sound with its own peak at 0 dB, so every boost costs level. */
function maker(bands = MAKER_CURVES.warm): EarbudSound {
  const loud = decodePeqCoefs(buildSavePeqCoefPayload(bands, 0))!;
  const curve = decodePeqCoefs(buildSavePeqCoefPayload(bands, -storedPeakDb(loud)))!;
  return { presetIndex: 0, key: 1, slot: null, builtIn: 1, curve, sig: "x" };
}

describe("how much quieter a curve plays", () => {
  it("is what the owner hears, also when every filter of the maker was drawn again", () => {
    const own = maker(peaks([[60, 6, 0.5], [900, -14, 0.4], [2500, 5, 1], [4200, 3, 2], [6000, -4, 2], [8000, 6, 2], [11000, 4, 2], [15000, 3, 1]]));
    const change = createDefaultBands([5.5, 4.5, 2.5, 0, -1, 0, 0.5, 1, 1, 0.5]);
    const { coefs, levelDb } = combineOnTop(own.curve!, change);
    const sent = decodePeqCoefs(coefs)!;
    const [before, now, drawn] = [own.curve!.responseDb(GRID), sent.responseDb(GRID), computeFrequencyResponse(change, GRID)];
    // Everything the owner did not ask for: how much lower the curve plays than drawn.
    const lower = now.map((v, i) => v + sent.gainDb - before[i] - own.curve!.gainDb - drawn[i]);
    const middle = lower.reduce((a, b) => a + b, 0) / lower.length;
    expect(Math.abs(middle - levelDb)).toBeLessThan(0.3);
    expect(levelDb).toBeGreaterThan(-10);
  });
});

describe("Reduce boost", () => {
  const strong = createDefaultBands([12, 12, 10, 4, 0, 0, 0, 2, 4, 4]);
  const hearing: StoredTuning = {
    v: 1,
    measuredAt: 0,
    thresholds: { left: [], right: [] },
    curve: [0, 0, 0, 2, 4, 6, 6, 6, 6, 4],
    enabled: true,
    amount: 1,
  };

  it("clears its own notice and keeps the shape", () => {
    const own = maker();
    expect(onTopLevelDb(own.curve!, strong)).toBeLessThan(QUIET_DB);
    const { bands } = reduceBoost(strong, null, own);
    expect(combineOnTop(own.curve!, bands).levelDb).toBeGreaterThan(QUIET_DB);
    // Not more than it has to.
    expect(onTopLevelDb(own.curve!, bands)).toBeLessThan(-5);
    expect(bands[0].gain).toBeGreaterThan(bands[3].gain);
  });

  it("lowers the hearing result as well, also when the curve itself is flat", () => {
    const own = maker();
    for (const bands of [strong, createDefaultBands()]) {
      const less = reduceBoost(bands, { ...hearing, curve: hearing.curve.map((v) => v * 2) }, own);
      expect(less.amount).toBeLessThan(1);
      const sum = withTuning(less.bands, { ...hearing, curve: hearing.curve.map((v) => v * 2), amount: less.amount });
      expect(onTopLevelDb(own.curve!, sum)).toBeGreaterThan(QUIET_DB);
    }
  });
});
