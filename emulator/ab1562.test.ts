/**
 * Tests for the key-free build-out:
 *  - emulator/models.ts     — verified TB model map (lookups + confidence)
 *  - emulator/unpack.ts     — AB1562 segment layout, byte-matched against the
 *                             Python tool's manifests (ab1562.golden.ts) on the
 *                             real packages when they are present locally
 *  - emulator/decrypt.ts    — key-ready AB157x AES-CBC hooks (test keys only)
 *  - emulator/ab1562.ts     — AB1562 loader end-to-end + honest execution stub
 *
 * Real AB1562 packages live outside the repo (~/workspace/airreps/firmware);
 * those suites skip cleanly when the corpus is absent (e.g. a fresh clone).
 */
import { describe, expect, it } from "vitest";
import * as fs from "node:fs";
import * as path from "node:path";
import { createHash, randomBytes } from "node:crypto";
import { parseFotaPackageEmu } from "./fotaPackage";
import { unpackView, segmentLayout, detectFamily } from "./unpack";
import { AB1562_GOLDEN } from "./ab1562.golden";
import { TB_MODELS, modelByProject, modelByVersion } from "./models";
import {
  parseFotaKeyEnv, aesCbcDecrypt, aesCbcEncrypt, decryptFotaPayload, hasFotaKeyEnv,
} from "./decrypt";
import { loadAb1562Image, StubXtensaCore, AB1562_MMIO_STUBS } from "./ab1562";
import { MemoryMap, UnimplementedExecution } from "./cpu";

const CORPUS = path.resolve(process.cwd(), "..", "firmware");
const corpusPresent = fs.existsSync(path.join(CORPUS, "V5.2TB_V310.6.505.153_left_FotaPackage.bin"));
const loadCorpus = (name: string) => new Uint8Array(fs.readFileSync(path.join(CORPUS, name)));

describe("models.ts — verified TB model map", () => {
  it("maps the confirmed projects to the right retail models", () => {
    expect(modelByProject("S865")).toMatchObject({ tbName: "V7 TB", retailModel: "AirPods Pro 3", chip: "AB1571AM", confidence: "confirmed" });
    expect(modelByProject("S705")).toMatchObject({ tbName: "V5.3 TB", retailModel: "AirPods Pro 2", confidence: "confirmed" });
    expect(modelByProject("S505")).toMatchObject({ tbName: "V5.2 TB", retailModel: "AirPods Pro 2", chip: "AB1562AE", confidence: "confirmed" });
    // V4.9 is Pro 1, NOT Pro 2 — the numbering continued across generations.
    expect(modelByProject("S305")).toMatchObject({ tbName: "V4.9 TB", retailModel: "AirPods Pro (1st generation)", confidence: "confirmed" });
    expect(modelByProject("S45")).toMatchObject({ tbName: "V1E", retailModel: "AirPods (3rd generation)", chip: "AB1562E", confidence: "confirmed" });
  });

  it("resolves S605 as AirPods 4 V3 TB (settled by upstream v1.7.0)", () => {
    const s605 = modelByProject("S605");
    expect(s605).toBeDefined();
    expect(s605!.retailModel).toBe("AirPods 4");
    expect(s605!.tbName).toBe("V3 TB");
    expect(s605!.confidence).toBe("confirmed");
    expect(s605!.firmwareVersions).toContain("V310.1.605.27");
  });

  it("resolves models from firmware version strings", () => {
    expect(modelByVersion("V310.1.865.10.CC")?.project).toBe("S865");
    expect(modelByVersion("V310.6.505.153")?.project).toBe("S505");
    expect(modelByVersion("V31.6.45.144")?.project).toBe("S45");
    expect(modelByVersion("nonsense")).toBeUndefined();
    expect(modelByVersion(null)).toBeUndefined();
  });

  it("every entry carries sources and never pairs 'unknown' with a retail model", () => {
    for (const m of TB_MODELS) {
      expect(m.sources.length).toBeGreaterThan(0);
      if (m.confidence === "unknown") expect(m.retailModel).toBeNull();
    }
  });
});

