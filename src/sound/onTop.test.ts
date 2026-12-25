import { describe, expect, it } from "vitest";
import { loudnessGrid, loudnessOffsetDb } from "../lib/findMySound";
import { buildSavePeqCoefPayload, createDefaultBands } from "../lib/peq";
import { decodePeqCoefs, storedPeakDb, type StoredCurve } from "../lib/peqDecode";
import { gallerySound } from "./gallery";
import { combineOnTop, originalAsLoudAs } from "./onTop";

const GRID = loudnessGrid();
const loudness = (c: StoredCurve) => loudnessOffsetDb(c.responseDb(GRID), GRID) + c.gainDb;
/** A maker's sound with a lot of bass, 6 dB below full level. */
const own = decodePeqCoefs(buildSavePeqCoefPayload(createDefaultBands([5, 4, 1, -2, -1, 0, 1, 2, 3, 1]), -12))!;

describe("the original in a comparison", () => {
  it.each(["bass-boost", "vocal", "less-sharp", "podcast"] as const)("is as loud as %s", (id) => {
    const curve = decodePeqCoefs(combineOnTop(own, gallerySound(id)!.bands).coefs)!;
    const original = decodePeqCoefs(originalAsLoudAs(own, curve))!;
    expect(Math.abs(loudness(original) - loudness(curve))).toBeLessThan(0.3);
    expect(storedPeakDb(original)).toBeLessThanOrEqual(Math.max(0, storedPeakDb(own)) + 0.05);
  });

  it("is quieter rather than distorted when there is no room", () => {
    const loud = decodePeqCoefs(buildSavePeqCoefPayload(createDefaultBands([0, 0, 0, 3, 3, 3, 3, 3, 0, 0]), 6))!;
    const original = decodePeqCoefs(originalAsLoudAs(own, loud))!;
    expect(storedPeakDb(original)).toBeLessThanOrEqual(0.05);
  });

  it("is no equalizer at all when the maker's sound can't be read", () => {
    const curve = decodePeqCoefs(buildSavePeqCoefPayload(gallerySound("bass-boost")!.bands))!;
    const original = decodePeqCoefs(originalAsLoudAs(null, curve))!;
    expect(original.bands).toHaveLength(0);
    expect(original.gainDb).toBeLessThanOrEqual(0);
    expect(Math.abs(loudness(original) - loudness(curve))).toBeLessThan(0.3);
  });
});
