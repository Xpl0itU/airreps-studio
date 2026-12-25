import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { stableDeviceKey } from "../lib/deviceKey";
import type { HrOtaRecoverySnapshot } from "../lib/hrFota";
import { SETTINGS_BACKUP_FORMAT, backupSettingsFromCurrent, type SettingsBackupSnapshot } from "../lib/settingsBackup";
import { parseYfyCheckDevice, parseYfySettings, type YfySettings } from "../lib/yfy";
import type { Session } from "../session";
import { findInstall, installedOn, rememberFound, rememberInstall } from "./installs";
import { forgetTuning, keepTuning, keptTuning } from "./earbudTuning";
import { isSamePair, nextEarbud, parseHalfDone, stateFor, whenWritten, whileWriting, type HalfDone } from "./secondEarbud";
import { pausedUpdateText } from "./pausedUpdate";
import type { RunFailure } from "./run";
import { firstLook, settingsOffer } from "./settingsOffer";
import { updatesEraseSounds } from "./compatible";
import { firmwareStatus, summaryOf } from "./summary";
import { hrResetItems } from "./useHrRestore";

const store = new Map<string, string>();
beforeEach(() => {
  store.clear();
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => store.get(k) ?? null,
      setItem: (k: string, v: string) => void store.set(k, v),
      removeItem: (k: string) => void store.delete(k),
    },
  });
  vi.stubGlobal("localStorage", (globalThis as unknown as { window: { localStorage: Storage } }).window.localStorage);
});
afterEach(() => vi.unstubAllGlobals());

const HOUR = 3600 * 1000;

describe("what Studio installed on a pair", () => {
  const raw = () => store.get("airreps.installs") ?? null;
  const note = { entryId: "s505-505.190-ultra-chimes", reported: "31.6.505.190", at: 5 };

  it("counts only for this pair and while it reports the number from right afterwards", () => {
    rememberInstall("pair-1", note);
    expect(findInstall(raw(), "pair-1", "31.6.505.190")).toMatchObject({ build: { id: note.entryId }, at: 5 });
    expect(findInstall(raw(), "pair-1", "31.6.505.200")).toBeNull();
    expect(findInstall(raw(), "pair-1", null)).toBeNull();
    expect(findInstall(raw(), "pair-2", "31.6.505.190")).toBeNull();
    expect(findInstall(raw(), null, "31.6.505.190")).toBeNull();
    rememberInstall("pair-1", null);
    expect(findInstall(raw(), "pair-1", "31.6.505.190")).toBeNull();
  });

  it("keeps the day of the installation when the comparison finds the same build again", () => {
    const session = { chipset: "yfy", kind: "webserial", settings: {}, info: { serial: "TESTSERIAL", firmwareVersion: note.reported, buildInfo: [] } } as unknown as Session;
    rememberFound(session, "s505-505.190-ultra-chimes");
    expect(installedOn(session)).toMatchObject({ build: { id: note.entryId }, found: true });
    rememberInstall(stableDeviceKey(session), note);
    rememberFound(session, note.entryId);
    expect(installedOn(session)).toMatchObject({ at: 5, found: false });
  });

  it("remembers nothing without a key, forgets the oldest pairs, and survives a broken store", () => {
    rememberInstall(null, note);
    expect(raw()).toBeNull();
    for (let i = 0; i < 20; i++) rememberInstall(`pair-${i}`, { ...note, at: i });
    expect(findInstall(raw(), "pair-0", note.reported)).toBeNull();
    expect(findInstall(raw(), "pair-19", note.reported)).not.toBeNull();
    for (const broken of ["{", "[]", "null", '{"pair-1":{"entryId":3}}']) {
      expect(findInstall(broken, "pair-1", note.reported), broken).toBeNull();
    }
  });
});

