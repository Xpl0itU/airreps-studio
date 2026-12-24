import { describe, expect, it, vi } from "vitest";
import { H23_IOS27_CANDIDATE } from "../lib/maxLayout";

vi.mock("../session", () => ({ isIosHost: () => false, useSession: () => ({}) }));
const { knownIds, newBuilds } = await import("./news");
const { decodeFirmwareText } = await import("./subject");

const subject = (text: string) => {
  const d = decodeFirmwareText(text);
  if (d.kind !== "pair") throw new Error(text);
  return d.subject;
};
const news = (version: string, seen: string[] | null) =>
  newBuilds(subject(version), version, seen).map((b) => `${b.kind} ${b.name}`);
const allBut = (version: string, ...ids: string[]) => knownIds(subject(version)).filter((id) => !ids.includes(id));

const ULTRA = "s865-865.10-ultra";
const TEST = "s865-865.10-ultra-v180t2-tester";

describe("newBuilds", () => {
  it("has no news on the first visit, and none when nothing was added", () => {
    expect(news("310.1.865.10", null)).toEqual([]);
    expect(news("310.1.865.10", allBut("310.1.865.10"))).toEqual([]);
  });

  it("names what was added since, finished builds before test builds", () => {
    const seen = allBut("310.1.865.10", ULTRA, TEST);
    expect(news("310.1.865.10", seen)).toEqual(["finished ULTRA v1.7.0", "test ULTRA v1.8.0 · Test 2"]);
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
    expect(news("152.6.23.41", allBut("152.6.23.41", H23_IOS27_CANDIDATE.id))).toEqual(["finished iOS 27 pairing"]);
    expect(news("152.6.23.45", allBut("152.6.23.45", H23_IOS27_CANDIDATE.id))).toEqual([]);
  });
});
