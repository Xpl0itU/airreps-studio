/**
 * Evidence-bundle intake (Task CJ; area 0 added by Task CT) — the
 * emulator side of the Lab tab's single evidence button:
 *
 *   virtual device → dumpEmulatorEvidence() (src/lib/dumper.ts)
 *     → the .zip bundle (src/lib/zipStore.ts)
 *     → Ab1571Machine.setNvdmArea() + setNvdmArea0()
 *       + setSecurityRegisters()
 *
 * What this proves, exactly:
 *   - a bundle produced by the real dump path unzips into entries
 *     that land in the machine with no transform: the NVDM entries
 *     become the machine's live areas verbatim (area 1 via
 *     setNvdmArea, area 0 — the state-restore records' home — via
 *     setNvdmArea0), and the manifest's register leg (today: the
 *     honest no-host-route record, no entry) leaves the register
 *     store at its blank-part state;
 *   - a pre-Task-CT bundle (area 1 only, no area-0 entry, no
 *     `nvdmArea0` manifest leg) still loads exactly as before:
 *     area 1 lands, area 0 stays unset;
 *   - a bundle-shaped input that DOES carry a register entry lands
 *     those 768 bytes in the store verbatim through
 *     setSecurityRegisters — the intake is ready for the day a
 *     capture exists (Task BO/CJ: the bytes can only come from an
 *     external SPI read; no boot is re-run against genuine state
 *     here, this is intake plumbing only);
 *   - the setter is length-checked like its siblings, and loading
 *     genuine bytes clears the synthetic-factory-state flag.
 */
import { describe, expect, it } from "vitest";
import { Ab1571Machine, NVDM_AREA0_LENGTH, SECURITY_REGISTERS_LENGTH } from "./machine";
import { VirtualTbDevice } from "./virtualDevice";
import { RaceClient } from "../src/lib/race";
import {
  EVIDENCE_MANIFEST_FILE_NAME,
  NVDM_AREA_FILE_NAME,
  NVDM_AREA_LENGTH,
  NVDM_AREA0_FILE_NAME,
  SECURITY_REGISTERS_FILE_NAME,
  dumpEmulatorEvidence,
  type EvidenceManifest,
} from "../src/lib/dumper";
import { createZip, readZip } from "../src/lib/zipStore";

function pattern(length: number, seed: number): Uint8Array {
  const out = new Uint8Array(length);
  for (let i = 0; i < length; i++) out[i] = (i * 13 + seed + (i >> 7)) & 0xff;
  return out;
}

/** The intake pattern both bundle forms go through: every NVDM
 * entry present in the bundle is applied to its area; a missing
 * entry leaves that area unset. */
function loadBundleIntoMachine(entries: Map<string, Uint8Array>): Ab1571Machine {
  const m = new Ab1571Machine();
  const area1 = entries.get(NVDM_AREA_FILE_NAME);
  if (area1) m.setNvdmArea(area1);
  const area0 = entries.get(NVDM_AREA0_FILE_NAME);
  if (area0) m.setNvdmArea0(area0);
  const regs = entries.get(SECURITY_REGISTERS_FILE_NAME);
  if (regs) m.setSecurityRegisters(regs);
  return m;
}

