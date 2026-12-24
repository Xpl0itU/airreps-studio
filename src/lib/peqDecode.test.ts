import { describe, expect, it } from "vitest";
import {
  bandsPeakDb,
  buildSavePeqCoefPayload,
  computeFrequencyResponse,
  createDefaultBands,
  CURATED_PRESETS,
  headroomDb,
  type EqBand,
} from "./peq";
import { decodePeqCoefs, liveCoefs, storedPeakDb } from "./peqDecode";
import { FIT_FREQS, fitBands } from "./peqFit";
import { combineOnTop } from "../sound/onTop";
import { MAKER_CURVES, MAKER_RECORD_WITH_HIGH_PASS, peaks } from "./testing/makerCurves";

const GRID = Array.from({ length: 120 }, (_, i) => 25 * (18000 / 25) ** (i / 119));
/** Largest distance between two curves, whatever their overall level. */
function shapeError(a: readonly number[], b: readonly number[]): number {
  const diff = a.map((v, i) => v - b[i]);
  const middle = (Math.max(...diff) + Math.min(...diff)) / 2;
  return Math.max(...diff.map((d) => Math.abs(d - middle)));
}
const heard = (coefs: Uint8Array, freqs: readonly number[]) => {
  const curve = decodePeqCoefs(coefs)!;
  return curve.responseDb(freqs).map((v) => v + curve.gainDb);
};

describe("reading curves back from the earbuds", () => {
  it.each(Object.entries(MAKER_CURVES))("finds frequency, gain and Q of %s again", (_, bands) => {
    const curve = decodePeqCoefs(buildSavePeqCoefPayload(bands, -7))!;
    expect(curve.gainDb).toBeCloseTo(-7, 2);
    curve.bands!.forEach((b, i) => {
      expect(Math.abs(b.freq - bands[i].freq)).toBeLessThanOrEqual(2);
      expect(b.gain).toBeCloseTo(bands[i].gain, 1);
      expect(b.q).toBeCloseTo(bands[i].q, 1);
    });
    expect(shapeError(curve.responseDb(GRID), computeFrequencyResponse(bands, GRID))).toBeLessThan(0.01);
  });

  it("reads a flat curve as no bands at 0 dB", () => {
    const curve = decodePeqCoefs(buildSavePeqCoefPayload(createDefaultBands()))!;
    expect(curve.bands).toEqual([]);
    expect(curve.gainDb).toBeCloseTo(0, 3);
    expect(Math.max(...curve.responseDb(GRID).map(Math.abs))).toBeLessThan(0.001);
  });

  it("keeps a shelf as it is instead of calling it a peak", () => {
    const bands: EqBand[] = [{ freq: 105, gain: 6, q: 0.7, type: "lowshelf", enabled: true }, ...peaks([[3000, -4, 1.4]])];
    const curve = decodePeqCoefs(buildSavePeqCoefPayload(bands))!;
    expect(curve.bands).toMatchObject([{ freq: 3000, gain: -4 }]);
    expect(curve.other[44100]).toHaveLength(1);
    expect(shapeError(heard(curve.coefs, GRID), computeFrequencyResponse(bands, GRID))).toBeLessThan(0.01);
  });

  it("reads a maker's record with a high-pass", () => {
    const curve = decodePeqCoefs(MAKER_RECORD_WITH_HIGH_PASS)!;
    expect(curve.bands).toHaveLength(6);
    expect(curve.other[48000]).toHaveLength(1);
    expect(storedPeakDb(curve)).toBeCloseTo(1.5, 0);
    const [low, mid] = curve.responseDb([12, 40]);
    expect(mid - low).toBeGreaterThan(10);
  });

  it("refuses anything that isn't a complete record", () => {
    const good = buildSavePeqCoefPayload(createDefaultBands([3, 0, 0, 0, 0, 0, 0, 0, 0, 0]));
    expect(decodePeqCoefs(null)).toBeNull();
    expect(decodePeqCoefs(new Uint8Array(0))).toBeNull();
    expect(decodePeqCoefs(good.slice(0, -1))).toBeNull();
    expect(decodePeqCoefs(new Uint8Array([...good, 0]))).toBeNull();
    expect(decodePeqCoefs(new Uint8Array(200).fill(0xff))).toBeNull();
  });

  it("sends only the two rates of a live preview", () => {
    const two = buildSavePeqCoefPayload(createDefaultBands([3, 0, 0, 0, 0, 0, 0, 0, 0, 0]));
    const block = two.slice(4, 4 + (two.length - 4) / 2);
    const third = block.slice();
    third[0] = 3;
    const three = new Uint8Array([3, 0, 0, 0, ...two.slice(4), ...third]);
    expect(decodePeqCoefs(three)!.coefs).toEqual(three);
    expect(liveCoefs(three)).toEqual(two);
    const only48 = new Uint8Array([1, 0, 0, 0, ...two.slice(4 + block.length)]);
    expect(decodePeqCoefs(only48)).toBeNull();
  });
});

