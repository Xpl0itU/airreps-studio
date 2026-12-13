/**
 * Pre-flash settings backup & restore (Studio v1.10.0, src/lib/settingsBackup.ts)
 * end-to-end against VirtualTbDevice, using Studio's own unmodified
 * capture/restore functions — the same pattern as emulator/dspControls.test.ts
 * and emulator/customFirmware.test.ts. (Upstream's settingsBackup.test.ts
 * covers the same flow against DemoTransport mocks; this file covers it
 * against the emulator's virtual device.)
 *
 * Covered:
 *   - Backup captures the device's seeded state (BT name, Pro DSP NVKEY
 *     seeds, YFY settings, a saved custom PEQ slot) into the
 *     `airreps-studio-backup-v1` JSON format.
 *   - Restore round-trip: after mutating name + PEQ slot + chime volume +
 *     case chime through Studio's setters, restoring the backup returns
 *     every value to the backup state — verified through the device's own
 *     read paths (name records, NVKEY reads, YFY settings reads).
 *   - Guards, proven at traffic level with a recording transport:
 *       * a backup from the wrong chip family (ab1562) has its PEQ slots
 *         skipped on the ab157x device, and the whole restore issues
 *         zero write frames;
 *       * a backup whose device identity is not a YFY/TigerBuilder unit
 *         is rejected by parseSettingsBackup before any device traffic;
 *       * a backup carrying the factory name ("cc ultimate") never
 *         overwrites the device identity — no name-key writes at all —
 *         while genuine settings in the same backup still restore;
 *       * a full restore never writes a hardware-identity NVKEY
 *         (serials 0xFB01/0xFB02/0xFB17/0xFB18 are excluded from the
 *         backup format by construction).
 */
import { describe, expect, it } from "vitest";
import {
  RACE_CMD,
  RaceClient,
  RaceStreamParser,
  toHex,
  type ByteTransport,
} from "../src/lib/race";
import { YfyDevice, YFY_SUB } from "../src/lib/yfy";
import {
  PEQ_NVKEY_AB157X,
  PeqController,
  buildSavePeqCoefPayload,
  createDefaultBands,
} from "../src/lib/peq";
import {
  readChimeVolume,
  setChimeVolume,
} from "../src/lib/dspControls";
import {
  SETTINGS_BACKUP_FORMAT,
  captureYfySettingsBackup,
  parseSettingsBackup,
  restoreYfySettingsBackup,
  serializeSettingsBackup,
} from "../src/lib/settingsBackup";
import { VirtualTbDevice } from "./virtualDevice";

interface RecordedFrame {
  cmd: number;
  payload: Uint8Array;
}

/** ByteTransport wrapper that records every host→device frame (parsed). */
class RecordingTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "recording-tap";
  readonly frames: RecordedFrame[] = [];
  private parser = new RaceStreamParser();
  constructor(private readonly inner: VirtualTbDevice) {}
  get connected() {
    return this.inner.connected;
  }
  onData(cb: (c: Uint8Array) => void) {
    return this.inner.onData(cb);
  }
  onDisconnect(cb: () => void) {
    return this.inner.onDisconnect(cb);
  }
  async write(data: Uint8Array): Promise<void> {
    for (const f of this.parser.feed(data)) {
      this.frames.push({ cmd: f.cmd, payload: f.payload.slice() });
    }
    return this.inner.write(data);
  }
  async close(): Promise<void> {
    return this.inner.close();
  }
  clear(): void {
    this.frames.length = 0;
  }
}

/** Commands that mutate device state (everything else in this flow is a read/query). */
const WRITE_CMDS = new Set<number>([
  RACE_CMD.NVKEY_WRITE,
  RACE_CMD.RELAY_PASS_TO_DST, // in this flow the relay only ever carries writes
  RACE_CMD.HOSTAUDIO_MMI_SET_ENUM,
  RACE_CMD.DSP_REALTIME_ANC,
  RACE_CMD.DSP_REALTIME_PEQ,
  RACE_CMD.STORAGE_PAGE_PROGRAM,
  RACE_CMD.STORAGE_DUAL_ERASE,
]);

