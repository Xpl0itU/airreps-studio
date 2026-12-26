import { describe, expect, it } from "vitest";
import { CURATED_PRESETS, createDefaultBands } from "./peq";
import { closestPreset, offsetFreeRmsDb } from "./eqMatch";

describe("offset-free RMS", () => {
  it("ignores a constant level offset", () => {
    expect(offsetFreeRmsDb([1, 2, 3], [4, 5, 6])).toBeCloseTo(0, 10);
  });

  it("measures shape differences in dB", () => {
    // diff [3, -1]: mean 1, residual [2, -2], RMS 2
    expect(offsetFreeRmsDb([3, -1], [0, 0])).toBeCloseTo(2, 10);
  });
});

describe("closestPreset", () => {
  it.each(CURATED_PRESETS.map((p) => p.id))("finds %s in itself", (id) => {
    const target = CURATED_PRESETS.find((p) => p.id === id)!;
    const match = closestPreset(createDefaultBands(target.gains), CURATED_PRESETS)!;
    expect(match.preset.id).toBe(id);
    expect(match.rmsDb).toBeCloseTo(0, 6);
  });

  it("treats a louder copy as the same shape", () => {
    const gains = [4, 3, 1, -1, -2, -1, 1, 3, 4, 3];
    const louder = createDefaultBands(gains.map((g) => g + 2));
    const match = closestPreset(louder, [{ gains: Array(10).fill(0) }, { gains }])!;
    expect(match.preset.gains).toBe(gains);
    expect(match.rmsDb).toBeLessThan(0.5);
  });

  it("has no answer without presets", () => {
    expect(closestPreset(createDefaultBands(), [])).toBeNull();
  });
});
