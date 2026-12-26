import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { createDefaultBands } from "../lib/peq";
import type { YfySession } from "../session";
import { closeSessions, fakeStorage, yfySession, type FakeStorage } from "../testing/soundSessions";
import { forgetPairsForTest, fromBase64, pairMemory, readPairMemory, rememberPair, rememberSlot, toBase64, type KeptSlot } from "./pairMemory";

const kept = (sig: string): KeptSlot => ({ sig, name: "Evening", bands: createDefaultBands([2]), base: 0xe410, coefs: toBase64(new Uint8Array([1, 2, 255])) });
const EMPTY = { slots: {}, base: null, oneSided: {}, trial: null };

let stored: FakeStorage;
beforeEach(() => {
  stored = fakeStorage(vi.stubGlobal);
  forgetPairsForTest();
});
afterEach(async () => {
  vi.unstubAllGlobals();
  await closeSessions();
});

/** Real earbuds with a serial number. */
const real = async (serial: string): Promise<YfySession> => {
  const { session } = await yfySession();
  return { ...session, kind: "webbluetooth", info: { ...session.info, serial } };
};

describe("names and copies of the slots", () => {
  it("come back for the same pair and stay apart from another one", async () => {
    rememberSlot(await real("TESTPAIR0001"), 2, kept("a"));
    forgetPairsForTest();
    expect(pairMemory(await real("TESTPAIR0001")).slots[2]).toEqual(kept("a"));
    expect(pairMemory(await real("TESTPAIR0002"))).toEqual(EMPTY);
    expect([...stored.keys(), ...stored.values()].join()).not.toContain("TESTPAIR");
  });

  it("are not stored for the demo", async () => {
    const { session } = await yfySession();
    stored.refuses = true;
    expect(rememberSlot(session, 1, kept("a"))).toBe(true);
    expect(pairMemory(session).slots[1]).toEqual(kept("a"));
    expect(stored.size).toBe(0);
  });

  it("last until the page is closed when the browser stores nothing", async () => {
    const session = await real("TESTPAIR0005");
    stored.refuses = true;
    expect(rememberSlot(session, 1, kept("a"))).toBe(false);
    expect(rememberSlot(session, 2, kept("b"))).toBe(false);
    expect(pairMemory(session).slots).toEqual({ 1: kept("a"), 2: kept("b") });
    expect(stored.size).toBe(0);
    // They are stored with the next change, once that is possible.
    stored.refuses = false;
    expect(rememberSlot(session, 3, kept("c"))).toBe(true);
    forgetPairsForTest();
    expect(Object.keys(pairMemory(session).slots)).toEqual(["1", "2", "3"]);
  });

  it("leave the others alone when one is forgotten", async () => {
    const { session } = await yfySession();
    rememberSlot(session, 1, kept("a"));
    rememberSlot(session, 3, kept("c"));
    rememberSlot(session, 1, null);
    expect(pairMemory(session).slots).toEqual({ 3: kept("c") });
  });

  it("survive damaged storage as far as they are readable", () => {
    expect(readPairMemory("{")).toEqual(EMPTY);
    expect(readPairMemory("[1]")).toEqual(EMPTY);
    const text = JSON.stringify({
      slots: { 1: kept("a"), 2: { ...kept("b"), coefs: "<script>" }, 3: 5, 9: kept("x") },
      base: "12",
      oneSided: { 1: "left", 2: "both" },
      trial: { sig: "a", presetIndex: 1.5 },
    });
    expect(readPairMemory(text)).toEqual({ ...EMPTY, slots: { 1: kept("a") }, oneSided: { 1: "left" } });
  });

  it("keep a record bit by bit", async () => {
    const bytes = Uint8Array.from({ length: 700 }, (_, i) => i % 256);
    expect(fromBase64(toBase64(bytes))).toEqual(bytes);
    const session = await real("TESTPAIR0003");
    rememberPair(session, { trial: { sig: "t", presetIndex: 2, before: kept("b") } });
    forgetPairsForTest();
    expect(pairMemory(session).trial).toEqual({ sig: "t", presetIndex: 2, before: kept("b") });
  });
});
