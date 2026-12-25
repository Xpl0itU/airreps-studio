import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { stableDeviceKey } from "../lib/deviceKey";
import type { HrOtaRecoverySnapshot } from "../lib/hrFota";
import { SETTINGS_BACKUP_FORMAT, backupSettingsFromCurrent, type SettingsBackupSnapshot } from "../lib/settingsBackup";
import { parseYfyCheckDevice, parseYfySettings, type YfySettings } from "../lib/yfy";
import type { Session } from "../session";
import { findInstall, installedOn, rememberFound, rememberInstall } from "./installs";
import { cutOffNote, doneSide, isSamePair, parseHalfDone, sideAfter, type HalfDone } from "./secondEarbud";
import { pausedUpdateText } from "./pausedUpdate";
import type { FlashRun, RunFailure } from "./run";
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
  const text = (aftermath: RunFailure["aftermath"], side?: "left" | "right" | "both", stopped = false) =>
    pausedUpdateText({ phase: "failed", failure: { aftermath, stopped }, progress: { side } } as unknown as FlashRun);

  it("keeps saying which earbud may not start, also after Close and after Stop", () => {
    const body = "fw.paused.partlyWritten";
    for (const stopped of [false, true]) {
      expect(text("partly-written", "left", stopped)).toEqual({ title: "fw.second.cutOffLeft", body });
      expect(text("partly-written", "right", stopped)).toEqual({ title: "fw.second.cutOffRight", body });
    }
    expect(text("partly-written")).toEqual({ title: "fw.fail.title", body });
    expect(text("partly-written", "both", true)).toEqual({ title: "fw.fail.stopped", body });
  });

  it("says no more than that it is not installed where nothing is wrong with the earbuds", () => {
    for (const aftermath of ["nothing-written", "old-version-runs", "incomplete"] as const) {
      expect(text(aftermath, "left")).toEqual({ title: "fw.fail.title", body: "fw.paused.failedBody" });
    }
    expect(text("unknown").body).toBe("fw.fail.unknown");
  });
});

describe("the earbud that still waits for its turn", () => {
  const note: HalfDone = {
    state: "other-left",
    side: "left",
    sha256: "aa",
    entryId: null,
    name: "own.up",
    fileName: "own.up",
    pair: { key: "k1", product: "H2S Ultra" },
    at: 100 * HOUR,
  };
  const raw = JSON.stringify(note);

  it("is remembered over a reload, for two weeks", () => {
    expect(parseHalfDone(raw, note.at + HOUR)).toEqual(note);
    expect(parseHalfDone(raw, note.at + 15 * 24 * HOUR)).toBeNull();
    for (const broken of [null, "", "{", "{}", JSON.stringify({ ...note, side: "both" }), JSON.stringify({ ...note, pair: null })]) {
      expect(parseHalfDone(broken, note.at), String(broken)).toBeNull();
    }
  });

  it("still knows the finished side after the other one was cut off", () => {
    // Left is done. Right starts, and the connection drops.
    expect(doneSide(note, "aa")).toBe("left");
    const cutOff = { ...note, ...cutOffNote("right", doneSide(note, "aa")) };
    expect(cutOff).toMatchObject({ state: "cut-off", side: "right" });
    const kept = parseHalfDone(JSON.stringify(cutOff), note.at);
    expect(doneSide(kept, "aa")).toBe("left");
    // Right is finished: both have it, nothing is asked for any more.
    expect(sideAfter("right", doneSide(kept, "aa"))).toBeNull();
  });

  it("asks for the other side whenever that one has not got the file", () => {
    expect(sideAfter("left", undefined)).toBe("right");
    // The finished one was updated once more.
    expect(sideAfter("left", "left")).toBe("right");
    expect(cutOffNote("left", "left").otherDone).toBe(false);
    expect(doneSide({ ...note, state: "cut-off", side: "left" }, "aa")).toBeUndefined();
    // Another file makes both sides start over.
    expect(doneSide(note, "bb")).toBeUndefined();
    expect(doneSide(null, "aa")).toBeUndefined();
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
