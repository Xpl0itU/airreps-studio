/**
 * NX-S1 leg 3: install-over paths through the repo's emulator flasher
 * (flashTwsFota + VirtualTbDevice, the same route as
 * emulator/customFirmware.test.ts's smoke flash), S865 only:
 *   stock .10 -> v5, and .CUSTOM v4 -> v5.
 * Post-install version read-back is device.firmwareVersion (NVKEY 0xFC06)
 * after commit; the post-install boot verdict for the v5 bytes is leg 1's
 * emulator boot of the identical shipped package.
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { describe, expect, it } from "vitest";
import { RaceClient } from "../../../../src/lib/race";
import { flashTwsFota, parseFotaPackage } from "../../../../src/lib/fota";
import { VirtualTbDevice } from "../../../../emulator/virtualDevice";

const V5_TAG = "V310.1.865.10.CUSTOM.v5";

async function flashOver(seedVersion: string, pkgFile: string) {
  const pkg = new Uint8Array(
    readFileSync(resolve(process.cwd(), pkgFile)),
  );
  const parsed = await parseFotaPackage(pkg);
  expect(parsed.sha256Valid).toBe(true);
  expect(parsed.isAB1571Compatible).toBe(true);
  expect(parsed.version).toBe(V5_TAG);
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

describe("NX-S1 install-over (S865, emulator flasher)", () => {
  it(
    "stock .10 -> v5",
    async () => {
      const { readBack } = await flashOver(
        "V310.1.865.10",
        "public/firmware/custom/V310.1.865.10_custom_fota.bin",
      );
      expect(readBack).toBe(V5_TAG);
    },
    180_000,
  );

  it(
    "v4 -> v5",
    async () => {
      const { readBack } = await flashOver(
        "V310.1.865.10.CUSTOM.v4",
        "public/firmware/custom/V310.1.865.10_custom_fota.bin",
      );
      expect(readBack).toBe(V5_TAG);
    },
    180_000,
  );
});
