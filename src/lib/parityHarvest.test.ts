import { readFileSync } from "node:fs";
import { describe, expect, it, vi } from "vitest";
import { NVKEY_ANC_STATUS } from "./dspControls";
import { PeqController } from "./peq";
import { RaceClient } from "./race";
import {
  PARITY_HARVEST_FORMAT,
  readParityHarvestManifest,
  runParityHarvest,
} from "./parityHarvest";
import { parseSettingsBackup } from "./settingsBackup";
import { DemoTransport } from "./demo/airoha";
import { readZip } from "./zipStore";
import { YfyDevice, YFY_NVKEY } from "./yfy";

/** Small full-flash span so the simulator tests stay fast; the leg
 *  logic is identical at the real 8 MB span. */
const FAST = { fullFlashLength: 0x2000 } as const;

async function makeDevice() {
  const transport = new DemoTransport("865.8");
  const race = new RaceClient(transport);
  const yfy = new YfyDevice(race);
  const peq = new PeqController(race, "ab157x");
  const { info } = await yfy.handshakeAndRead();
  return { transport, race, yfy, peq, info };
}

async function makeDeviceNoPartner() {
  const transport = new DemoTransport("865.8");
  transport.peerConnected = false;
  const race = new RaceClient(transport);
  const yfy = new YfyDevice(race);
  const peq = new PeqController(race, "ab157x");
  const { info } = await yfy.handshakeAndRead();
  return { transport, race, yfy, peq, info };
}

