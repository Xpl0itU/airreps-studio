/**
 * Custom source-built firmware: catalog + manifest consistency.
 *
 * The manifest (public/firmware/custom/manifest.json and its twin
 * src/lib/custom-manifest.json) is written by
 * scripts/build_custom_firmware.py from the build + audit outputs.
 * These tests are the listing gate: they fail unless the committed
 * packages exist, parse, carry our .CUSTOM.v1 tag, and match every
 * hash the manifest (and therefore the UI) claims for them.
 */
import { describe, expect, it } from "vitest";
import {
  CUSTOM_AUDIT_VERIFIED,
  CUSTOM_CHANGES,
  CUSTOM_FIRMWARE_ENTRIES,
  CUSTOM_MANIFEST,
} from "./customFirmware";
import { COMMUNITY_FIRMWARES } from "./models";
import { parseFotaPackage } from "./fota";

describe("custom firmware catalog entries", () => {
  it("lists exactly the two Gate-2 models, mapped to the right Studio models", () => {
    expect(CUSTOM_FIRMWARE_ENTRIES.map((e) => e.id).sort()).toEqual([
      "s705-705.59-custom",
      "s865-865.10-custom",
    ]);
    const byId = new Map(CUSTOM_FIRMWARE_ENTRIES.map((e) => [e.id, e]));
    expect(byId.get("s865-865.10-custom")?.modelId).toBe("pro3-v7-tb");
    expect(byId.get("s705-705.59-custom")?.modelId).toBe("pro2-v53-tb");
    for (const e of CUSTOM_FIRMWARE_ENTRIES) {
      expect(e.chip).toBe("AB1571AM_Earbuds");
      expect(e.channel).toBe("community-mod");
      expect(e.version).toContain(".CUSTOM.v1");
      expect(e.bundledUrl).toContain("./firmware/custom/");
      // No id collisions with the community catalog.
      expect(COMMUNITY_FIRMWARES.find((f) => f.id === e.id)).toBeUndefined();
    }
  });

  it("keeps the public manifest and the UI's manifest copy in sync", async () => {
    const fs = await import("node:fs");
    const path = await import("node:path");
    const pub = JSON.parse(
      fs.readFileSync(
        path.resolve(process.cwd(), "public/firmware/custom/manifest.json"),
        "utf8",
      ),
    );
    expect(pub).toEqual(CUSTOM_MANIFEST);
  });

  it("carries the full changes listing, including F3/F5, P1–P6 and the DID status", () => {
    const titles = CUSTOM_CHANGES.map((c) => c.title);
    expect(titles).toContain("Our fixes to MagicPairing (F3, F5)");
    expect(titles).toContain("Any-device first pairing (P1–P6)");
    expect(titles).toContain("Identity (DID)");
    const allItems = CUSTOM_CHANGES.flatMap((c) => c.items).join("\n");
    expect(allItems).toContain("DeleteKeys actually deletes");
    expect(allItems).toContain("80 bytes");
    expect(allItems).toContain("NOT enabled in this build");
    expect(allItems).toContain("not been tested on real hardware");
    expect(CUSTOM_MANIFEST.followUps.join(" ")).toContain("S605");
  });
});

describe("custom firmware packages match the manifest", () => {
  it("manifest records a completed audit", () => {
    expect(CUSTOM_AUDIT_VERIFIED).toBe(true);
    for (const m of CUSTOM_MANIFEST.models) {
      expect(m.audit.gate2Pass).toBe(true);
      expect(m.audit.gate2DiffRangesOutsideEnvelope).toBe(0);
      expect(m.audit.cm4DiffVsStockOutsideEnvelope).toBe(0);
      expect(m.audit.roundTripExact).toBe(true);
      expect(m.audit.headerSha256Valid).toBe(true);
      expect(m.audit.segmentSha256Recomputed).toBe(true);
      expect(m.audit.bootTraceMatchesShippedV150).toBe(true);
    }
  });

  for (const m of CUSTOM_MANIFEST.models) {
    it(`${m.model}: package parses, is tagged ours, and matches every manifest hash`, async () => {
      const fs = await import("node:fs");
      const path = await import("node:path");
      const crypto = await import("node:crypto");
      const full = path.resolve(
        process.cwd(),
        "public/firmware/custom",
        m.file,
      );
      const bytes = new Uint8Array(fs.readFileSync(full));
      expect(bytes.length).toBe(m.packageBytes);
      expect(crypto.createHash("sha256").update(bytes).digest("hex")).toBe(
        m.packageSha256,
      );

      const parsed = await parseFotaPackage(bytes);
      expect(parsed.sha256Valid).toBe(true);
      expect(parsed.isAB1571Compatible).toBe(true);
      expect(parsed.headerSha256).toBe(m.headerSha256);
      expect(parsed.version).toBe(m.versionTag);
      expect(parsed.version).toMatch(/\.CUSTOM\.v1$/);
      expect(parsed.targetProject).toBe(m.model);

      const entry = CUSTOM_FIRMWARE_ENTRIES.find((e) => e.id === m.entryId)!;
      expect(entry.sha256).toBe(m.headerSha256);
      expect(entry.activePartitions).toEqual({
        cm4: {
          addr: parsed.movers[1].dstAddress,
          length: parsed.movers[1].length,
          sha256: parsed.regionShas[1],
        },
        rofs: {
          addr: parsed.movers[3].dstAddress,
          length: parsed.movers[3].length,
          sha256: parsed.regionShas[3],
        },
      });
      expect(parsed.regionShas[1]).toBe(m.segments.cm4.sha256);
      expect(parsed.regionShas[3]).toBe(m.segments.rofs.sha256);
    });
  }
});