describe.skipIf(!corpusPresent)("unpack.ts — AB1562 layout byte-matched vs the Python tool", () => {
  for (const [name, golden] of Object.entries(AB1562_GOLDEN)) {
    it(`matches unpack_tb.py manifest on ${name}`, () => {
      const data = loadCorpus(name);
      const pkg = parseFotaPackageEmu(data);
      expect(pkg.fileSize).toBe(golden.fileSize);
      expect(pkg.headerSha256).toBe(golden.headerSha256);
      expect(pkg.sha256Valid).toBe(true);
      expect(pkg.compressionType).toBe(1);
      expect(pkg.version).toBe("version_string"); // placeholder in every AB1562 package
      expect(pkg.targetChip).toBeNull(); // no chip/board TLVs in the AB1562 header
      expect(pkg.targetBoard).toBeNull();
      expect(pkg.movers.map((m) => [m.srcOffset, m.length, m.dstAddress])).toEqual(golden.movers);
      expect(pkg.regionShas).toEqual(golden.regionShas);

      const view = unpackView(data);
      expect(view.family).toBe("AB1562");
      expect(detectFamily(pkg)).toBe("AB1562");
      expect(view.compression).toBe("lzma");
      expect(view.unpackableWithoutKey).toBe(true);
      expect(view.versionIsPlaceholder).toBe(true);
      expect(view.unpackedSize).toBe(golden.unpackedSize);
      const layout = segmentLayout(pkg);
      expect(layout.map((s) => s.dstAddress)).toEqual([0x14000, 0x15000, 0x19b000, 0x1a6000]);
      expect(layout[0].role).toContain("header/config page");
      expect(layout[1].role).toContain("Xtensa application");
      expect(layout[2].role).toContain("NVKEY-style");
      expect(layout[3].role).toContain("ROFS");
      expect(layout.map((s) => s.sha256)).toEqual(golden.regionShas);
    });
  }
});

/** Build a synthetic TB package with the AB1562 mover layout (no real firmware). */
function syntheticAb1562Package() {
  const movers: Array<[number, number, number]> = [
    [0x1000, 0x1000, 0x14000], [0x2000, 0x2000, 0x15000], [0x4000, 0x1000, 0x19b000], [0x5000, 0x1000, 0x1a6000],
  ];
  const pkg = new Uint8Array(0x2000).fill(0xff);
  const dv = new DataView(pkg.buffer);
  let off = 0x100;
  dv.setUint16(off, 0x0011, true); dv.setUint16(off + 2, 10, true); pkg[off + 4] = 1; off += 14;
  const ver = new TextEncoder().encode("version_string");
  dv.setUint16(off, 0x0013, true); dv.setUint16(off + 2, ver.length, true); pkg.set(ver, off + 4); off += 4 + ver.length;
  dv.setUint16(off, 0x0012, true); dv.setUint16(off + 2, 4 + movers.length * 12, true);
  dv.setUint32(off + 4, movers.length, true);
  movers.forEach((m, i) => { dv.setUint32(off + 8 + i * 12, m[0], true); dv.setUint32(off + 12 + i * 12, m[1], true); dv.setUint32(off + 16 + i * 12, m[2], true); });
  off += 4 + 4 + movers.length * 12;
  dv.setUint16(off, 0x0014, true); dv.setUint16(off + 2, 4 + movers.length * 32, true);
  dv.setUint32(off + 4, movers.length, true);
  // region SHAs filled by caller once the raw image exists; zero-filled here.
  dv.setUint32(0x106, 0x1000, true); dv.setUint32(0x10a, 0x1000, true);
  pkg.set(new Uint8Array(createHash("sha256").update(pkg.subarray(0x100)).digest()), 0);
  return pkg;
}

describe("ab1562.ts — loader end-to-end", () => {
  it("loads a synthetic AB1562-layout image at the mover destinations", () => {
    const pkgBytes = syntheticAb1562Package();
    const pkg = parseFotaPackageEmu(pkgBytes);
    expect(detectFamily(pkg)).toBe("AB1562");
    const total = 0x5000; // last mover: unpackedOffset 0x4000 + len 0x1000
    const raw = new Uint8Array(total);
    for (let i = 0; i < total; i++) raw[i] = i & 0xff;
    const mem = new MemoryMap(0x200000);
    const loaded = loadAb1562Image(mem, pkg, raw);
    expect(loaded.unpackedSize).toBe(total);
    expect(loaded.segments.map((s) => s.dstAddress)).toEqual([0x14000, 0x15000, 0x19b000, 0x1a6000]);
    // Segment 1 starts at unpacked 0x1000 -> flash 0x15000; raw bytes there are 00 01 02 03.
    expect(mem.isLoaded(0x15000)).toBe(true);
    expect(mem.read32(0x15000)).toBe(0x03020100);
    expect(mem.isLoaded(0x1a6000)).toBe(true);
    // Vector probes run and (correctly) do not claim an ARM vector table.
    expect(loaded.vectorProbes).toHaveLength(4);
    for (const p of loaded.vectorProbes) {
      if ("plausible" in p.probe) expect(p.probe.plausible).toBe(false);
    }
  });

  it("rejects an unpacked image whose size disagrees with the mover table", () => {
    const pkg = parseFotaPackageEmu(syntheticAb1562Package());
    expect(() => loadAb1562Image(new MemoryMap(0x200000), pkg, new Uint8Array(16))).toThrow(/size mismatch/);
  });

  it("execution stays an explicit stub (Xtensa identified, not executed)", () => {
    const core = new StubXtensaCore();
    expect(core.isa).toContain("Xtensa");
    expect(() => core.step()).toThrow(UnimplementedExecution);
    expect(() => core.reset(new MemoryMap(), 0)).toThrow(UnimplementedExecution);
    const ram = AB1562_MMIO_STUBS.find((r) => r.kind === "ram");
    expect(ram?.base).toBe(0x28000000); // evidenced data range, see ab1562.ts header
  });
});