describe("an update that was put aside", () => {
  const text = (failure: Partial<RunFailure>) => pausedUpdateText({ phase: "failed", failure: failure as RunFailure });

  it("keeps saying which earbud may not start, also after Close and after Stop", () => {
    for (const stopped of [false, true]) {
      const half = (halfWritten: RunFailure["halfWritten"]) => text({ aftermath: "partly-written", halfWritten, stopped });
      expect(half("left")).toEqual({ title: "fw.second.cutOffLeft", body: "fw.fail.halfLeft" });
      expect(half("right")).toEqual({ title: "fw.second.cutOffRight", body: "fw.fail.halfRight" });
      expect(half("both")).toEqual({ title: "fw.second.cutOffBoth", body: "fw.fail.halfBoth" });
      expect(half("one")).toEqual({ title: "fw.second.cutOffOne", body: "fw.fail.partlyWritten" });
    }
    // The other one is written and only its restart failed: this matters more.
    expect(text({ aftermath: "unknown", halfWritten: "left" }).title).toBe("fw.second.cutOffLeft");
  });

  it("says no more than that it is not installed where nothing is wrong with the earbuds", () => {
    for (const aftermath of ["nothing-written", "update-mode", "old-version-runs", "incomplete"] as const) {
      expect(text({ aftermath })).toEqual({ title: "fw.fail.title", body: "fw.paused.failedBody" });
    }
    expect(text({ aftermath: "unknown" }).body).toBe("fw.fail.unknown");
  });
});

describe("the earbud that still waits for its turn", () => {
  const note: HalfDone = {
    done: "left",
    cutOff: null,
    sha256: "aa",
    entryId: null,
    name: "own.up",
    fileName: "own.up",
    pair: { key: "k1", product: "H2S Ultra" },
    at: 100 * HOUR,
  };
  const raw = JSON.stringify(note);
  const NOTHING = { done: null, cutOff: null };

  it("is remembered over a reload, for two weeks", () => {
    expect(parseHalfDone(raw, note.at + HOUR)).toEqual(note);
    expect(parseHalfDone(raw, note.at + 15 * 24 * HOUR)).toBeNull();
    const both = { ...note, done: null, cutOff: "both" };
    expect(parseHalfDone(JSON.stringify(both), note.at)).toEqual(both);
    const broken = [{ done: "both" }, { cutOff: "none" }, NOTHING, { pair: null }].map((b) => JSON.stringify({ ...note, ...b }));
    for (const text of [null, "", "{", "{}", ...broken]) expect(parseHalfDone(text, note.at), String(text)).toBeNull();
  });

  it("still knows the finished side after the other one was cut off", () => {
    // Left is done. Right starts, and the connection drops.
    const cutOff = whileWriting(stateFor(note, "aa"), "right");
    expect(cutOff).toEqual({ done: "left", cutOff: "right" });
    expect(nextEarbud(cutOff)).toBe("right");
    // Right is finished: both have it, nothing is asked for any more.
    expect(whenWritten(cutOff, "right", true)).toBeNull();
  });

  it("does not forget a half-written earbud while the other one is updated", () => {
    const left = whileWriting(NOTHING, "left");
    expect(left).toEqual({ done: null, cutOff: "left" });
    // Also with another file: what was cut off stays cut off.
    const start = stateFor({ ...note, ...left }, "bb");
    expect(start).toEqual(left);
    expect(whileWriting(start, "right")).toEqual({ done: null, cutOff: "both" });
    expect(whenWritten(start, "right", false)).toEqual({ done: "right", cutOff: "left" });
    expect(whenWritten({ done: null, cutOff: "both" }, "right", true)).toEqual({ done: "right", cutOff: "left" });
    expect(whenWritten({ done: "right", cutOff: "left" }, "left", true)).toBeNull();
  });

  it("knows when both were written at once", () => {
    expect(whileWriting({ done: "left", cutOff: null }, "both")).toEqual({ done: null, cutOff: "both" });
    expect(whenWritten({ done: null, cutOff: "both" }, "both", true)).toBeNull();
  });

  it("asks for the other side whenever that one has not got the file", () => {
    expect(nextEarbud(whenWritten(NOTHING, "left", false))).toBe("right");
    // The finished one was updated once more, or that was cut off.
    expect(nextEarbud(whenWritten(stateFor(note, "aa"), "left", false))).toBe("right");
    expect(whileWriting(stateFor(note, "aa"), "left")).toEqual({ done: null, cutOff: "left" });
    // Another file makes both sides start over.
    expect(stateFor(note, "bb")).toEqual(NOTHING);
    expect(stateFor(null, "aa")).toEqual(NOTHING);
  });

  it("names no side of earbuds that do not say which one they are", () => {
    const first = whenWritten(NOTHING, "one", false)!;
    expect(first).toEqual({ done: "one", cutOff: null });
    expect(nextEarbud(first)).toBe("other");
    expect(whileWriting(first, "one")).toEqual({ done: "one", cutOff: "one" });
    expect(whenWritten(first, "one", false)).toBeNull();
    // One was cut off. The one that is finished next is only that one when it said that it waited.
    expect(whenWritten({ done: null, cutOff: "one" }, "one", false)).toEqual({ done: "one", cutOff: "one" });
    expect(whenWritten({ done: null, cutOff: "one" }, "one", true)).toEqual({ done: "one", cutOff: null });
  });

  it("is only about the same pair", () => {
    const later = note.at + 24 * HOUR;
    expect(isSamePair(note, { key: "k1", product: "H2S Ultra" }, later)).toBe(true);
    // The other earbud can report an address of its own; right afterwards that is expected.
    expect(isSamePair(note, { key: "k2", product: "H2S Ultra" }, note.at + HOUR)).toBe(true);
    expect(isSamePair(note, { key: "k2", product: "H2S Ultra" }, later)).toBe(false);
    expect(isSamePair(note, { key: null, product: "H2S Ultra" }, later)).toBe(false);
    expect(isSamePair(note, { key: "k1", product: "H2S Pro" }, note.at)).toBe(false);
  });
});

