/**
 * Evidence-bundle intake (Task CJ) — the emulator side of the Lab
 * tab's single evidence button:
 *
 *   virtual device → dumpEmulatorEvidence() (src/lib/dumper.ts)
 *     → the .zip bundle (src/lib/zipStore.ts)
 *     → Ab1571Machine.setNvdmArea() + setSecurityRegisters()
 *
 * What this proves, exactly:
 *   - a bundle produced by the real dump path unzips into entries
 *     that land in the machine with no transform: the NVDM entry
 *     becomes the machine's live area verbatim, and the manifest's
 *     register leg (today: the honest no-host-route record, no
 *     entry) leaves the register store at its blank-part state;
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
import { Ab1571Machine, SECURITY_REGISTERS_LENGTH } from "./machine";
import { VirtualTbDevice } from "./virtualDevice";
import { RaceClient } from "../src/lib/race";
import {
  EVIDENCE_MANIFEST_FILE_NAME,
  NVDM_AREA_FILE_NAME,
  NVDM_AREA_LENGTH,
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

describe("evidence bundle intake (Task CJ)", () => {
  it(
    "a real dump's bundle lands its NVDM leg in the machine; the no-route register leg leaves the store blank",
    async () => {
      const seed = pattern(NVDM_AREA_LENGTH, 0x5a);
      const device = new VirtualTbDevice({ nvdmArea: seed });
      const race = new RaceClient(device);
      const result = await dumpEmulatorEvidence(race, { onProgress: () => {} });
      await race.close();

      const entries = readZip(result.bundle);
      const manifest = JSON.parse(
        new TextDecoder().decode(entries.get(EVIDENCE_MANIFEST_FILE_NAME)!),
      ) as EvidenceManifest;
      expect(manifest.legs.securityRegisters.status).toBe("no-host-route");
      expect(entries.has(SECURITY_REGISTERS_FILE_NAME)).toBe(false);

      const m = new Ab1571Machine();
      m.setNvdmArea(entries.get(NVDM_AREA_FILE_NAME)!);
      expect(m.nvdmAreaImage).toEqual(seed);
      // No register entry in the bundle → the store is untouched:
      // the blank part (all 0xFF), not synthetic state.
      expect(m.securityRegisters.length).toBe(SECURITY_REGISTERS_LENGTH);
      expect(m.securityRegisters.every((b) => b === 0xff)).toBe(true);
      expect(m.syntheticFactoryState).toBe(false);
    },
    60_000,
  );

  it("a bundle-shaped register entry lands verbatim via setSecurityRegisters", () => {
    const nvdm = pattern(NVDM_AREA_LENGTH, 0x11);
    const regs = pattern(SECURITY_REGISTERS_LENGTH, 0xa3);
    // Register 2 byte 0 is the one the calibration chain requires to
    // differ from 0xFF (Task BN); the pattern's value there is 0xa7.
    expect(regs[0x200]).toBe(0xa7);
    expect(regs[0x200]).not.toBe(0xff);
    const bundle = createZip([
      { name: NVDM_AREA_FILE_NAME, data: nvdm },
      { name: SECURITY_REGISTERS_FILE_NAME, data: regs },
      {
        name: EVIDENCE_MANIFEST_FILE_NAME,
        data: new TextEncoder().encode("{}"),
      },
    ]);
    const entries = readZip(bundle);

    const m = new Ab1571Machine();
    m.setNvdmArea(entries.get(NVDM_AREA_FILE_NAME)!);
    m.setSecurityRegisters(entries.get(SECURITY_REGISTERS_FILE_NAME)!);
    expect(m.nvdmAreaImage).toEqual(nvdm);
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
