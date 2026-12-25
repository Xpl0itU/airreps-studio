import { afterEach, describe, expect, it, vi } from "vitest";
import {
  buildSavePeqCoefPayload,
  createDefaultBands,
  findPeqGroupIndex,
  PEQ_NVKEY_AB157X as MAP,
  PeqController,
  upsertPeqSubsetNvkey,
} from "./peq";
import { capturePreFlashSettings } from "./postFlashSettings";
import { type ByteTransport, buildRaceFrame, RACE_CMD, RACE_TYPE_RESPONSE, RaceClient } from "./race";
import {
  captureYfySettingsBackup,
  parseSettingsBackup,
  readSavedSounds,
  restoreYfySettingsBackup,
  serializeSettingsBackup,
  type PeqSlot,
  type SettingsBackupSnapshot,
} from "./settingsBackup";
import { saying } from "./testing/flashLines";
import { DemoTransport } from "./demo/airoha";
import { YfyDevice } from "./yfy";

const curve = (bass: number) => createDefaultBands([bass, 0, 0, 0, 0, 0, 0, 0, 0, 0]);
const coefKey = (slot: PeqSlot) => MAP.customCoefBase + slot - 1;

/** The list of sounds as an update writes it: only those of the maker. */
function makerList(count: number): Uint8Array {
  let list: Uint8Array | null = null;
  for (let i = 0; i < count; i++) list = upsertPeqSubsetNvkey(list, MAP.coefBase + i).bytes;
  return list!;
}

const opened: RaceClient[] = [];
afterEach(async () => {
  vi.restoreAllMocks();
  for (const race of opened.splice(0)) await race.close();
});

/** A Pro 3 V7 TB as its problem reports show it: five sounds of the maker, then the slots. */
async function connect() {
  const buds = new DemoTransport("865.10-ultra");
  const race = new RaceClient(buds);
  opened.push(race);
  const yfy = new YfyDevice(race);
  const peq = new PeqController(race, "ab157x");
  const { info, settings } = await yfy.handshakeAndRead();
  const update = (makerSounds = 5) => {
    for (const records of [buds.nvkeys, buds.peerNvkeys]) {
      records.set(MAP.groupBase, makerList(makerSounds));
      for (const slot of [1, 2, 3, 4] as const) records.delete(coefKey(slot));
    }
  };
  update();
  return { buds, race, yfy, peq, info, settings, update };
}
type Pair = Awaited<ReturnType<typeof connect>>;

/** Slots 1 to 3 saved, and the sound of one of them on. */
async function withSavedSounds(on: PeqSlot): Promise<Pair & { backup: SettingsBackupSnapshot }> {
  const pair = await connect();
  const { peq, yfy } = pair;
  for (const slot of [1, 2, 3]) await peq.saveCustomSlot(slot, curve(slot));
  const settings = await yfy.setEqPreset(4 + on);
  expect(settings.eqPresetIndex).toBe(4 + on);
  const backup = await capturePreFlashSettings({ ...pair, settings });
  // The rest of the settings is not what these tests are about.
  backup.settings = { eqPresetIndex: backup.settings.eqPresetIndex };
  backup.device.bluetoothName = null;
  return { ...pair, settings, backup };
}

const restore = ({ yfy, race, peq }: Pair, backup: SettingsBackupSnapshot) =>
  restoreYfySettingsBackup(parseSettingsBackup(serializeSettingsBackup(backup)), yfy, race, peq);

/** Which record the preset that is on now plays. */
async function playing({ yfy, buds }: Pair): Promise<number | null> {
  const group = (await yfy.readSettings())!.eqPresetIndex + 1;
  const list = buds.nvkeys.get(MAP.groupBase)!;
  for (let key = MAP.coefBase; key < MAP.coefBase + 32; key++) {
    if (findPeqGroupIndex(list, key) === group) return key;
  }
  return null;
}

const reasons = (result: Awaited<ReturnType<typeof restore>>) =>
  result.items.filter((item) => item.why).map((item) => [item.text.key, item.outcome, item.why!.text.key]);

