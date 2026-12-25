import { describe, expect, it } from "vitest";
import { combineOnTop, onTopLevelDb } from "../sound/onTop";
import { fromBase64 } from "../sound/pairMemory";
import { CURATED_PRESETS, computeFrequencyResponse, createDefaultBands } from "./peq";
import { decodePeqCoefs } from "./peqDecode";
import { fitBands } from "./peqFit";
import { peaks } from "./testing/makerCurves";
import { MAKER_RECORDS } from "./testing/makerRecords";

/** Not the points the fit looks at, so a peak it missed shows up. */
const GRID = Array.from({ length: 311 }, (_, i) => 30 * (16000 / 30) ** ((i + 0.37) / 312));
const furthest = (a: readonly number[], b: readonly number[]) => Math.max(...a.map((v, i) => Math.abs(v - b[i])));

describe("ready-made sounds on top of every sound a maker ships", () => {
  it.each(MAKER_RECORDS)("%s preset %i sounds like the exact sum", (_build, _preset, record) => {
    const own = decodePeqCoefs(fromBase64(record))!;
    const before = own.responseDb(GRID);
    for (const { id, gains } of CURATED_PRESETS) {
      const change = createDefaultBands(gains);
      const { coefs, levelDb, errorDb } = combineOnTop(own, change);
      const sent = decodePeqCoefs(coefs)!;
      const exact = computeFrequencyResponse(change, GRID).map((v, i) => v + before[i] + own.gainDb + levelDb);
      const off = furthest(sent.responseDb(GRID).map((v) => v + sent.gainDb), exact);
      expect(off, id).toBeLessThan(1);
      expect(off, id).toBeLessThan(errorDb + 0.15);
      // What the page says about the level comes from the curve itself, and none of these is much quieter.
      expect(Math.abs(levelDb - onTopLevelDb(own, change)), id).toBeLessThan(0.6);
      expect(levelDb, id).toBeGreaterThan(-9);
    }
  });
});

describe("fitting ten bands to a curve", () => {
  it("follows a rough correction with more filters than fit, and knows how far it is off", () => {
    let seed = 7;
    const random = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
    for (let k = 0; k < 5; k++) {
      const filters = peaks(Array.from({ length: 14 }, () => [30 * 500 ** random(), (random() - 0.5) * 12, 0.5 + random() * 2]));
      const curve = (freqs: readonly number[]) => computeFrequencyResponse(filters, freqs);
      for (const known of [filters, []]) {
        const { bands, offsetDb, errorDb } = fitBands(curve, known);
        expect(bands).toHaveLength(10);
        expect(bands.every((b) => Math.abs(b.gain) <= 12 && b.freq > 19.9 && b.freq < 20001 && b.q < 6.01)).toBe(true);
        const off = furthest(computeFrequencyResponse(bands, GRID).map((v) => v + offsetDb), curve(GRID));
        expect(off).toBeLessThan(1.5);
        expect(Math.abs(off - errorDb)).toBeLessThan(0.15);
      }
    }
  });
});
