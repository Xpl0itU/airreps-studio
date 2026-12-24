import { describe, expect, it } from "vitest";
import { OFFERED_FIRMWARES, WITHHELD_FIRMWARES } from "../lib/models";
import { buildName, buildsFor, heldBackFor, isFallback } from "./builds";
import { decodeFirmwareText } from "./subject";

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

describe("buildName", () => {
  const name = (id: string) => buildName(OFFERED_FIRMWARES.find((f) => f.id === id)!);
  it("is short and says what the build is", () => {
    expect(name("s865-865.10-ultra")).toBe("ULTRA v1.7.0");
    expect(name("s865-865.10-ultra-v180t2-tester")).toBe("ULTRA v1.8.0 · Test 2");
    expect(name("s865-865.10-ultra-v150")).toBe("ULTRA v1.5.0");
    expect(name("h22-22.131-ios27-tester")).toBe("iOS 26/27 pairing");
    expect(name("s505-505.190-ultra-chimes")).toBe("Chimes + Name");
    for (const f of OFFERED_FIRMWARES) expect(buildName(f), f.id).not.toMatch(/^V?\d+\.\d|[()]/);
  });

  it("never points at official, old or fallback builds", () => {
    const pointed = OFFERED_FIRMWARES.filter((f) => !isFallback(f));
    expect(pointed.some((f) => /Rollback|Stock|ARCADE/.test(f.version))).toBe(false);
    expect(pointed.filter((f) => f.recommended).length).toBe(OFFERED_FIRMWARES.filter((f) => f.recommended && f.channel !== "official").length);
  });
});