describe("the sound tuning read before an update was cut off", () => {
  const pair = { key: "k1", product: "H2S Ultra" };
  const [L, R] = [Uint8Array.of(1, 2, 3), Uint8Array.of(4, 5, 6)];

  it("belongs to one earbud and is never given to the other one", () => {
    expect(keptTuning(pair)).toBeNull();
    keepTuning(pair, null, L);
    keepTuning(pair, "left", L);
    expect(keptTuning(pair)!("left", true)).toEqual(L);
    expect(keptTuning(pair)!("right", true)).toBeNull();
    keepTuning(pair, null, R);
    keepTuning(pair, "right", R);
    expect(keptTuning(pair)!("left", true)).toEqual(L);
    expect(keptTuning(pair)!("right", true)).toEqual(R);
    forgetTuning(pair, "right", R);
    expect(keptTuning(pair)!("right", true)).toBeNull();
    expect(keptTuning(pair)!("left", true)).toEqual(L);
  });

  it("counts for an earbud that had not said its side yet, unless there are two of those", () => {
    keepTuning(pair, null, L);
    expect(keptTuning(pair)!("left", true)).toEqual(L);
    expect(keptTuning(pair)!("one", true)).toEqual(L);
    keepTuning(pair, null, R);
    expect(keptTuning(pair)!("left", true)).toBeNull();
    // The one that has the update again is out of the way.
    forgetTuning(pair, "one", R);
    expect(keptTuning(pair)!("one", true)).toEqual(L);
  });

  it("takes the same address and side for an earbud that does not wait for an update", () => {
    keepTuning(pair, null, L);
    expect(keptTuning(pair)!("left", false)).toBeNull();
    keepTuning(pair, "left", L);
    expect(keptTuning(pair)!("left", false)).toEqual(L);
    expect(keptTuning(pair)!("right", false)).toBeNull();
    for (const key of ["k2", null]) expect(keptTuning({ ...pair, key })!("left", false)).toBeNull();
  });

  it("is not guessed when two pairs of the same model were cut off", () => {
    keepTuning(pair, "left", L);
    keepTuning({ ...pair, key: "k2" }, "left", R);
    expect(keptTuning({ ...pair, key: null })!("left", true)).toBeNull();
    expect(keptTuning(pair)!("left", true)).toEqual(L);
  });

  it("stays when an earbud of another pair is updated in between", () => {
    keepTuning(pair, "left", L);
    keepTuning({ ...pair, key: "k2" }, "left", R);
    forgetTuning({ ...pair, key: "k2" }, "left", R);
    expect(keptTuning(pair)!("left", true)).toEqual(L);
    // Two earbuds with the same tuning are still two.
    keepTuning(pair, "right", L);
    forgetTuning(pair, "right", L);
    expect(keptTuning(pair)!("left", true)).toEqual(L);
    forgetTuning(pair, "left", null);
    expect(keptTuning(pair)).toBeNull();
  });

  it("is only about the same pair", () => {
    keepTuning(pair, "left", L);
    const later = Date.now() + 24 * HOUR;
    expect(keptTuning(pair, later)!("left", true)).toEqual(L);
    expect(keptTuning({ key: null, product: "H2S Ultra" })!("left", true)).toEqual(L);
    expect(keptTuning({ key: null, product: "H2S Ultra" }, later)).toBeNull();
    expect(keptTuning({ key: "k2", product: "H2S Ultra" }, later)).toBeNull();
    expect(keptTuning({ key: "k1", product: "H2S Pro" }, later)).toBeNull();
  });

  it("survives a broken store and keeps no more than a few", () => {
    for (const broken of ["{", "{}", "null", '[{"eq2p":3},null,{"eq2p":"AA=="}]']) {
      store.set("airreps.huilianTuning", broken);
      expect(keptTuning(pair), broken).toBeNull();
    }
    for (let i = 0; i < 10; i++) keepTuning({ ...pair, key: `p${i}` }, "left", L);
    expect(JSON.parse(store.get("airreps.huilianTuning")!)).toHaveLength(6);
    expect(keptTuning({ ...pair, key: "p9" })!("left", true)).toEqual(L);
  });
});

