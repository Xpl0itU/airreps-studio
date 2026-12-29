/**
 * Smoke flash: the bundled custom source-built packages go through
 * Studio's real flashTwsFota end-to-end against the emulator's
 * virtual device — the same path the web UI drives — and the buds
 * reboot reporting our .CUSTOM version tag from NVKEY 0xFC06.
 * The expected tag and package file are read from the committed
 * custom manifest (public/firmware/custom/manifest.json), so this
 * test tracks the shipped generation instead of pinning one:
 * a generation bump (v4 -> v5) updates the manifest, and the
 * package's own FC06/parse version is still checked against it.
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { describe, expect, it } from "vitest";
import { RaceClient } from "../src/lib/race";
import { flashTwsFota, parseFotaPackage } from "../src/lib/fota";
import { VirtualTbDevice } from "./virtualDevice";

const customManifest = JSON.parse(
  readFileSync(
    resolve(process.cwd(), "public/firmware/custom/manifest.json"),
    "utf8",
  ),
) as {
  models: { model: string; versionTag: string; file: string }[];
};

function manifestEntry(model: string) {
  const entry = customManifest.models.find((m) => m.model === model);
  if (!entry) {
    throw new Error(`custom manifest has no entry for ${model}`);
  }
  return entry;
}

const CASES = (
  [
    { model: "S865", stock: "V310.1.865.10" },
    { model: "S705", stock: "V310.1.705.59" },
    { model: "S605", stock: "V310.1.605.27" },
  ] as const
).map((c) => ({
  ...c,
  tag: manifestEntry(c.model).versionTag,
  file: manifestEntry(c.model).file,
}));

describe("custom firmware — virtual-device smoke flash", () => {
  for (const c of CASES) {
    it(
      `flashes the ${c.model} custom package end-to-end and reboots into ${c.tag}`,
      async () => {
        const pkg = new Uint8Array(
          readFileSync(
            resolve(process.cwd(), "public/firmware/custom", c.file),
          ),
        );
        const parsed = await parseFotaPackage(pkg);
        expect(parsed.sha256Valid).toBe(true);
        expect(parsed.isAB1571Compatible).toBe(true);
        expect(parsed.version).toBe(c.tag);
        expect(parsed.targetProject).toBe(c.model);

        const device = new VirtualTbDevice({ version: c.stock });
        const race = new RaceClient(device);
        const stages: string[] = [];
        const { commit } = await flashTwsFota(race, pkg, 90, 90, {
          onProgress: (p) => stages.push(p.stage),
          // Upstream v1.10.5 (#28): an unknown device project is a refusal,
          // never a pass — the UI passes the connected buds' version, and
          // this smoke flash does the same with the seeded stock version.
          expectedDeviceVersion: c.stock,
        });
        expect(stages).toContain("ready-to-commit");
        await commit();
        expect(stages).toContain("complete");
        expect(device.connected).toBe(false);
        expect(device.firmwareVersion).toBe(c.tag);
        await race.close();
      },
      180_000,
    );
  }
});