describe("the owner's change on top of the earbuds' own sound", () => {
  const cases = Object.entries(MAKER_CURVES).flatMap(([maker, own]) =>
    CURATED_PRESETS.filter((p) => p.id !== "flat").map((p) => [maker, p.id, own, p.gains] as const),
  );

  it.each(cases)("%s plus %s stays within half a dB of the exact sum", (_m, _p, own, gains) => {
    const stored = decodePeqCoefs(buildSavePeqCoefPayload(own, -8))!;
    const change = createDefaultBands([...gains]);
    const { coefs, maxErrorDb } = combineOnTop(stored, change);
    const exact = computeFrequencyResponse([...own, ...change], FIT_FREQS);
    expect(maxErrorDb).toBeLessThan(0.5);
    expect(shapeError(heard(coefs, FIT_FREQS), exact)).toBeLessThan(0.5);
    // Never louder at its peak than the maker's own sound, or than 0 dB.
    expect(storedPeakDb(decodePeqCoefs(coefs)!)).toBeLessThan(Math.max(0, storedPeakDb(stored)) + 0.05);
  });

  it("keeps the maker's high-pass and shelves exactly", () => {
    const stored = decodePeqCoefs(MAKER_RECORD_WITH_HIGH_PASS)!;
    const change = createDefaultBands([4, 3, 1, 0, 0, -1, 1, 2, 1, 0]);
    const result = decodePeqCoefs(combineOnTop(stored, change).coefs)!;
    expect(result.other[48000]).toHaveLength(1);
    const freqs = [15, ...FIT_FREQS];
    const own = stored.responseDb(freqs);
    const exact = computeFrequencyResponse(change, freqs).map((v, i) => v + own[i]);
    expect(shapeError(result.responseDb(freqs), exact)).toBeLessThan(0.5);
  });

  it("sends the maker's own record when nothing is changed", () => {
    const stored = decodePeqCoefs(buildSavePeqCoefPayload(MAKER_CURVES.warm, -3))!;
    expect(combineOnTop(stored, createDefaultBands()).coefs).toEqual(stored.coefs);
  });

  it("keeps the maker's level when there is room for the change", () => {
    const stored = decodePeqCoefs(buildSavePeqCoefPayload(MAKER_CURVES.warm, -20))!;
    const cut = peaks([[1000, -3, 1.4]]);
    const { coefs } = combineOnTop(stored, cut);
    expect(decodePeqCoefs(coefs)!.gainDb).toBeCloseTo(-20, 1);
  });
});

describe("fitting ten bands to a curve", () => {
  it("follows a rough correction with more filters than fit", () => {
    let seed = 7;
    const random = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
    for (let k = 0; k < 5; k++) {
      const filters = peaks(Array.from({ length: 14 }, () => [30 * 500 ** random(), (random() - 0.5) * 12, 0.5 + random() * 2]));
      const fit = fitBands(computeFrequencyResponse(filters, FIT_FREQS));
      expect(fit.bands).toHaveLength(10);
      expect(fit.rmsErrorDb).toBeLessThan(0.6);
      expect(fit.bands.every((b) => Math.abs(b.gain) <= 12 && b.freq >= 20 && b.freq <= 20000)).toBe(true);
    }
  });
});

describe("headroom", () => {
  const response = (bands: EqBand[]) =>
    Math.max(...[44100, 48000].flatMap((hz) => computeFrequencyResponse(bands, GRID.concat([32, 64, 125, 8000]), hz)));

  it("counts bands that add up, not the largest one", () => {
    const deepBass = createDefaultBands(CURATED_PRESETS.find((p) => p.id === "bass-boost")!.gains);
    expect(headroomDb(deepBass)).toBeCloseTo(-6.76, 1);
    expect(headroomDb(createDefaultBands([12, 12, 12, 12, 0, 0, 0, 0, 0, 0]))).toBeLessThan(-19);
  });

  it("never lets a curve go above 0 dB", () => {
    let seed = 11;
    const random = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
    const curves = [
      ...CURATED_PRESETS.map((p) => createDefaultBands(p.gains)),
      ...Array.from({ length: 40 }, () =>
        createDefaultBands().map((b) => ({ ...b, freq: 20 * 1000 ** random(), gain: random() * 24 - 12, q: 0.3 + random() * 9 })),
      ),
    ];
    for (const bands of curves) {
      expect(response(bands) + headroomDb(bands)).toBeLessThan(0.1);
      expect(storedPeakDb(decodePeqCoefs(buildSavePeqCoefPayload(bands))!)).toBeLessThan(0.1);
    }
  });

  it("leaves a curve that only cuts at its own level", () => {
    const cut = createDefaultBands([-3, -2, 0, 0, 0, 0, 0, 0, -4, -6]);
    expect(headroomDb(cut)).toBe(0);
    expect(bandsPeakDb(cut)).toBeLessThanOrEqual(0.01);
  });
});
