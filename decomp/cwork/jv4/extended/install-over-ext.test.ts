/**
 * JV4 Phase 5 (NX-S2 method, artefact B): install-over paths through the repo's emulator flasher
 * (flashTwsFota + VirtualTbDevice, adapted from NX-S1's harness):
 *   .CUSTOM v5 -> v7 candidate, and stock .10 -> v7 candidate.
 * Post-install version read-back is device.firmwareVersion (NVKEY 0xFC06)
 * after commit.
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { describe, expect, it } from "vitest";
import { RaceClient } from "../../../../src/lib/race";
import { flashTwsFota, parseFotaPackage } from "../../../../src/lib/fota";
import { VirtualTbDevice } from "../../../../emulator/virtualDevice";

const V6_TAG = "V310.1.865.10.CUSTOM.v7";
const PKG = "decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin";

async function flashOver(seedVersion: string) {
  const pkg = new Uint8Array(readFileSync(resolve(process.cwd(), PKG)));
  const parsed = await parseFotaPackage(pkg);
  expect(parsed.sha256Valid).toBe(true);
  expect(parsed.isAB1571Compatible).toBe(true);
  expect(parsed.version).toBe(V6_TAG);
  expect(parsed.targetProject).toBe("S865");

  const device = new VirtualTbDevice({ version: seedVersion });
  expect(device.firmwareVersion).toBe(seedVersion);
  const race = new RaceClient(device);
  const stages: string[] = [];
  const { commit } = await flashTwsFota(race, pkg, 90, 90, {
    onProgress: (p) => stages.push(p.stage),
    expectedDeviceVersion: seedVersion,
  });
  expect(stages).toContain("ready-to-commit");
  await commit();
  expect(stages).toContain("complete");
  expect(device.connected).toBe(false);
  const readBack = device.firmwareVersion;
  await race.close();
  return { stages, readBack };
}

describe("JV4 Phase 5 install-over B (S865, emulator flasher)", () => {
  it(
    "stock .10 -> v7",
    async () => {
      const { readBack } = await flashOver("V310.1.865.10");
      expect(readBack).toBe(V6_TAG);
    },
    900_000,
  );

  it(
    "v5 -> v7",
    async () => {
      const { readBack } = await flashOver("V310.1.865.10.CUSTOM.v5");
      expect(readBack).toBe(V6_TAG);
    },
    900_000,
  );
});