describe("the backup before an update", () => {
  it("holds the saved sounds and which of them was on", async () => {
    const { backup } = await withSavedSounds(3);
    expect(backup.customPeqSlots?.map((s) => s.slot)).toEqual([1, 2, 3]);
    expect(backup).toMatchObject({ activeSlot: 3, beforeUpdate: true });
    expect(backup.soundsNotRead).toBeUndefined();
    expect(parseSettingsBackup(serializeSettingsBackup(backup))).toEqual(backup);
  });

  it("reads and never writes", async () => {
    const pair = await connect();
    await pair.peq.saveCustomSlot(2, curve(2));
    const write = vi.spyOn(pair.race, "writeNvkey");
    const relay = vi.spyOn(pair.race, "relayFrame");
    const before = new Map(pair.buds.nvkeys);
    await capturePreFlashSettings(pair);
    expect(write).not.toHaveBeenCalled();
    expect(relay).not.toHaveBeenCalled();
    expect(pair.buds.nvkeys).toEqual(before);
  });

  it("leaves out a record that is not on the earbuds' list of sounds", async () => {
    const pair = await connect();
    pair.buds.nvkeys.set(coefKey(1), buildSavePeqCoefPayload(curve(9)));
    const backup = await capturePreFlashSettings(pair);
    expect(backup.customPeqSlots).toBeUndefined();
    expect(backup.activeSlot).toBeUndefined();
  });

  it("tells a slot without a sound from a slot that did not answer", async () => {
    const pair = await connect();
    await pair.peq.saveCustomSlot(1, curve(1));
    await pair.peq.saveCustomSlot(2, curve(2));
    // Slot 2 is still on the list, but its record is gone.
    pair.buds.nvkeys.delete(coefKey(2));
    const empty = await capturePreFlashSettings(pair);
    expect(empty.customPeqSlots?.map((s) => s.slot)).toEqual([1]);
    expect(empty.soundsNotRead).toBeUndefined();

    const read = pair.race.readNvkey.bind(pair.race);
    vi.spyOn(pair.race, "readNvkey").mockImplementation((key, ms) =>
      key === coefKey(2) ? Promise.reject(new Error("Timeout")) : read(key, ms),
    );
    const silent = await capturePreFlashSettings(pair);
    expect(silent.customPeqSlots?.map((s) => s.slot)).toEqual([1]);
    expect(silent.soundsNotRead).toBe(true);
  });

  it("never holds the update up when the earbuds stay silent", async () => {
    const { race, settings } = await connect();
    const read = vi
      .spyOn(race, "readNvkey")
      .mockImplementation((_, ms = 0) => new Promise((_ok, fail) => setTimeout(() => fail(new Error("Timeout")), ms)));
    const from = Date.now();
    const sounds = await readSavedSounds(race, "ab157x", settings, from + 300);
    expect(Date.now() - from).toBeLessThan(1000);
    // A timer may go off a moment early, which leaves room for one more read of a millisecond.
    expect(read.mock.calls.length).toBeLessThanOrEqual(2);
    expect(sounds).toEqual({ soundCount: settings.eqPresetCount, soundsNotRead: true });
  });
});

describe("earbuds that answer late", () => {
  afterEach(() => vi.useRealTimers());

  it.each([800, 1300, 2500])("do not hold the update up for more than five seconds (%i ms each)", async (delay) => {
    const { info, settings } = await connect();
    vi.useFakeTimers();
    const listeners = new Set<(chunk: Uint8Array) => void>();
    let answeredAt = 0;
    // Answers in order, and a link that is slow stays slow.
    const link: ByteTransport = {
      kind: "webserial",
      name: "slow",
      connected: true,
      onData: (listener) => (listeners.add(listener), () => listeners.delete(listener)),
      onDisconnect: () => () => {},
      close: async () => {},
      write: async (frame) => {
        const command = frame[4] | (frame[5] << 8);
        if (command !== RACE_CMD.NVKEY_READ) return;
        answeredAt = Math.max(answeredAt, Date.now()) + delay;
        const reply = buildRaceFrame(command, new Uint8Array([2, 0, 1, 1]), RACE_TYPE_RESPONSE);
        setTimeout(() => listeners.forEach((listener) => listener(reply)), answeredAt - Date.now());
      },
    };
    const race = new RaceClient(link);
    const from = Date.now();
    let took: number | null = null;
    void capturePreFlashSettings({ race, peq: new PeqController(race), info, settings })
      // What the update asks next goes out only when no read is left on the way.
      .then(() => race.request(buildRaceFrame(RACE_CMD.RELAY_GET_AVA_DST), () => false, 1).catch(() => {}))
      .then(() => (took = Date.now() - from));
    await vi.advanceTimersByTimeAsync(20_000);
    expect(took).toBeLessThanOrEqual(5001);
  });
});

describe("cancelling while the sounds are read", () => {
  it("stops at once, before any update command", async () => {
    const pair = await connect();
    const silent = vi.spyOn(pair.race, "readNvkey").mockImplementation(() => new Promise(() => {}));
    const stop = new AbortController();
    const capture = capturePreFlashSettings(pair, stop.signal);
    stop.abort();
    await expect(capture).rejects.toEqual(saying("flash.cancelledEarly"));
    const asked = silent.mock.calls.length;
    await expect(capturePreFlashSettings(pair, stop.signal)).rejects.toEqual(saying("flash.cancelledEarly"));
    expect(silent.mock.calls.length).toBe(asked);
  });
});

