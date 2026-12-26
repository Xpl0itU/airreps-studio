import { describe, expect, it } from "vitest";
import { OFFERED_FIRMWARES, SUPPORTED_MODELS, WITHHELD_FIRMWARES } from "../lib/models";
import { buildsFor, dependsOnVersion, heldBackFor, isFallback } from "./builds";
import { decodeFirmwareText, subjectOfModel } from "./subject";

const subject = (text: string) => {
  const d = decodeFirmwareText(text);
  if (d.kind !== "pair") throw new Error(text);
  return d.subject;
};

describe("buildsFor", () => {
  it("lists only builds for that board", () => {
    expect(new Set(buildsFor(subject("152.6.22.33")).map((f) => f.targetProject))).toEqual(new Set());
    expect(new Set(buildsFor(subject("31.6.62.15")).map((f) => f.targetProject))).toEqual(new Set(["S62"]));
    expect(buildsFor(subject("31.6.82.8"))).toEqual([]);
  });

  it("leaves out test builds made for another version", () => {
    expect(buildsFor(subject("310.1.865.8")).filter((f) => f.tester)).toEqual([]);
    expect(buildsFor(subject("310.1.865.10")).filter((f) => f.tester)).not.toEqual([]);
  });

  it("lists nothing, and says why, while the board or version is unknown", () => {
    const hr = subject("03E_HR_V53_1_1_100503_20250901_L");
    const max = subjectOfModel(SUPPORTED_MODELS.find((m) => m.id === "max-v3-tb")!);
    for (const s of [hr, subject("2307011406"), max]) {
      expect(buildsFor(s)).toEqual([]);
      expect(heldBackFor(s)).toEqual([]);
      expect(dependsOnVersion(s)).toBe(true);
    }
    for (const text of ["A5G_BY_G23_M05_ST", "2312191611", "152.6.22.33", "31.6.999.1", "2508141530"]) {
      expect(dependsOnVersion(subject(text)), text).toBe(false);
    }
  });

  it("keeps withheld builds apart", () => {
    const boards = new Set(WITHHELD_FIRMWARES.map((f) => f.targetProject));
    for (const board of boards) {
      const s = subject(board!);
      expect(heldBackFor(s).length, board).toBeGreaterThan(0);
      expect(buildsFor(s).some((f) => WITHHELD_FIRMWARES.includes(f))).toBe(false);
    }
    expect(heldBackFor(subject("S865"))).toEqual([]);
  });
});

describe("what Help points at", () => {
  const pointed = OFFERED_FIRMWARES.filter((f) => !isFallback(f));

  it("never is an official, old or fallback build", () => {
    expect(pointed.some((f) => /Rollback|Stock|ARCADE/.test(f.version))).toBe(false);
    expect(pointed.filter((f) => f.recommended).length).toBe(OFFERED_FIRMWARES.filter((f) => f.recommended && f.channel !== "official").length);
  });

  it("says what each build brings, and that a test build is experimental", () => {
    for (const f of pointed) expect(f.benefits?.length, f.id).toBeGreaterThan(0);
    for (const f of pointed.filter((b) => b.tester)) expect(f.experimental, f.id).toBe(true);
  });
});