describe("evidence bundle intake (Task CJ)", () => {
  it(
    "a real dump's bundle lands both NVDM legs in the machine; the no-route register leg leaves the store blank",
    async () => {
      const seed = pattern(NVDM_AREA_LENGTH, 0x5a);
      const seed0 = pattern(NVDM_AREA0_LENGTH, 0x3c);
      const device = new VirtualTbDevice({ nvdmArea: seed, nvdmArea0: seed0 });
      const race = new RaceClient(device);
      const result = await dumpEmulatorEvidence(race, { onProgress: () => {} });
      await race.close();

      const entries = readZip(result.bundle);
      const manifest = JSON.parse(
        new TextDecoder().decode(entries.get(EVIDENCE_MANIFEST_FILE_NAME)!),
      ) as EvidenceManifest;
      expect(manifest.legs.securityRegisters.status).toBe("no-host-route");
      expect(manifest.legs.nvdmArea0?.status).toBe("ok");
      expect(manifest.legs.nvdmArea0?.file).toBe(NVDM_AREA0_FILE_NAME);
      expect(entries.has(SECURITY_REGISTERS_FILE_NAME)).toBe(false);

      const m = loadBundleIntoMachine(entries);
      expect(m.nvdmAreaImage).toEqual(seed);
      expect(m.nvdmArea0Image).toEqual(seed0);
      // No register entry in the bundle → the store is untouched:
      // the blank part (all 0xFF), not synthetic state.
      expect(m.securityRegisters.length).toBe(SECURITY_REGISTERS_LENGTH);
      expect(m.securityRegisters.every((b) => b === 0xff)).toBe(true);
      expect(m.syntheticFactoryState).toBe(false);
    },
    60_000,
  );

  it("a pre-Task-CT bundle (area 1 only) still loads as before: area 1 lands, area 0 stays unset", () => {
    const nvdm = pattern(NVDM_AREA_LENGTH, 0x29);
    // The old bundle shape exactly: area-1 entry + a manifest with
    // no nvdmArea0 leg — intake must not require either.
    const legacyManifest = JSON.stringify({
      format: "airreps-emulator-evidence-v1",
      legs: { nvdmArea: { status: "ok" } },
    });
    const bundle = createZip([
      { name: NVDM_AREA_FILE_NAME, data: nvdm },
      {
        name: EVIDENCE_MANIFEST_FILE_NAME,
        data: new TextEncoder().encode(legacyManifest),
      },
    ]);
    const entries = readZip(bundle);
    expect(entries.has(NVDM_AREA0_FILE_NAME)).toBe(false);
    const manifest = JSON.parse(
      new TextDecoder().decode(entries.get(EVIDENCE_MANIFEST_FILE_NAME)!),
    ) as EvidenceManifest;
    expect(manifest.legs.nvdmArea0).toBeUndefined();

    const m = loadBundleIntoMachine(entries);
    expect(m.nvdmAreaImage).toEqual(nvdm);
    expect(m.nvdmArea0Image).toBeNull();
  });

  it("a bundle-shaped register entry lands verbatim via setSecurityRegisters", () => {
    const nvdm = pattern(NVDM_AREA_LENGTH, 0x11);
    const nvdm0 = pattern(NVDM_AREA0_LENGTH, 0x6d);
    const regs = pattern(SECURITY_REGISTERS_LENGTH, 0xa3);
    // Register 2 byte 0 is the one the calibration chain requires to
    // differ from 0xFF (Task BN); the pattern's value there is 0xa7.
    expect(regs[0x200]).toBe(0xa7);
    expect(regs[0x200]).not.toBe(0xff);
    const bundle = createZip([
      { name: NVDM_AREA_FILE_NAME, data: nvdm },
      { name: NVDM_AREA0_FILE_NAME, data: nvdm0 },
      { name: SECURITY_REGISTERS_FILE_NAME, data: regs },
      {
        name: EVIDENCE_MANIFEST_FILE_NAME,
        data: new TextEncoder().encode("{}"),
      },
    ]);
    const entries = readZip(bundle);

    const m = loadBundleIntoMachine(entries);
    expect(m.nvdmAreaImage).toEqual(nvdm);
    expect(m.nvdmArea0Image).toEqual(nvdm0);
    expect(Array.from(m.securityRegisters)).toEqual(Array.from(regs));
  });

  it("setSecurityRegisters is length-checked, restores the blank part on null, and clears the synthetic flag", () => {
    const m = new Ab1571Machine();
    expect(() => m.setSecurityRegisters(new Uint8Array(0x100))).toThrow(/0x300/);
    m.useSyntheticFactoryState();
    expect(m.syntheticFactoryState).toBe(true);
    m.setSecurityRegisters(pattern(SECURITY_REGISTERS_LENGTH, 0x77));
    expect(m.syntheticFactoryState).toBe(false);
    expect(m.securityRegisters[0]).toBe(0x77);
    m.setSecurityRegisters(null);
    expect(m.securityRegisters.every((b) => b === 0xff)).toBe(true);
    expect(m.syntheticFactoryState).toBe(false);
  });
});
