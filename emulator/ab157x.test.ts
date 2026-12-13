/**
 * Layer C (AB157x) real-image loader tests.
 *
 * Golden values below were recorded from the real decrypted plaintext images
 * (S865 V310.1.865.10.CC and S705 V310.1.705.59.CC, unpacked with
 * scripts/unpack_tb.py; segment digests cross-checked against the packages'
 * TLV 0x0014). The unpacked images live OUTSIDE the repo
 * (~/workspace/airreps/firmware/unpacked_*.raw) — no firmware binaries are
 * committed — so the real-image suites skip cleanly when they are absent.
 * The synthetic suite always runs.
 */
import { describe, expect, it } from "vitest";
import * as fs from "node:fs";
import * as path from "node:path";
import { loadAb157xImage, decodeCm4Boot } from "./ab157x";
import { parseFotaPackageEmu } from "./fotaPackage";
import { unpackedSize } from "./unpack";
import { MemoryMap, StubCm4Core, UnimplementedExecution } from "./cpu";

const CORPUS = path.resolve(process.cwd(), "..", "firmware");
const FW_DIR = path.resolve(process.cwd(), "public", "firmware");
const loadPkg = (name: string) => new Uint8Array(fs.readFileSync(path.join(FW_DIR, name)));
/** Shipped ULTRA v1.5.0 packages, preserved under ultra-v150/ when
 *  upstream v1.9.0 replaced the top-level packages with v1.6.0. */
const loadPkg150 = (name: string) => new Uint8Array(fs.readFileSync(path.join(FW_DIR, "ultra-v150", name)));
const rawPath = (pkgName: string) => path.join(CORPUS, `unpacked_${pkgName}.raw`);
const loadRaw = (pkgName: string) => new Uint8Array(fs.readFileSync(rawPath(pkgName)));

const REAL = [
  {
    pkgName: "V310.1.865.10_fota.bin",
    version: "V310.1.865.10.CC",
    totalSize: 0x297000,
    segments: [
      { dst: 0x14000, len: 0xa8000, sha: "3fcca1fd8de11c177e28a04332443b83b675c987558b602074e00f131660b899" },
      { dst: 0x1ca000, len: 0x19d000, sha: "cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20" },
      { dst: 0x408000, len: 0x20000, sha: "c53d6f5ca089f5f327b5ba6e95fbd3e25c04765a2b7c7513a1407df47a23203c" },
      { dst: 0x46f000, len: 0x32000, sha: "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1" },
    ],
  },
  {
    pkgName: "V310.1.705.59_fota.bin",
    version: "V310.1.705.59.CC",
    totalSize: 0x28f000,
    segments: [
      { dst: 0x14000, len: 0xa8000, sha: "086610e8652ce79a5e42d9844d87deb5eef22dd8e286760d10e9abf482bce16b" },
      { dst: 0x1ca000, len: 0x195000, sha: "540a8375b143df90c20f73570c557b97065af79c15a837b00eda770687cd1afe" },
      { dst: 0x408000, len: 0x20000, sha: "3013d6445b387c0c79933717dfed8cfbed56aff83e6a941aa71e77e011b665f9" },
      { dst: 0x46f000, len: 0x32000, sha: "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1" },
    ],
  },
] as const;