describe("the offer to put settings back", () => {
  const caps = parseYfyCheckDevice(new Uint8Array([0x09, 0x94, 0xad, 0x63, 0x63, 0x21, 0x00, 0x1b]));
  const payload = new Uint8Array(38).fill(0xff);
  payload.set([0x0a, 1, 0, 0, 2, 1, 0x0b, 0x0b, 1, 1, 0x30, 0, 1, 1, 1, 1, 1, 0x4b, 0x4b, 0x20, 1, 0, 1, 1]);
  /** What the owner had before the update. */
  const own = parseYfySettings(payload, caps)!;
  const before = (current: YfySettings): SettingsBackupSnapshot => ({
    format: SETTINGS_BACKUP_FORMAT,
    version: 1,
    createdAt: "2026-12-15T12:00:00.000Z",
    device: {
      chipset: "yfy",
      chipFamily: "ab157x",
      firmwareVersion: "V310.1.865.8",
      sdkVersion: null,
      modelNumber: null,
      bluetoothName: "My test buds",
    },
    settings: backupSettingsFromCurrent(current),
  });

  it("is empty when the update reset nothing, whatever the owner changes later", () => {
    const look = firstLook("a", own, "My test buds");
    expect(settingsOffer(before(own), look, own, "My test buds").reset).toEqual([]);
    const changed = { ...own, gameMode: !own.gameMode } as YfySettings;
    const offer = settingsOffer(before(own), firstLook("a", changed, "My test buds"), changed, "New name");
    expect(offer).toMatchObject({ reset: [], name: null });
  });

  it("offers only what the update reset and nobody touched since", () => {
    const after = { ...own, inEarDetection: !own.inEarDetection, gameMode: !own.gameMode } as YfySettings;
    const look = firstLook("b", after, "AirPods Pro 3");
    const all = settingsOffer(before(own), look, after, "AirPods Pro 3");
    expect(all.reset.length).toBeGreaterThan(0);
    expect(all.name).toBe("My test buds");
    // One of the two is set by hand again: that is the owner's choice now.
    const later = { ...after, gameMode: own.gameMode } as YfySettings;
    const rest = settingsOffer(before(own), firstLook("b", later, "AirPods Pro 3"), later, "AirPods Pro 3");
    expect(rest.reset.length).toBe(all.reset.length - 1);
    expect(Object.keys(rest.snapshot.settings)).not.toContain("gameMode");
  });

  it("does not offer the old name once a new one was chosen", () => {
    const look = firstLook("c", own, "AirPods Pro 3");
    expect(settingsOffer(before(own), look, own, "AirPods Pro 3").name).toBe("My test buds");
    expect(settingsOffer(before(own), look, own, "Third name").name).toBeNull();
  });
});