describe("parity harvest (Task GO, refined by Task JA)", () => {
  it("captures snapshot, dumps both buds + full flash, exercises and reverts — verified", async () => {
    const d = await makeDevice();
    const before = await d.yfy.readSettings();
    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;

    expect(m.format).toBe(PARITY_HARVEST_FORMAT);
    expect(m.format).toBe("airreps-parity-harvest-v2");
    expect(m.evidenceOnly).toBe(true);
    expect(m.device.firmwareVersion).toBe(d.info.firmwareVersion);
    expect(m.phases.snapshot.status).toBe("ok");
    expect(m.phases.snapshot.identityRecords).toBe(13);
    expect(m.phases.dump.evidence?.format).toBe("airreps-emulator-evidence-v1");
    expect(m.phases.dump.bootRegion.status).toBe("ok");
    expect(m.partial).toBe(false);
    expect(m.errors).toEqual([]);

    // Agent full-flash leg: the injected span, hashed.
    expect(m.phases.dump.fullFlash.status).toBe("ok");
    expect(m.phases.dump.fullFlash.length).toBe(FAST.fullFlashLength);
    expect(m.phases.dump.fullFlash.sha256).toMatch(/^[0-9a-f]{64}$/);

    // Partner bud, read-only through the relay: identity, DSP state and
    // all four flash legs captured.
    expect(m.phases.partner.status).toBe("ok");
    expect(m.phases.partner.peer).not.toBeNull();
    expect(m.phases.partner.identityRecords).toBe(13);
    expect(m.phases.partner.dsp).not.toBeNull();
    expect(m.phases.partner.dsp?.peqCustomSlots).toHaveLength(4);
    expect(m.phases.partner.legs.bootRegion.status).toBe("ok");
    expect(m.phases.partner.legs.bootRegion.length).toBe(0x14000);
    expect(m.phases.partner.legs.nvdmArea.status).toBe("ok");
    expect(m.phases.partner.legs.nvdmArea.length).toBe(0x20000);
    expect(m.phases.partner.legs.nvdmArea0.status).toBe("ok");
    expect(m.phases.partner.legs.nvdmArea0.length).toBe(0x10000);
    expect(m.phases.partner.legs.fullFlash.status).toBe("ok");
    expect(m.phases.partner.legs.fullFlash.length).toBe(FAST.fullFlashLength);

    // ANC cycled through every mode other than the baseline, plus the
    // EQ preset step; every step observed the value it set.
    const ancSteps = m.phases.exercise.steps.filter((s) => s.item === "ancMode");
    expect(ancSteps.length).toBe(3);
    for (const s of ancSteps) expect(s.observed).toBe(s.to);
    expect(m.phases.exercise.steps.some((s) => s.item === "eqPresetIndex")).toBe(true);

    // Stream-state probes bracket the ANC cycle: before, exactly one
    // per cycled mode in the designed cycle order, and after the
    // revert. The cycle by design visits every mode OTHER than the
    // baseline (the baseline mode is never set, so it gets no probe);
    // the expected sequence is derived from the baseline read above,
    // so a dropped, duplicated or reordered mode fails this test.
    const points = m.phases.streamState.map((s) => s.point);
    const cycleOrder = ["off", "anc", "transparency", "adaptive"];
    const expectedPoints = [
      "before-cycle",
      ...cycleOrder
        .filter((mode) => mode !== before?.ancMode)
        .map((mode) => `mode:${mode}`),
      "after-revert",
    ];
    expect(points).toEqual(expectedPoints);
    expect(m.phases.streamState.length).toBe(ancSteps.length + 2);
    const marks = m.phases.streamState.map((s) => s.packetLogEntries);
    expect([...marks].sort((a, b) => a - b)).toEqual(marks);

    // Revert ran and every exercised item verified back at baseline.
    expect(m.phases.revert.attempted).toBe(true);
    expect(m.phases.revert.verifiedAll).toBe(true);
    const after = await d.yfy.readSettings();
    expect(after?.ancMode).toBe(before?.ancMode);
    expect(after?.eqPresetIndex).toBe(before?.eqPresetIndex);
    expect(after?.caseChime).toBe(before?.caseChime);
    expect(after?.gameMode).toBe(before?.gameMode);

    // Bundle shape: manifest + baseline/after snapshots + blobs.
    const files = readZip(result.bundle);
    for (const name of [
      "manifest.json",
      "settings-baseline.json",
      "settings-after-revert.json",
      "identity.json",
      "battery.json",
      "packet-log.json",
      "stream-state.json",
      "emulator-evidence.zip",
      "flash-boot-region_0x00000-0x14000.bin",
      "flash-full_0x000000-0x002000.bin",
      "partner-identity.json",
      "partner-dsp.json",
      "partner-flash-boot-region_0x00000-0x14000.bin",
      "partner-flash-nvdm-area_0x408000-0x428000.bin",
      "partner-flash-nvdm-area0_0x7F0000-0x800000.bin",
      "partner-flash-full_0x000000-0x002000.bin",
    ]) {
      expect(files.has(name), name).toBe(true);
    }
    expect(files.get("flash-full_0x000000-0x002000.bin")?.length).toBe(FAST.fullFlashLength);
    expect(readParityHarvestManifest(result.bundle)).toEqual(m);
    const baseline = parseSettingsBackup(
      new TextDecoder().decode(files.get("settings-baseline.json")!),
    );
    expect(baseline.settings.ancMode).toBe(before?.ancMode);
    const identity = JSON.parse(new TextDecoder().decode(files.get("identity.json")!)) as Array<{
      id: string;
      hex: string | null;
    }>;
    expect(identity.map((r) => r.id)).toContain("serial");
    expect(identity.find((r) => r.id === "fwVersion")?.hex).toBeTruthy();
    const partnerIdentity = JSON.parse(
      new TextDecoder().decode(files.get("partner-identity.json")!),
    ) as Array<{ id: string; hex: string | null }>;
    expect(partnerIdentity).toHaveLength(13);
    expect(partnerIdentity.find((r) => r.id === "fwVersion")?.hex).toBeTruthy();
    const streamState = JSON.parse(new TextDecoder().decode(files.get("stream-state.json")!)) as Array<{
      point: string;
    }>;
    expect(streamState.map((s) => s.point)).toEqual(points);
    await d.race.close();
    // Long: the simulated dump reads page-by-page.
  }, 300_000);

  it("records no-partner and still completes when the partner is absent", async () => {
    const d = await makeDeviceNoPartner();
    const before = await d.yfy.readSettings();
    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;
    expect(m.phases.partner.status).toBe("no-partner");
    expect(m.phases.partner.peer).toBeNull();
    expect(m.phases.partner.identityRecords).toBe(0);
    expect(m.phases.partner.legs.fullFlash.status).toBe("skipped");
    // The agent harvest is unaffected, and an absent partner is a
    // recorded state, not an error.
    expect(m.phases.dump.fullFlash.status).toBe("ok");
    expect(m.errors).toEqual([]);
    expect(m.partial).toBe(false);
    expect(m.phases.revert.verifiedAll).toBe(true);
    const files = readZip(result.bundle);
    expect(files.has("partner-identity.json")).toBe(false);
    const after = await d.yfy.readSettings();
    expect(after?.ancMode).toBe(before?.ancMode);
    await d.race.close();
  }, 300_000);

  it("records failed partner flash legs when the relay refuses storage reads", async () => {
    const d = await makeDevice();
    vi.spyOn(d.race, "relayRaceFrame").mockRejectedValue(new Error("relay down (injected)"));
    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;
    // Relayed NVKEY reads use a different path and still land.
    expect(m.phases.partner.identityRecords).toBe(13);
    expect(m.phases.partner.dsp).not.toBeNull();
    // Every partner flash leg failed into the manifest; the bundle and
    // the agent legs are intact and the run is marked partial.
    for (const leg of Object.values(m.phases.partner.legs)) {
      expect(leg.status).toBe("failed");
      expect(leg.error).toBeTruthy();
    }
    expect(m.phases.partner.status).toBe("partial");
    expect(m.partial).toBe(true);
    expect(m.errors.some((e) => e.startsWith("partner dump"))).toBe(true);
    expect(m.phases.dump.fullFlash.status).toBe("ok");
    expect(m.phases.revert.verifiedAll).toBe(true);
    await d.race.close();
  }, 300_000);

  it("tolerates a silent ANC status key in the stream-state probes", async () => {
    const d = await makeDevice();
    d.transport.silentNvkeyReads.add(NVKEY_ANC_STATUS);
    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;
    expect(m.phases.streamState.length).toBeGreaterThan(0);
    for (const s of m.phases.streamState) {
      expect(s.ancStatusHex).toBeNull();
      expect(s.ancRuntimeGain).toBeNull();
    }
    expect(m.phases.revert.verifiedAll).toBe(true);
    await d.race.close();
  }, 300_000);

  it("reverts even when an exercise step fails mid-cycle", async () => {
    const d = await makeDevice();
    const before = await d.yfy.readSettings();
    let calls = 0;
    const original = d.yfy.setAncMode.bind(d.yfy);
    vi.spyOn(d.yfy, "setAncMode").mockImplementation(async (mode) => {
      calls += 1;
      if (calls === 2) throw new Error("injected mid-cycle failure");
      return original(mode);
    });

    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;
    expect(m.partial).toBe(true);
    expect(m.phases.exercise.steps.some((s) => s.status === "failed")).toBe(true);
    expect(m.phases.revert.attempted).toBe(true);
    expect(m.phases.revert.verifiedAll).toBe(true);
    // The stream-state trail still closes with the after-revert probe.
    expect(m.phases.streamState[m.phases.streamState.length - 1]?.point).toBe("after-revert");
    const after = await d.yfy.readSettings();
    expect(after?.ancMode).toBe(before?.ancMode);
    await d.race.close();
  }, 300_000);

  it("changes nothing when aborted before the exercise phase", async () => {
    const d = await makeDevice();
    const before = await d.yfy.readSettings();
    const ctrl = new AbortController();
    ctrl.abort();
    const result = await runParityHarvest(d, { signal: ctrl.signal, ...FAST });
    const m = result.manifest;
    expect(m.partial).toBe(true);
    expect(m.phases.exercise.skipped).toBe(true);
    expect(m.phases.revert.attempted).toBe(false);
    const after = await d.yfy.readSettings();
    expect(after?.ancMode).toBe(before?.ancMode);
    await d.race.close();
  });

  it("retries a transient page drop and still captures every leg in full", async () => {
    const d = await makeDevice();
    // One page of the boot region loses its first reply — the shape a
    // real link produces sooner or later in a ~68,000-page harvest.
    d.transport.dropStorageReads.set(0x1000, 1);
    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;
    expect(m.errors).toEqual([]);
    expect(m.partial).toBe(false);
    expect(m.phases.dump.bootRegion.status).toBe("ok");
    expect(m.phases.dump.fullFlash.status).toBe("ok");
    expect(m.phases.partner.status).toBe("ok");
    expect(m.phases.revert.verifiedAll).toBe(true);
    await d.race.close();
  }, 300_000);

  it("keeps the partial bytes of a full-flash leg that fails mid-way", async () => {
    const d = await makeDevice();
    // The page at 0x20000 never answers, however often it is asked.
    d.transport.dropStorageReads.set(0x20000, 99);
    const result = await runParityHarvest(d, { fullFlashLength: 0x40000 });
    const m = result.manifest;
    const leg = m.phases.dump.fullFlash;
    expect(leg.status).toBe("failed");
    expect(leg.length).toBe(0x20000);
    expect(leg.file).toBe("flash-full_0x000000-0x020000.bin.partial");
    expect(leg.error).toContain("partial capture kept");
    const files = readZip(result.bundle);
    const kept = files.get(leg.file!);
    expect(kept?.length).toBe(0x20000);
    const digest = await crypto.subtle.digest("SHA-256", kept! as BufferSource);
    const hex = Array.from(new Uint8Array(digest), (b) => b.toString(16).padStart(2, "0")).join("");
    expect(leg.sha256).toBe(hex);
    // The rest of the harvest is intact and the run says it is partial.
    expect(m.partial).toBe(true);
    expect(m.phases.dump.bootRegion.status).toBe("ok");
    expect(m.phases.revert.verifiedAll).toBe(true);
    await d.race.close();
  }, 300_000);

  it("keeps dump page traffic out of the packet log and counts it in the manifest", async () => {
    const d = await makeDevice();
    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;
    // The page reads happened (the legs are captured) but their frames
    // did not consume the retained log; the count says how many went by.
    expect(m.phases.dump.fullFlash.status).toBe("ok");
    expect(m.packetLog.dumpOmitted).toBeGreaterThan(0);
    const files = readZip(result.bundle);
    const log = JSON.parse(new TextDecoder().decode(files.get("packet-log.json")!)) as unknown[];
    expect(log.length).toBe(m.packetLog.retained);
    // The stream-state marks index into the retained log, so its last
    // mark is the retained length itself — the ANC-cycle traffic the
    // probes segment is in this log, not crowded out by page reads.
    const last = m.phases.streamState[m.phases.streamState.length - 1];
    expect(last.packetLogEntries).toBe(m.packetLog.retained);
    await d.race.close();
  }, 300_000);

  it("counts only the identity records that were actually read", async () => {
    const d = await makeDevice();
    // The user-config record's read is never answered, on either bud.
    d.transport.silentNvkeyReads.add(YFY_NVKEY.USER_CONFIG);
    const result = await runParityHarvest(d, FAST);
    const m = result.manifest;
    expect(m.phases.snapshot.identityRecords).toBe(12);
    expect(m.phases.partner.identityRecords).toBe(12);
    // The record is still listed in identity.json — as not captured.
    const files = readZip(result.bundle);
    const identity = JSON.parse(new TextDecoder().decode(files.get("identity.json")!)) as Array<{
      id: string;
      hex: string | null;
    }>;
    expect(identity).toHaveLength(13);
    expect(identity.find((r) => r.id === "userConfig")?.hex).toBeNull();
    await d.race.close();
  }, 300_000);

  it("skips the partner phase when aborted after the agent dump", async () => {
    const d = await makeDevice();
    const ctrl = new AbortController();
    const result = await runParityHarvest(d, {
      ...FAST,
      signal: ctrl.signal,
      onProgress: (phase) => {
        if (phase === "partner") ctrl.abort();
      },
    });
    const m = result.manifest;
    expect(m.phases.partner.status).toBe("partial");
    expect(m.errors.some((e) => e.includes("aborted before the partner"))).toBe(true);
    const files = readZip(result.bundle);
    expect(files.has("partner-identity.json")).toBe(false);
    expect(m.phases.dump.fullFlash.status).toBe("ok");
    await d.race.close();
  }, 300_000);

  it("has no firmware-write path (structural)", () => {
    const src = readFileSync(new URL("./parityHarvest.ts", import.meta.url), "utf8");
    expect(src).not.toMatch(/writeNvkey/);
    expect(src).not.toMatch(/NVKEY_WRITE|buildWriteNvkeyFrame/);
    expect(src).not.toMatch(/from "\.\/(fota|hrFota|bluetrumFota|flashGates)"/);
    expect(src).not.toMatch(/STORAGE_PAGE_PROGRAM|STORAGE_DUAL_ERASE|STORAGE_.*WRITE/);
    expect(src).not.toMatch(/eraseFlash|programFlash/);
    // The partner is reached only through the read paths: relayed NVKEY
    // reads and the dumper's page reads. No generic relay send (which
    // could carry a write frame) is referenced at all.
    expect(src).not.toMatch(/relayFrame\(/);
    expect(src).not.toMatch(/writeCustomNvkey|setSerial/);
  });
});