function isWriteFrame(f: RecordedFrame): boolean {
  if (WRITE_CMDS.has(f.cmd)) return true;
  if (f.cmd === RACE_CMD.YFY_VENDOR) {
    return (
      f.payload[0] === YFY_SUB.SET_CONFIG_LEGACY ||
      f.payload[0] === YFY_SUB.SET_SETTING
    );
  }
  return false;
}

const writeFrames = (tap: RecordingTransport) => tap.frames.filter(isWriteFrame);

const nvkeyWriteKeys = (tap: RecordingTransport) =>
  tap.frames
    .filter((f) => f.cmd === RACE_CMD.NVKEY_WRITE)
    .map((f) => f.payload[0] | (f.payload[1] << 8));

/** Hardware-identity NVKEYs a settings restore must never touch. */
const IDENTITY_NVKEYS = [0xfb01, 0xfb02, 0xfb17, 0xfb18];
const NAME_NVKEYS = [0xf203, 0xf202, 0x3901];

function setup() {
  const device = new VirtualTbDevice();
  const tap = new RecordingTransport(device);
  const race = new RaceClient(tap);
  const yfy = new YfyDevice(race);
  const peq = new PeqController(race);
  return { device, tap, race, yfy, peq };
}

describe("Settings backup & restore — VirtualTbDevice", () => {
  it("backup captures the device's seeded name, DSP NVKEYs, settings and saved PEQ slot", async () => {
    const { race, yfy, peq } = setup();
    const { info, settings } = await yfy.handshakeAndRead();
    expect(info.compatible).toBe(true);
    expect(info.bluetoothName).toBe("AirPods Pro 3"); // seeded NVKEY 0xF203

    // The device seeds the PEQ audio-path map but no coefficient slots;
    // save one through Studio's real setter so capture can read it back.
    const bands = createDefaultBands([2, 1.5, 0.5, -1, -0.5, 0.5, 1.5, 1, 0.5, 1]);
    expect(
      await peq.saveCustomSlot(1, bands, 0, { chipFamily: "ab157x" }),
    ).toBe(true);
    const storedCoef = await race.readNvkey(
      PEQ_NVKEY_AB157X.customCoefBase,
      1200,
    );
    expect(storedCoef?.length).toBeGreaterThan(0);

    const backup = await captureYfySettingsBackup(yfy, race, peq, info);

    expect(backup.format).toBe(SETTINGS_BACKUP_FORMAT);
    expect(backup.version).toBe(1);
    expect(backup.device.chipset).toBe("yfy");
    expect(backup.device.chipFamily).toBe("ab157x"); // resolved from the device's chip-name NVKEY
    expect(backup.device.firmwareVersion).toBe("V310.1.865.10");
    expect(backup.device.bluetoothName).toBe("AirPods Pro 3");

    // YFY settings straight from the device's factory settings array.
    expect(backup.settings.ancMode).toBe("anc");
    expect(backup.settings.caseChime).toBe(true); // settings[23] = 1
    expect(backup.settings.eqPresetIndex).toBe(0);
    expect(backup.settings.popupEnabled).toBe(settings.popupEnabled);

    // Pro DSP NVKEY seeds (the stock seeds virtualDevice.ts installs).
    expect(backup.dsp?.a2dpLatency).toEqual({ normalMs: 140, gameMs: 100 });
    expect(backup.dsp?.chimeVolumeLevel).toBe(13);
    expect(backup.dsp?.ancRuntimeGain).toEqual({
      ancGainDb: 0,
      passthruGainDb: 0,
    });

    // The PEQ slot in the backup is byte-for-byte what the device stores.
    expect(backup.customPeqSlots).toHaveLength(1);
    expect(backup.customPeqSlots?.[0].slot).toBe(1);
    expect(backup.customPeqSlots?.[0].coefHex).toBe(toHex(storedCoef!));

    // The JSON file form round-trips through the strict parser (the card's load path).
    expect(parseSettingsBackup(serializeSettingsBackup(backup))).toEqual(backup);
    await race.close();
  }, 60_000);

  it("restore round-trip: mutated name, PEQ slot, chime volume and case chime return to the backup state", async () => {
    const { device, tap, race, yfy, peq } = setup();
    await yfy.handshakeAndRead();
    const peer = await race.getPeerDestination();
    expect(peer).not.toBeNull();

    // --- Customize through Studio's setters, then back that state up. ---
    await yfy.setBluetoothName("Backup Buds");
    await yfy.setCaseChime(false);
    await setChimeVolume(race, peer, 9);
    const bandsA = createDefaultBands([2, 1.5, 0.5, -1, -0.5, 0.5, 1.5, 1, 0.5, 1]);
    expect(
      await peq.saveCustomSlot(1, bandsA, 0, { chipFamily: "ab157x" }),
    ).toBe(true);

    const { info } = await yfy.handshakeAndRead();
    expect(info.bluetoothName).toBe("Backup Buds"); // rename landed, read back via handshake
    const backup = await captureYfySettingsBackup(yfy, race, peq, info);
    expect(backup.device.bluetoothName).toBe("Backup Buds");
    expect(backup.settings.caseChime).toBe(false);
    expect(backup.dsp?.chimeVolumeLevel).toBe(9);
    expect(backup.customPeqSlots).toHaveLength(1);
    const backupCoefHex = backup.customPeqSlots![0].coefHex;

    // --- Mutate every backed-up value. ---
    await yfy.setBluetoothName("Mutated Buds");
    await yfy.setCaseChime(true);
    await setChimeVolume(race, peer, 3);
    const bandsB = createDefaultBands([-3, -1, 0.5, 0, 0, 0, 0, 0, 0, 2]);
    expect(
      await peq.saveCustomSlot(1, bandsB, 0, { chipFamily: "ab157x" }),
    ).toBe(true);

    // Mutation confirmed through the device's own read paths.
    const mutatedNames = await yfy.readNameRecords();
    expect(
      mutatedNames.records.every(
        (r) => r.agent === "Mutated Buds" && r.partner === "Mutated Buds",
      ),
    ).toBe(true);
    expect((await readChimeVolume(race)).level).toBe(3);
    expect((await yfy.readSettings())?.caseChime).toBe(true);
    expect(
      toHex((await race.readNvkey(PEQ_NVKEY_AB157X.customCoefBase, 1200))!),
    ).not.toBe(backupCoefHex);

    // --- Restore, recording all traffic. ---
    tap.clear();
    const res = await restoreYfySettingsBackup(backup, yfy, race, peq);
    expect(res.failed).toEqual([]);
    expect(res.bluetoothNameRestored).toBe("Backup Buds");
    expect(res.restored).toContain("Bluetooth Name");
    expect(res.restored).toContain("Custom EQ Slot 1");
    expect(res.restored).toContain("Chime volume");
    expect(res.restored).toContain("Case Chime");

    // Device state matches the backup again — through read paths only.
    const { records } = await yfy.readNameRecords();
    expect(records.length).toBeGreaterThan(0);
    expect(
      records.every(
        (r) => r.agent === "Backup Buds" && r.partner === "Backup Buds",
      ),
    ).toBe(true);
    expect((await readChimeVolume(race)).level).toBe(9);
    expect(
      toHex((await race.readNvkey(PEQ_NVKEY_AB157X.customCoefBase, 1200))!),
    ).toBe(backupCoefHex);
    expect((await yfy.readSettings())?.caseChime).toBe(false);

    // The restore really wrote (name + PEQ keys), yet never touched a
    // hardware-identity NVKEY — the backup format excludes serials by
    // construction, and the traffic proves the restore honours that.
    const writtenKeys = nvkeyWriteKeys(tap);
    expect(writtenKeys).toContain(0xf203);
    expect(writtenKeys).toContain(PEQ_NVKEY_AB157X.customCoefBase);
    for (const key of IDENTITY_NVKEYS) {
      expect(writtenKeys).not.toContain(key);
    }
    expect(device.nvkeys.get(0xfb01)).toEqual(
      new TextEncoder().encode("D499MQFGQ1"), // serial seed untouched
    );
    await race.close();
  }, 60_000);

  it("guard: an ab1562 backup's PEQ slots are skipped on the ab157x device — zero write frames", async () => {
    const { device, tap, race, yfy, peq } = setup();
    await yfy.handshakeAndRead();

    const validPeqHex = toHex(
      buildSavePeqCoefPayload(
        createDefaultBands([1, 0, 0, 0, 0, 0, 0, 0, 0, 0]),
      ),
    );
    const foreign = parseSettingsBackup(
      JSON.stringify({
        format: SETTINGS_BACKUP_FORMAT,
        version: 1,
        createdAt: "2026-12-13T12:00:00.000Z",
        device: {
          chipset: "yfy",
          chipFamily: "ab1562",
          firmwareVersion: "V152.6.22.23",
          sdkVersion: null,
          modelNumber: null,
          bluetoothName: null,
        },
        settings: {},
        customPeqSlots: [{ slot: 1, coefHex: validPeqHex }],
      }),
    );

    tap.clear();
    const res = await restoreYfySettingsBackup(foreign, yfy, race, peq);
    expect(res.failed).toEqual([]);
    expect(res.restored).toEqual([]);
    expect(res.skipped.some((s) => s.includes("chip mismatch"))).toBe(true);

    // The family rejection happens before any device write: reads only.
    expect(writeFrames(tap)).toEqual([]);
    // Device state untouched: no coef slot appeared, chime level still stock.
    expect(device.nvkeys.has(PEQ_NVKEY_AB157X.customCoefBase)).toBe(false);
    expect((await readChimeVolume(race)).level).toBe(13);
    await race.close();
  }, 60_000);

  it("guard: a backup for a different device identity is rejected at parse, before any device traffic", async () => {
    const { tap, race } = setup();
    const foreignIdentity = JSON.stringify({
      format: SETTINGS_BACKUP_FORMAT,
      version: 1,
      createdAt: "2026-12-13T12:00:00.000Z",
      device: {
        chipset: "huilian", // a different product line's identity
        chipFamily: "ab157x",
        firmwareVersion: null,
        sdkVersion: null,
        modelNumber: null,
        bluetoothName: null,
      },
      settings: {},
    });
    // The card parses a loaded file before it ever restores: rejection here
    // means the connected device is never touched at all.
    expect(() => parseSettingsBackup(foreignIdentity)).toThrow(
      /Only TigerBuilder \/ Airoha \(YFY\) backups are supported/,
    );
    expect(tap.frames).toEqual([]);
    await race.close();
  }, 60_000);

  it("guard: a factory-name backup never overwrites the device identity, while real settings still restore", async () => {
    const { tap, race, yfy, peq } = setup();
    const { settings } = await yfy.handshakeAndRead();
    expect(settings.caseChime).toBe(true);

    const factoryNameBackup = parseSettingsBackup(
      JSON.stringify({
        format: SETTINGS_BACKUP_FORMAT,
        version: 1,
        createdAt: "2026-12-13T12:00:00.000Z",
        device: {
          chipset: "yfy",
          chipFamily: "ab157x",
          firmwareVersion: "V310.1.865.10",
          sdkVersion: null,
          modelNumber: null,
          bluetoothName: "cc ultimate", // the factory default firmware installs
        },
        settings: { caseChime: false },
      }),
    );

    tap.clear();
    const res = await restoreYfySettingsBackup(factoryNameBackup, yfy, race, peq);
    expect(res.failed).toEqual([]);
    expect(res.restored).toContain("Case Chime"); // the restore really ran
    expect(res.bluetoothNameRestored).toBeNull(); // but the factory name was refused

    // No name-key writes and no relayed writes were issued at all.
    expect(
      nvkeyWriteKeys(tap).filter((k) => NAME_NVKEYS.includes(k)),
    ).toEqual([]);
    expect(
      tap.frames.filter((f) => f.cmd === RACE_CMD.RELAY_PASS_TO_DST),
    ).toEqual([]);

    const { records } = await yfy.readNameRecords();
    expect(
      records.every(
        (r) => r.agent === "AirPods Pro 3" && r.partner === "AirPods Pro 3",
      ),
    ).toBe(true);
    expect((await yfy.readSettings())?.caseChime).toBe(false);
    await race.close();
  }, 60_000);
});