describe("what an HR update reset", () => {
  const saved: HrOtaRecoverySnapshot = {
    btName: "Mine",
    serial: "S1",
    serialLeft: "",
    serialRight: "",
    iconId: 3,
    eqEnable: null,
    savedAt: 1,
  };

  it("lists what is in the copy: everything else stayed as it was", () => {
    expect(hrResetItems(saved)).toEqual(["name", "serials", "icon"]);
    expect(hrResetItems({ ...saved, btName: "", serial: "", serialRight: "R2" })).toEqual(["serials", "icon"]);
    expect(hrResetItems({ ...saved, btName: "", serial: "", iconId: null, eqEnable: 0 })).toEqual(["eq"]);
  });
});

describe("the short summary on Home", () => {
  const tb = (firmwareVersion: string) =>
    ({
      id: 1,
      chipset: "yfy",
      kind: "webserial",
      settings: {},
      info: { firmwareVersion, buildInfo: [], fotaCompany: null },
    }) as unknown as Session;
  const status = (version: string, noted: Parameters<typeof firmwareStatus>[2] = null) =>
    firmwareStatus(tb(version), null, noted);

  it("names an update, and only the earbuds can say that it is installed", () => {
    expect(summaryOf(status("V310.1.865.8"))).toEqual({ installed: "865.8", recommended: "ULTRA 1.7.0", state: "update" });
    expect(summaryOf(status("V310.1.865.10.ULTRA.v1.7.0")).state).toBe("latest");
    expect(summaryOf(status("V310.1.999.1"))).toMatchObject({ recommended: null, state: "none" });
  });

  it("offers nothing where an update would erase the sounds", () => {
    // They have no build in the catalog today. This keeps one from being advertised later.
    for (const version of ["130.6.52.29", "130.6.25.10", "130.6.400.3"]) {
      expect(updatesEraseSounds(tb(version)), version).toBe(true);
      expect(summaryOf(status(version)), version).toMatchObject({ recommended: null, state: "none" });
    }
    expect(updatesEraseSounds(tb("V310.1.865.8"))).toBe(false);
  });

  it("does not push a build Studio already put on this pair, and does not call it installed", () => {
    const { recommendation } = status("31.6.505.190");
    const noted = { build: recommendation.build!, at: 1, found: false };
    expect(summaryOf(status("31.6.505.190")).state).toBe("update");
    expect(summaryOf(status("31.6.505.190", noted))).toMatchObject({ recommended: null, state: "unknown" });
  });

  it("does not take the equalizer of Bluetrum earbuds for a firmware version", () => {
    const bluetrum = (fot: object | null) =>
      ({ id: 1, chipset: "bluetrum", kind: "webserial", info: { firmwareVersion: "EQv1 (12-band)", fot } }) as unknown as Session;
    expect(firmwareStatus(bluetrum(null), null, null).reported).toBeNull();
    expect(firmwareStatus(bluetrum({ versionLabel: "v0.16 (0x0010)" }), null, null).reported).toBe("v0.16 (0x0010)");
  });
});