for (const golden of REAL) {
  const present = fs.existsSync(rawPath(golden.pkgName));
  describe.skipIf(!present)(`Layer C — real image loader (${golden.pkgName})`, () => {
    it("loads every segment at its mover destination with matching SHA-256", () => {
      const img = loadAb157xImage(loadPkg(golden.pkgName), loadRaw(golden.pkgName));
      expect(img.pkg.version).toBe(golden.version);
      expect(img.segments.length).toBe(4);
      img.segments.forEach((seg, i) => {
        expect(seg.dstAddress).toBe(golden.segments[i].dst);
        expect(seg.length).toBe(golden.segments[i].len);
        expect(seg.actualSha256).toBe(golden.segments[i].sha);
        expect(seg.shaOk).toBe(true);
        expect(img.mem.isLoaded(seg.dstAddress)).toBe(true);
        expect(img.mem.isLoaded(seg.dstAddress + seg.length - 1)).toBe(true);
      });
      // Region signatures: NVDM segment starts "NVDM", ROFS segment starts "ROFS".
      expect(img.mem.read32(0x408000)).toBe(0x4d44564e); // "NVDM"
      expect(img.mem.read32(0x46f000)).toBe(0x53464f52);
    });

    it("decodes the real CM4 boot parameters (no vector table; SP from the reset literal pool)", () => {
      const img = loadAb157xImage(loadPkg(golden.pkgName), loadRaw(golden.pkgName));
      const boot = img.boot;
      expect(boot.entryMasked).toBe(0x001ca000);
      expect(boot.entryXip).toBe(0x081ca000);
      // Word 0 is the Reset_Handler's first instruction: LDR.W SP, [PC, #0xD0].
      expect(boot.firstWord).toBe(0xd0d0f8df);
      expect(boot.hasVectorTable).toBe(false);
      expect(boot.vectorTable.plausible).toBe(false);
      expect(boot.resetHandler).toBeNull();
      // Literal pool at CM4+0xD4 holds the initial SP: top of CM4 SRAM (0x04000000 block).
      expect(boot.spLiteralAddressXip).toBe(0x081ca0d4);
      expect(boot.initialSp).toBe(0x04030000);
    });

    it("still refuses to fake execution on the real image", () => {
      const img = loadAb157xImage(loadPkg(golden.pkgName), loadRaw(golden.pkgName));
      const cpu = new StubCm4Core();
      expect(() => cpu.step()).toThrow(UnimplementedExecution);
      expect(img.mem.isLoaded(img.boot.entryXip)).toBe(true);
    });
  });
}

/* ------------------------------------------------------------------ */
/* v1.5.0 ULTRA (iCloud Connect / MagicPairing) real-image coverage.    */
/* The unpacked v1.5.0 segments live in ../.tmp/unpack{865,705}v150     */
/* (outside the repo); suites skip when absent. Analysis:               */
/* docs/icloud-connect-analysis.md §4.                                  */
/* ------------------------------------------------------------------ */

const V150_TMP = path.resolve(process.cwd(), "..", ".tmp");

function loadV150Raw(dirName: string): Uint8Array | null {
  const dir = path.join(V150_TMP, dirName);
  if (!fs.existsSync(dir)) return null;
  const parts: Uint8Array[] = [];
  for (let i = 0; i < 4; i++) {
    const file = fs.readdirSync(dir).find((f) => f.startsWith(`seg${i}_`));
    if (!file) return null;
    parts.push(new Uint8Array(fs.readFileSync(path.join(dir, file))));
  }
  const raw = new Uint8Array(parts.reduce((n, p) => n + p.length, 0));
  let off = 0;
  for (const p of parts) {
    raw.set(p, off);
    off += p.length;
  }
  return raw;
}

/** Decode a Thumb-2 B.W branch target (for hook-site assertions). */
function thumb2BranchTarget(word: number, siteAddr: number): number {
  const hw0 = word & 0xffff;
  const hw1 = (word >>> 16) & 0xffff;
  const s = (hw0 >> 10) & 1;
  const imm10 = hw0 & 0x3ff;
  const j1 = (hw1 >> 13) & 1;
  const j2 = (hw1 >> 11) & 1;
  const imm11 = hw1 & 0x7ff;
  const i1 = (~(j1 ^ s)) & 1;
  const i2 = (~(j2 ^ s)) & 1;
  let offset =
    (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1);
  if (offset & (1 << 24)) offset -= 1 << 25;
  return (siteAddr + 4 + offset) >>> 0;
}

const V150 = [
  {
    pkgName: "V310.1.865.10_ultra_fota.bin",
    tmpDir: "unpack865v150",
    version: "V310.1.865.10.ULTRA.v1.5.0",
    cm4Sha: "3b9599afaa52ee55b763e5a5cda70655aa6c5ebd516bb3c7a18e71ad71ac93f6",
    mpOriginXip: 0x0822f300,
    aacpHookSite: 0x0825aa72,
    awsHookSite: 0x0825bae0,
  },
  {
    pkgName: "V310.1.705.59_ultra_fota.bin",
    tmpDir: "unpack705v150",
    version: "V310.1.705.59.ULTRA.v1.5.0",
    cm4Sha: "9ee2c4efb55f0269c81ef31e15faa5b3a2e019127e40b119e9122167ab5e98da",
    mpOriginXip: 0x0822f2e0,
    aacpHookSite: 0x08257526,
    awsHookSite: 0x0825851c,
  },
] as const;