describe("decrypt.ts — key-ready AB157x hooks (synthetic keys only)", () => {
  it("validates the env contract (key 16/24/32 bytes, IV 16 bytes)", () => {
    const km = parseFotaKeyEnv({ FOTA_KEY_HEX: "00".repeat(32), FOTA_IV_HEX: "11".repeat(16) });
    expect(km.aesBits).toBe(256);
    expect(parseFotaKeyEnv({ FOTA_KEY_HEX: "00".repeat(16), FOTA_IV_HEX: "11".repeat(16) }).aesBits).toBe(128);
    expect(parseFotaKeyEnv({ FOTA_KEY_HEX: "00".repeat(24), FOTA_IV_HEX: "11".repeat(16) }).aesBits).toBe(192);
    expect(() => parseFotaKeyEnv({})).toThrow(/FOTA_KEY_HEX/);
    expect(() => parseFotaKeyEnv({ FOTA_KEY_HEX: "00".repeat(10), FOTA_IV_HEX: "11".repeat(16) })).toThrow(/16\/24\/32 bytes/);
    expect(() => parseFotaKeyEnv({ FOTA_KEY_HEX: "00".repeat(32), FOTA_IV_HEX: "11".repeat(8) })).toThrow(/16 bytes/);
    expect(() => parseFotaKeyEnv({ FOTA_KEY_HEX: "zz".repeat(32), FOTA_IV_HEX: "11".repeat(16) })).toThrow(/not valid hex/);
    expect(hasFotaKeyEnv({ FOTA_KEY_HEX: "x", FOTA_IV_HEX: "y" })).toBe(true);
    expect(hasFotaKeyEnv({})).toBe(false);
  });

  it("AES-256-CBC matches the NIST SP 800-38A vector", () => {
    const key = Buffer.from("603deb1015ca71be2b73aef0857d77811f352c073b6108d72d9810a30914dff4", "hex");
    const iv = Buffer.from("000102030405060708090a0b0c0d0e0f", "hex");
    const ct = Buffer.from("f58c4c04d6e5f1ba779eabfb5f7bfbd6", "hex");
    expect(aesCbcDecrypt(key, iv, ct).toString("hex")).toBe("6bc1bee22e409f96e93d7e117393172a");
    expect(aesCbcEncrypt(key, iv, Buffer.from("6bc1bee22e409f96e93d7e117393172a", "hex")).equals(ct)).toBe(true);
  });

  it("decryptFotaPayload runs the full pipeline on a synthetic type-2 package with a random test key", () => {
    const key = randomBytes(32); const iv = randomBytes(16);
    // Fake "LZMA stream": deterministic bytes; the injected decompressor is the
    // identity, so we assert the AES layer + plumbing, not LZMA itself.
    const stream = new Uint8Array(512);
    for (let i = 0; i < stream.length; i++) stream[i] = i & 0xff;
    const ct = aesCbcEncrypt(key, iv, stream);
    const pkg = new Uint8Array(0x1000 + ct.length).fill(0xff);
    const dv = new DataView(pkg.buffer);
    let off = 0x100;
    dv.setUint16(off, 0x0011, true); dv.setUint16(off + 2, 10, true); pkg[off + 4] = 2; off += 14;
    const ver = new TextEncoder().encode("V310.1.865.10.CC");
    dv.setUint16(off, 0x0013, true); dv.setUint16(off + 2, ver.length, true); pkg.set(ver, off + 4); off += 4 + ver.length;
    const chip = new TextEncoder().encode("AB1571AM_Earbuds");
    dv.setUint16(off, 0x0020, true); dv.setUint16(off + 2, chip.length, true); pkg.set(chip, off + 4);
    dv.setUint32(0x106, 0x1000, true); dv.setUint32(0x10a, ct.length, true);
    pkg.set(ct, 0x1000);
    pkg.set(new Uint8Array(createHash("sha256").update(pkg.subarray(0x100)).digest()), 0);

    const out = decryptFotaPayload(pkg, { key, iv, aesBits: 256 }, (s) => s);
    expect(out.pkg.compressionType).toBe(2);
    expect(Buffer.from(out.lzmaStream).equals(Buffer.from(stream))).toBe(true);
    expect(Buffer.from(out.raw!).equals(Buffer.from(stream))).toBe(true);
    // Wrong key must NOT produce the stream (AES layer is really engaged).
    const wrong = decryptFotaPayload(pkg, { key: randomBytes(32), iv, aesBits: 256 });
    expect(Buffer.from(wrong.lzmaStream).equals(Buffer.from(stream))).toBe(false);
  });

  it("decryptFotaPayload refuses type-1 packages (nothing to decrypt)", () => {
    const km = { key: randomBytes(32), iv: randomBytes(16), aesBits: 256 as const };
    expect(() => decryptFotaPayload(syntheticAb1562Package(), km)).toThrow(/not 2/);
  });
});