describe("putting saved sounds back after an update", () => {
  it("restores every slot on both earbuds and turns the right one on", async () => {
    const pair = await withSavedSounds(3);
    const { buds, backup, update, yfy } = pair;
    const before = [1, 2, 3].map((slot) => buds.nvkeys.get(coefKey(slot as PeqSlot)));
    update();
    await yfy.setEqPreset(0);

    const result = await restore(pair, backup);
    expect(reasons(result)).toEqual([]);
    expect(result.restored).toEqual([
      "Custom EQ Slot 1",
      "Custom EQ Slot 2",
      "Custom EQ Slot 3",
      "Active EQ Preset",
    ]);
    for (const records of [buds.nvkeys, buds.peerNvkeys]) {
      expect([1, 2, 3].map((slot) => records.get(coefKey(slot as PeqSlot)))).toEqual(before);
    }
    expect(await playing(pair)).toBe(coefKey(3));
  });

  it("follows the slot when the new firmware brings another number of its own sounds", async () => {
    for (const makerSounds of [3, 6]) {
      const pair = await withSavedSounds(1);
      pair.update(makerSounds);
      await pair.yfy.setEqPreset(0);
      const result = await restore(pair, pair.backup);
      expect(reasons(result)).toEqual([]);
      expect(result.settings.eqPresetIndex).toBe(makerSounds);
      expect(await playing(pair)).toBe(coefKey(1));
    }
  });

  it("does not turn on a sound of the maker in place of one that was not backed up", async () => {
    const pair = await withSavedSounds(1);
    const { backup, update, yfy } = pair;
    delete backup.customPeqSlots;
    backup.soundsNotRead = true;
    // Six sounds now: the old number of the owner's sound belongs to one of the maker.
    update(6);
    await yfy.setEqPreset(2);
    const result = await restore(pair, backup);
    expect(result.settings.eqPresetIndex).toBe(2);
    expect(result.restored).toEqual([]);
    expect(reasons(result)).toEqual([
      ["flash.setting.sounds", "skipped", "flash.restore.notInBackup"],
      ["flash.setting.activeSound", "skipped", "flash.restore.soundGone"],
    ]);
  });

  it("leaves a sound alone that the owner saved after the update", async () => {
    const pair = await withSavedSounds(1);
    const { backup, buds, peq, update } = pair;
    update();
    await peq.saveCustomSlot(1, curve(-6));
    const newer = buds.nvkeys.get(coefKey(1));
    const result = await restore(pair, backup);
    expect(buds.nvkeys.get(coefKey(1))).toEqual(newer);
    expect(reasons(result)).toEqual([
      ["flash.setting.slot", "skipped", "flash.restore.slotUsed"],
      ["flash.setting.activeSound", "skipped", "flash.restore.soundGone"],
    ]);
    expect(result.restored).toEqual(["Custom EQ Slot 2", "Custom EQ Slot 3"]);

    // A backup the owner made and picked is put back as it is.
    delete backup.beforeUpdate;
    await restore(pair, backup);
    expect(buds.nvkeys.get(coefKey(1))).not.toEqual(newer);
  });

  it("never writes over a sound it could not read", async () => {
    const pair = await withSavedSounds(1);
    const { backup, buds, peq, race, update } = pair;
    update();
    await peq.saveCustomSlot(1, curve(-6));
    const newer = buds.nvkeys.get(coefKey(1));
    const read = race.readNvkey.bind(race);
    let lost = 1;
    const readNvkey = vi.spyOn(race, "readNvkey").mockImplementation((key, ms) =>
      key === coefKey(1) && lost-- > 0 ? Promise.reject(new Error("Timeout")) : read(key, ms),
    );
    // One lost reply: asked again, and the newer sound stays.
    expect(reasons(await restore(pair, backup))[0]).toEqual([
      "flash.setting.slot",
      "skipped",
      "flash.restore.slotUsed",
    ]);
    // No reply at all: nothing is written there either.
    lost = Infinity;
    const silent = await restore(pair, backup);
    expect(reasons(silent)[0]).toEqual(["flash.setting.slot", "failed", "flash.restore.unconfirmed"]);
    expect(silent.missingSlots).toEqual([1]);
    readNvkey.mockRestore();
    expect(buds.nvkeys.get(coefKey(1))).toEqual(newer);
  });

  it("writes over a record the update left there, which is on no list", async () => {
    const pair = await withSavedSounds(1);
    const { backup, buds, update } = pair;
    const saved = buds.nvkeys.get(coefKey(1));
    update();
    buds.nvkeys.set(coefKey(1), buildSavePeqCoefPayload(curve(9)));
    const result = await restore(pair, backup);
    expect(reasons(result)).toEqual([]);
    expect(buds.nvkeys.get(coefKey(1))).toEqual(saved);
  });
});

