import { readFileSync } from "node:fs";
import { describe, expect, it, vi } from "vitest";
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
import { YfyDevice } from "./yfy";

async function makeDevice() {
  const transport = new DemoTransport("865.8");
  const race = new RaceClient(transport);
  const yfy = new YfyDevice(race);
  const peq = new PeqController(race, "ab157x");
  const { info } = await yfy.handshakeAndRead();
  return { transport, race, yfy, peq, info };
}

describe("parity harvest (Task GO)", () => {
  it("captures snapshot, dumps, exercises and reverts — verified", async () => {
    const d = await makeDevice();
    const before = await d.yfy.readSettings();
    const result = await runParityHarvest(d);
    const m = result.manifest;

    expect(m.format).toBe(PARITY_HARVEST_FORMAT);
    expect(m.evidenceOnly).toBe(true);
    expect(m.device.firmwareVersion).toBe(d.info.firmwareVersion);
    expect(m.phases.snapshot.status).toBe("ok");
    expect(m.phases.snapshot.identityRecords).toBe(13);
    expect(m.phases.dump.evidence?.format).toBe("airreps-emulator-evidence-v1");
    expect(m.phases.dump.bootRegion.status).toBe("ok");
    expect(m.partial).toBe(false);
    expect(m.errors).toEqual([]);

    // ANC cycled through every mode other than the baseline, plus the
    // EQ preset step; every step observed the value it set.
    const ancSteps = m.phases.exercise.steps.filter((s) => s.item === "ancMode");
    expect(ancSteps.length).toBe(3);
    for (const s of ancSteps) expect(s.observed).toBe(s.to);
    expect(m.phases.exercise.steps.some((s) => s.item === "eqPresetIndex")).toBe(true);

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
      "emulator-evidence.zip",
      "flash-boot-region_0x00000-0x14000.bin",
    ]) {
      expect(files.has(name), name).toBe(true);
    }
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
    await d.race.close();
    // Long: the simulated dump reads page-by-page.
  }, 180_000);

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

    const result = await runParityHarvest(d);
    const m = result.manifest;
    expect(m.partial).toBe(true);
    expect(m.phases.exercise.steps.some((s) => s.status === "failed")).toBe(true);
    expect(m.phases.revert.attempted).toBe(true);
    expect(m.phases.revert.verifiedAll).toBe(true);
    const after = await d.yfy.readSettings();
    expect(after?.ancMode).toBe(before?.ancMode);
    await d.race.close();
  }, 180_000);

  it("changes nothing when aborted before the exercise phase", async () => {
    const d = await makeDevice();
    const before = await d.yfy.readSettings();
    const ctrl = new AbortController();
    ctrl.abort();
    const result = await runParityHarvest(d, { signal: ctrl.signal });
    const m = result.manifest;
    expect(m.partial).toBe(true);
    expect(m.phases.exercise.skipped).toBe(true);
    expect(m.phases.revert.attempted).toBe(false);
    const after = await d.yfy.readSettings();
    expect(after?.ancMode).toBe(before?.ancMode);
    await d.race.close();
  });

  it("has no firmware-write path (structural)", () => {
    const src = readFileSync(new URL("./parityHarvest.ts", import.meta.url), "utf8");
    expect(src).not.toMatch(/writeNvkey/);
    expect(src).not.toMatch(/from "\.\/(fota|hrFota|bluetrumFota|flashGates)"/);
    expect(src).not.toMatch(/STORAGE_PAGE_PROGRAM|STORAGE_DUAL_ERASE|STORAGE_.*WRITE/);
    expect(src).not.toMatch(/eraseFlash|programFlash/);
  });
});