for (const golden of V150) {
  const raw = loadV150Raw(golden.tmpDir);
  describe.skipIf(!raw)(`Layer C — v1.5.0 ULTRA image (${golden.pkgName})`, () => {
    it("loads with all segment digests matching and the v1.5.0 version tag", () => {
      const img = loadAb157xImage(loadPkg150(golden.pkgName), raw!);
      expect(img.pkg.version).toBe(golden.version);
      expect(img.segments.every((s) => s.shaOk)).toBe(true);
      expect(img.segments[1].actualSha256).toBe(golden.cm4Sha);
      expect(img.boot.firstWord).toBe(0xd0d0f8df);
      expect(img.boot.initialSp).toBe(0x04030000);
    });

    it("carries the MagicPairing module at the documented flash region", () => {
      const img = loadAb157xImage(loadPkg150(golden.pkgName), raw!);
      // Module region is densely populated code (not stock AT handlers / zeros).
      expect(img.mem.isLoaded(golden.mpOriginXip)).toBe(true);
      expect(img.mem.read32(golden.mpOriginXip)).not.toBe(0);
      expect(img.mem.read32(golden.mpOriginXip + 0x1f80 - 4)).not.toBe(0);
    });

    it("hooks the AACP unknown-opcode and AWS RX paths into the module region", () => {
      const img = loadAb157xImage(loadPkg150(golden.pkgName), raw!);
      for (const site of [golden.aacpHookSite, golden.awsHookSite]) {
        const target = thumb2BranchTarget(img.mem.read32(site), site);
        expect(target).toBeGreaterThanOrEqual(golden.mpOriginXip);
        expect(target).toBeLessThan(golden.mpOriginXip + 0x1f80);
      }
    });
  });
}

describe("Layer C — loader with a synthetic v1.5.0-shape raw (always runs)", () => {
  it("loads the bundled v1.5.0 ULTRA package layout and exposes the MP region", () => {
    const pkgData = loadPkg150("V310.1.865.10_ultra_fota.bin");
    const pkg = parseFotaPackageEmu(pkgData);
    expect(pkg.version).toBe("V310.1.865.10.ULTRA.v1.5.0");
    const raw = new Uint8Array(unpackedSize(pkg));
    const dv = new DataView(raw.buffer);
    const cm4Off = pkg.movers[1].srcOffset - 0x1000;
    dv.setUint32(cm4Off, 0xd0d0f8df, true);
    dv.setUint32(cm4Off + 0xd4, 0x04030000, true);
    // Plant a marker at the MagicPairing module origin inside the CM4 segment
    // (flash 0x0822F300 → segment offset 0x22F300 − 0x1CA000).
    const mpOff = cm4Off + (0x22f300 - 0x1ca000);
    dv.setUint32(mpOff, 0x31504d41, true); // 'AMP1' as a recognisable marker word
    const img = loadAb157xImage(pkgData, raw);
    expect(img.segments.every((s) => !s.shaOk)).toBe(true);
    expect(img.boot.initialSp).toBe(0x04030000);
    expect(img.mem.read32(0x0822f300)).toBe(0x31504d41);
  });
});

describe("Layer C — loader with a synthetic raw (always runs)", () => {
  it("loads a crafted image, reports digest mismatches, and decodes the SP literal", () => {
    const pkgData = loadPkg("V310.1.865.10_fota.bin");
    const pkg = parseFotaPackageEmu(pkgData);
    const raw = new Uint8Array(unpackedSize(pkg));
    // Craft the CM4 prologue at its unpacked offset: LDR.W SP, [PC, #0xD0] + literal.
    const cm4Off = pkg.movers[1].srcOffset - 0x1000;
    const dv = new DataView(raw.buffer);
    dv.setUint32(cm4Off, 0xd0d0f8df, true);
    dv.setUint32(cm4Off + 0xd4, 0x20008000, true);
    const img = loadAb157xImage(pkgData, raw);
    expect(img.segments.every((s) => !s.shaOk)).toBe(true); // zeros are not the real segments
    expect(img.boot.initialSp).toBe(0x20008000);
    expect(img.boot.spLiteralAddressXip).toBe(0x081ca0d4);
    expect(img.boot.hasVectorTable).toBe(false);
  });

  it("rejects a raw whose size disagrees with the package layout", () => {
    const pkgData = loadPkg("V310.1.865.10_fota.bin");
    expect(() => loadAb157xImage(pkgData, new Uint8Array(0x1000))).toThrow(/size mismatch/i);
  });

  it("decodeCm4Boot on an empty map region throws instead of inventing values", () => {
    const mem = new MemoryMap();
    expect(() => decodeCm4Boot(mem, 0x1ca000)).toThrow(/unloaded address/i);
  });
});
