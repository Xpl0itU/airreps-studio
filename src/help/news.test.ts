import { describe, expect, it, vi } from "vitest";
import { H23_IOS27_CANDIDATE } from "../lib/maxLayout";
import { buildLabel } from "../firmware/builds";
import { COMMUNITY_FIRMWARES, OFFERED_FIRMWARES } from "../lib/models";

vi.mock("../session", () => ({ isIosHost: () => false, useSession: () => ({}) }));
const { knownMarks, lineFor, marksAfter, newBuilds } = await import("./news");
const { decodeFirmwareText } = await import("./subject");

const subject = (text: string) => {
  const d = decodeFirmwareText(text);
  if (d.kind !== "pair") throw new Error(text);
  return d.subject;
};
const news = (version: string, seen: string[] | null) =>
  newBuilds(subject(version), version, seen).map((b) => `${b.kind} ${b.name}`);
/** Start of the file hash, which is what the browser remembers of a build. */
const file = (id: string) => {
  const hash = id === H23_IOS27_CANDIDATE.id ? H23_IOS27_CANDIDATE.headerSha256 : COMMUNITY_FIRMWARES.find((f) => f.id === id)!.sha256!;
  return hash.slice(0, 12);
};
/** Everything the catalog has for this board now, except these builds. */
const allBut = (version: string, ...ids: string[]) =>
  knownMarks(subject(version)).filter((mark) => !ids.some((id) => mark.startsWith(file(id))));

const ULTRA = "s865-865.10-ultra";
/** The test build for the same earbuds. The next one replaces it in the catalog. */
const NEXT = OFFERED_FIRMWARES.find((f) => f.tester?.fromVersions.includes("310.1.865.10"))!;
const TEST = NEXT.id;

describe("newBuilds", () => {
  it("has no news on the first visit, and none when nothing was added", () => {
    expect(news("310.1.865.10", null)).toEqual([]);
    expect(news("310.1.865.10", allBut("310.1.865.10"))).toEqual([]);
  });

  it("names what was added since, finished builds before test builds", () => {
    const seen = allBut("310.1.865.10", ULTRA, TEST);
    expect(news("310.1.865.10", seen)).toEqual(["finished ULTRA 1.7.0", `test ${buildLabel(NEXT)}`]);
  });

  it("leaves out a test build made for another version", () => {
    expect(news("310.1.865.8", allBut("310.1.865.8", TEST))).toEqual([]);
  });

  it("does not call a build new that waited for another version only", () => {
    // Seen on 865.8, where it doesn't fit. After the update to 865.10 it fits, but it isn't new.
    expect(news("310.1.865.10", allBut("310.1.865.8"))).toEqual([]);
  });

  it("leaves out what is installed and what is made from older firmware", () => {
    expect(news("310.1.865.10.ULTRA.v1.7.0", allBut("310.1.865.10", ULTRA))).toEqual([]);
    expect(news("310.1.865.12", allBut("310.1.865.12", ULTRA))).toEqual([]);
  });

  it("never points at official, older or fallback builds", () => {
    const seen = allBut("310.1.865.10", "s865-865.10-official", "s865-865.10-ultra-v150", "s865-865.10-patched");
    expect(news("310.1.865.10", seen)).toEqual([]);
  });

  it("knows the H23 fix, which is no catalog entry", () => {
    expect(news("152.6.23.41", allBut("152.6.23.41", H23_IOS27_CANDIDATE.id))).toEqual(["finished null"]);
    expect(news("152.6.23.45", allBut("152.6.23.45", H23_IOS27_CANDIDATE.id))).toEqual([]);
  });

  it("calls a test build news again when it becomes a finished one, and never the other way round", () => {
    const before = allBut("310.1.865.10", ULTRA);
    expect(news("310.1.865.10", [...before, `${file(ULTRA)}:test`])).toEqual(["finished ULTRA 1.7.0"]);
    expect(news("310.1.865.10", [...allBut("310.1.865.10", TEST), `${file(TEST)}:finished`])).toEqual([]);
  });
});

describe("the line for a pair", () => {
  const line = (version: string, seen: string[] | null) => lineFor(subject(version), version, seen);
  const after = (version: string, seen: string[] | null) => marksAfter(line(version, seen)!, subject(version), seen);

  it.each([
    ["152.6.23.41", "help.hint.fix"],
    ["A5G_BY_G23_M05_ST_007_20260122_R", "help.hint.fix"],
    // A test build is never announced as a fix.
    ["152.6.22.31", "help.hint.test"],
    ["152.6.230.3", "help.hint.maker"],
  ])("points %s at the help for newer iPhones, on the first visit too, and only once", (version, hint) => {
    expect(line(version, null)).toEqual({ hint });
    expect(line(version, knownMarks(subject(version)))).toEqual({ hint });
    expect(line(version, after(version, null))).toBeNull();
  });

  it("says nothing without a known fault or without help for it", () => {
    for (const version of ["310.1.865.10", "152.6.230.5", "152.6.22.33"]) expect(line(version, null), version).toBeNull();
  });

  it("tells news before the hint, and does not say the same thing twice", () => {
    const seen = allBut("152.6.23.41", H23_IOS27_CANDIDATE.id);
    expect(line("152.6.23.41", seen)).toMatchObject({ build: { pairing: true } });
    expect(line("152.6.23.41", after("152.6.23.41", seen))).toBeNull();
  });

  it("keeps the hint for later when the news was about something else", () => {
    const other = { build: { name: "Longer Chimes", kind: "finished" as const, pairing: false } };
    const s = subject("152.6.23.41");
    expect(line("152.6.23.41", marksAfter(other, s, null))).toEqual({ hint: "help.hint.fix" });
    expect(line("152.6.23.41", marksAfter(other, s, after("152.6.23.41", null)))).toBeNull();
  });
});