describe("what counts as restored", () => {
  it("is not a sound the earbuds confirmed but did not keep", async () => {
    const pair = await withSavedSounds(1);
    pair.update();
    vi.spyOn(pair.race, "writeNvkey").mockResolvedValue(true);
    const result = await restore(pair, pair.backup);
    expect(result.restored).toEqual([]);
    expect(result.failed.map((f) => f.item)).toEqual(["Custom EQ Slot 1", "Custom EQ Slot 2", "Custom EQ Slot 3"]);
    expect(reasons(result)[0]).toEqual(["flash.setting.slot", "failed", "flash.restore.notKept"]);
  });

  it("is not a sound the other earbud does not report back", async () => {
    const pair = await withSavedSounds(1);
    const { backup, buds, race, update, yfy } = pair;
    update();
    await yfy.setEqPreset(0);
    const relay = race.relayFrame.bind(race);
    vi.spyOn(race, "relayFrame").mockImplementation(async (...args) => {
      const reply = await relay(...args);
      buds.peerNvkeys.delete(coefKey(2));
      return reply;
    });
    const result = await restore(pair, backup);
    expect(result.restored).toEqual(["Custom EQ Slot 1", "Custom EQ Slot 3", "Active EQ Preset"]);
    expect(reasons(result)).toEqual([["flash.setting.slot", "failed", "flash.restore.notKept"]]);
  });

  it("is not a setting the earbuds report unchanged after the write", async () => {
    const pair = await connect();
    const { yfy, race, peq, info, settings } = pair;
    const backup = await captureYfySettingsBackup(yfy, race, peq, info);
    backup.settings = { gameMode: !settings.gameMode, caseChime: settings.caseChime, pressSpeed: 2, holdDuration: 2 };
    delete backup.dsp;
    backup.device.bluetoothName = null;
    vi.spyOn(yfy, "setGameMode").mockResolvedValue(settings);
    const result = await restore(pair, backup);
    expect(result.items.map((item) => [item.message, item.outcome])).toEqual([
      ["Case Chime", "unchanged"],
      ["Game Mode", "failed"],
      ["Press Timing", "restored"],
    ]);
    expect(result.failed).toEqual([{ item: "Game Mode", error: expect.stringContaining("did not keep") }]);
  });

  it("says when the firmware has no such setting", async () => {
    const pair = await connect();
    const { yfy, race, peq, info } = pair;
    const backup = await captureYfySettingsBackup(yfy, race, peq, info);
    backup.settings = { gameMode: true };
    delete backup.dsp;
    backup.device.bluetoothName = null;
    const read = yfy.readSettings.bind(yfy);
    vi.spyOn(yfy, "readSettings").mockImplementation(async () => {
      const now = await read();
      return now && { ...now, gameModeSupported: false };
    });
    const result = await restore(pair, backup);
    expect(reasons(result)).toEqual([["flash.setting.gameMode", "skipped", "flash.restore.notOffered"]]);
    expect(result.skipped).toEqual(["Game Mode"]);
  });

  it("stops with a plain reason when the earbuds disconnect", async () => {
    const pair = await withSavedSounds(1);
    pair.update();
    vi.spyOn(pair.race, "writeNvkey").mockImplementation(async () => {
      await pair.buds.close();
      throw new Error("Disconnected");
    });
    await expect(restore(pair, pair.backup)).rejects.toMatchObject({
      text: { key: "flash.restore.disconnected" },
    });
  });
});

describe("reading a backup file", () => {
  const file = (change: object = {}) =>
    JSON.stringify({
      format: "airreps-studio-backup-v1",
      version: 1,
      createdAt: "2026-12-13T12:00:00.000Z",
      device: { chipset: "yfy", chipFamily: "ab157x", bluetoothName: null },
      settings: {},
      ...change,
    });

  it.each([
    ["a photo", "GIF89a", "flash.backup.otherFile"],
    ["a backup that was not saved completely", file().slice(0, 90), "flash.backup.incomplete"],
    ["another list", "[]", "flash.backup.otherFile"],
    ["another app's file", JSON.stringify({ format: "x" }), "flash.backup.otherFile"],
    ["other earbuds", file({ device: { chipset: "huilian" } }), "flash.backup.otherFamily"],
    ["a broken value", file({ settings: { gameMode: "yes" } }), "flash.backup.damaged"],
    ["a slot that does not exist", file({ activeSlot: 7 }), "flash.backup.damaged"],
  ])("explains %s in the owner's language and keeps the cause for the log", (_, text, key) => {
    let error: unknown;
    try {
      parseSettingsBackup(text);
    } catch (e) {
      error = e;
    }
    expect(error).toMatchObject({ text: { key }, message: expect.stringMatching(/\(.+\)$/) });
  });

  it("still reads a backup from an older version of Studio", () => {
    expect(parseSettingsBackup(file())).toMatchObject({ settings: {} });
    expect(parseSettingsBackup(file()).activeSlot).toBeUndefined();
  });
});
