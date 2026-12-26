import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { hrDemo, tigerBuilderDemo } from "../testing/demo";
import type { HrSession, YfySession } from "../session";
import { installUpdate, lookAfterUpdate } from "./afterUpdate";
import { FlashError } from "./flashText";
import type { InstallResult } from "./fota";
import { loadHrOtaRecovery } from "./hrRecovery";
import { loadIdentity } from "./identityGuard";
import { buildSavePeqCoefPayload, createDefaultBands } from "./peq";
import { hasResetSettings, loadPreFlashSettings, settingsResetReport } from "./postFlashSettings";
import { backupDevice, backupSettingsFromCurrent, type SettingsBackupSnapshot } from "./settingsBackup";
import { HR_KEY, IDENTITY_KEY, SETTINGS_KEY } from "./updateRecords";

let store: Map<string, string>;
beforeEach(() => {
  store = new Map();
  vi.stubGlobal("localStorage", {
    getItem: (k: string) => store.get(k) ?? null,
    setItem: (k: string, v: string) => void store.set(k, v),
    removeItem: (k: string) => void store.delete(k),
  });
});
afterEach(() => vi.unstubAllGlobals());

let nextId = 100;
const NAME = "Test pair";
const SOUND = Buffer.from(buildSavePeqCoefPayload(createDefaultBands())).toString("hex");
const DONE = async (): Promise<InstallResult> => ({ outcome: "acknowledged" });
const failing = (key: ConstructorParameters<typeof FlashError>[0]) => async () => {
  throw new FlashError(key);
};

/** One connection of the same pair. Every new one gets a higher id, as in the app. */
async function tigerBuilder(info: Partial<YfySession["info"]> = {}): Promise<YfySession> {
  const { session } = await tigerBuilderDemo();
  return {
    ...session,
    id: nextId++,
    kind: "webserial",
    info: { ...session.info, bluetoothName: NAME, serial: "TESTSERIAL01", ...info },
  };
}

async function hr(info: Partial<HrSession["info"]> = {}): Promise<HrSession> {
  const { session } = await hrDemo();
  return { ...session, id: nextId++, kind: "webserial", info: { ...session.info, bluetoothName: NAME, ...info } };
}

const snapshotOf = ({ info, settings }: YfySession): SettingsBackupSnapshot => ({
  format: "airreps-studio-backup-v1",
  version: 1,
  createdAt: "2026-12-25T00:00:00.000Z",
  device: backupDevice(info, "ab157x"),
  settings: { ...backupSettingsFromCurrent(settings), heySiri: true },
  beforeUpdate: true,
});

describe("what is stored before the install command", () => {
  it("is there before the command goes out, so a page that closes then loses nothing", async () => {
    const session = await tigerBuilder();
    const seen: string[][] = [];
    const result = await installUpdate(session, async () => {
      seen.push([...store.keys()]);
      return DONE();
    }, snapshotOf(session));
    expect(seen).toEqual([[IDENTITY_KEY, SETTINGS_KEY]]);
    expect(result).toEqual({ outcome: "acknowledged", settingsSaved: true });
  });

  it("promises no settings backup without one, or without a serial number", async () => {
    const session = await tigerBuilder();
    expect(await installUpdate(session, DONE)).toMatchObject({ settingsSaved: false });
    expect(store.has(SETTINGS_KEY)).toBe(false);
    const nameless = await tigerBuilder({ serial: null });
    expect(await installUpdate(nameless, DONE, snapshotOf(nameless))).toMatchObject({ settingsSaved: false });
  });

  it.each(["flash.commit.unknown", "flash.commit.oneOnly", "flash.commit.stuck", "flash.commit.refusedOneBattery"] as const)(
    "stays after %s: the new firmware may be running",
    async (key) => {
      const session = await tigerBuilder();
      await expect(installUpdate(session, failing(key), snapshotOf(session))).rejects.toThrow();
      expect([...store.keys()]).toEqual([IDENTITY_KEY, SETTINGS_KEY]);
    },
  );

  it.each([
    "flash.cancelled",
    "flash.commit.notSent",
    "flash.commit.refused.both",
    "flash.commit.batteryLow.both",
    // The last look at both earbuds, right before the command.
    "flash.swapped",
    "flash.unsure",
    "flash.checkFailed.left",
    "flash.noAnswer.right",
    "flash.linkDropped",
  ] as const)(
    "is what it was before after %s: nothing was installed",
    async (key) => {
      const session = await tigerBuilder();
      await expect(installUpdate(session, failing(key), snapshotOf(session))).rejects.toThrow();
      expect(store.size).toBe(0);

      // The records of an update before this one are still about that update.
      await installUpdate(session, DONE, snapshotOf(session));
      const before = new Map(store);
      await expect(installUpdate(session, failing(key), snapshotOf(session))).rejects.toThrow();
      expect(store).toEqual(before);
    },
  );

  it("covers HR earbuds in the same way", async () => {
    const session = await hr();
    await expect(installUpdate(session, failing("flash.commit.unknown"))).rejects.toThrow();
    expect([...store.keys()]).toEqual([HR_KEY]);
    store.clear();
    await expect(installUpdate(session, failing("flash.commit.notSent"))).rejects.toThrow();
    expect(store.size).toBe(0);
  });
});

describe("the first connection after an update", () => {
  it("settles what the update reset, so a rename before the Device page is opened counts", async () => {
    await installUpdate(await tigerBuilder(), DONE);
    await lookAfterUpdate(await tigerBuilder());
    expect(loadIdentity(await tigerBuilder({ bluetoothName: "My new name" }))).toBeNull();

    // The same rename, but the update did reset the name.
    await installUpdate(await tigerBuilder(), DONE);
    await lookAfterUpdate(await tigerBuilder({ bluetoothName: "cc ultimate" }));
    expect(loadIdentity(await tigerBuilder({ bluetoothName: "cc ultimate" }))).toMatchObject({ name: NAME });
  });

  it("does the same for HR earbuds", async () => {
    await installUpdate(await hr(), DONE);
    await lookAfterUpdate(await hr());
    expect(loadHrOtaRecovery(await hr({ bluetoothName: "My new name" }))).toBeNull();
  });

  it("finds the saved sounds the update removed", async () => {
    const before = await tigerBuilder();
    // Slot 1 holds a sound in the snapshot, and none on the simulated earbuds.
    const snapshot = {
      ...snapshotOf(before),
      settings: backupSettingsFromCurrent(before.settings),
      customPeqSlots: [{ slot: 1 as const, coefHex: SOUND }],
      soundCount: before.settings.eqPresetCount,
    };
    const { settingsSaved } = await installUpdate(before, DONE, snapshot);
    expect(settingsSaved).toBe(true);
    const after = await tigerBuilder();
    const report = () => settingsResetReport(loadPreFlashSettings()!.snapshot, after.settings, NAME);
    expect(hasResetSettings(report())).toBe(false);
    await lookAfterUpdate(after);
    expect(report().reset).toEqual(["savedSounds"]);
  });

  it("leaves the demo out", async () => {
    await installUpdate(await tigerBuilder(), DONE);
    const before = new Map(store);
    await lookAfterUpdate({ ...(await tigerBuilder({ bluetoothName: "cc ultimate" })), kind: "demo" });
    expect(store).toEqual(before);
  });
});
