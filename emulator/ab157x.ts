/**
 * Layer C (AB157x) — REAL-image loader.
 *
 * Loads an *unpacked* AB157x image (the plaintext produced by
 * scripts/unpack_tb.py from a type-2 FOTA package — AES-CBC + LZMA, key from
 * the maintainer's local fota-keys.env, never committed) into the evidenced
 * flash memory map at the mover destinations, verifies every segment against
 * the package's TLV 0x0014 SHA-256 digests, and decodes how the CM4 image
 * actually boots.
 *
 * Boot reality of the real images (verified on S865 V310.1.865.10.CC and
 * S705 V310.1.705.59.CC plaintext): the CM4 segment does NOT start with a
 * Cortex-M vector table. It starts with the Reset_Handler code itself —
 * first instruction `LDR.W SP, [PC, #0xD0]` (bytes DF F8 D0 D0) — and the
 * initial stack pointer is a literal-pool word at CM4+0xD4 (0x04030000 on
 * both images: top of the CM4 SRAM at 0x04000000). The boot ROM / FOTA mover
 * jumps straight to the segment base; there is no reset-handler pointer to
 * decode. decodeCm4Boot() therefore reports the classic vector-table decode
 * honestly (not plausible — word 0 is an instruction) AND extracts the real
 * boot parameters from the reset code's literal pool.
 *
 * Execution is still NOT implemented: StubCm4Core.step() throws. This module
 * makes the loader real-data-correct; a Thumb-2 core is future work.
 */
import { createHash } from "node:crypto";
import { parseFotaPackageEmu, type EmuFotaPackage } from "./fotaPackage";
import { segmentLayout, unpackedSize, type SegmentLayout } from "./unpack";
import {
  EVIDENCED_REGIONS, FLASH_XIP_BASE, MemoryMap, decodeVectorTable,
  type MemoryRegion, type VectorTable,
} from "./cpu";

/** XIP address of unpacked offset 0 (build scripts: `BASE = 0x08122000`). */
export const UNPACKED_IMAGE_XIP_BASE = 0x08122000;

export interface LoadedSegment extends SegmentLayout {
  /** SHA-256 of the segment bytes sliced from the unpacked image. */
  actualSha256: string;
  /** True when actualSha256 equals the package TLV 0x0014 digest. */
  shaOk: boolean;
}

export interface Cm4BootInfo {
  /** CM4 segment base, XIP form (e.g. 0x081CA000) — where execution starts. */
  entryXip: number;
  /** CM4 segment base, masked flash form (e.g. 0x001CA000). */
  entryMasked: number;
  /** First 32-bit word at the entry: an instruction (0xD0D0F8DF on real images), NOT a stack pointer. */
  firstWord: number;
  /** Classic vector-table decode at the entry — reported, not trusted. */
  vectorTable: VectorTable;
  /** True only if the classic decode is plausible (false on every real AB157x image seen). */
  hasVectorTable: boolean;
  /** Initial SP loaded by Reset_Handler from its literal pool, or null if the entry code doesn't match that pattern. */
  initialSp: number | null;
  /** XIP address of the literal-pool word the initial SP was read from. */
  spLiteralAddressXip: number | null;
  /** Always null on real images: with no vector table there is no reset-handler pointer; the mover jumps to entryXip. */
  resetHandler: null;
  note: string;
}

/**
 * Decode the real CM4 boot parameters from a loaded memory map.
 * `cm4DstMasked` is the CM4 segment's mover destination (masked flash form).
 */
export function decodeCm4Boot(mem: MemoryMap, cm4DstMasked: number): Cm4BootInfo {
  const entryMasked = cm4DstMasked & 0x07ffffff;
  const entryXip = entryMasked | FLASH_XIP_BASE;
  const firstWord = mem.read32(entryXip);
  const vectorTable = decodeVectorTable(mem, entryXip);

  // Reset_Handler prologue on the real images: LDR.W SP, [PC, #imm12]
  //   hw0 = 0xF8DF (1111 1000 U101 1111: LDR literal, Rn = PC)
  //   hw1 = Rt(4) | imm12, Rt = 13 (SP)
  const hw0 = firstWord & 0xffff;
  const hw1 = (firstWord >>> 16) & 0xffff;
  let initialSp: number | null = null;
  let spLiteralAddressXip: number | null = null;
  if ((hw0 & 0xff7f) === 0xf85f) { // mask out the U (add/subtract) bit
    const rt = (hw1 >> 12) & 0xf;
    const u = (hw0 >> 7) & 1;
    const imm = hw1 & 0xfff;
    if (rt === 13) {
      spLiteralAddressXip = entryXip + 4 + (u ? imm : -imm);
      initialSp = mem.read32(spLiteralAddressXip);
    }
  }

  return {
    entryXip,
    entryMasked,
    firstWord,
    vectorTable,
    hasVectorTable: vectorTable.plausible,
    initialSp,
    spLiteralAddressXip,
    resetHandler: null,
    note: vectorTable.plausible
      ? "Entry carries a plausible classic vector table."
      : "No vector table at the CM4 base: word 0 is the Reset_Handler's first instruction " +
        "(LDR.W SP, [PC, #imm]); the initial SP comes from the literal pool and the boot " +
        "ROM / FOTA mover jumps directly to the segment base.",
  };
}

export interface Ab157xImage {
  pkg: EmuFotaPackage;
  mem: MemoryMap;
  segments: LoadedSegment[];
  boot: Cm4BootInfo;
  /** The evidenced flash regions (cpu.ts) this image was loaded into. */
  regions: MemoryRegion[];
}

/**
 * Load an unpacked AB157x image at its mover destinations.
 *
 * @param pkgData  The original FOTA package bytes (layout + digests source).
 * @param raw      The unpacked image (e.g. from scripts/unpack_tb.py).
 * Throws when the package header SHA is invalid, the family isn't AB157x,
 * or the raw size doesn't match the package's mover layout. Segment digest
 * mismatches are reported per segment (shaOk), not thrown — a corrupt raw
 * is exactly what the digests exist to detect.
 */
export function loadAb157xImage(pkgData: Uint8Array, raw: Uint8Array): Ab157xImage {
  const pkg = parseFotaPackageEmu(pkgData);
  if (!pkg.sha256Valid) throw new Error("Package header SHA-256 mismatch — refusing to load");
  const layout = segmentLayout(pkg);
  if (layout.length === 0 || layout[1]?.role !== "CM4 application") {
    throw new Error("Package layout is not an AB157x image (no CM4 application segment)");
  }
  const total = unpackedSize(pkg);
  if (raw.length !== total) {
    throw new Error(`Unpacked image size mismatch: got 0x${raw.length.toString(16)} bytes, package layout implies 0x${total.toString(16)}`);
  }
  const mem = new MemoryMap();
  const segments: LoadedSegment[] = layout.map((seg) => {
    const bytes = raw.subarray(seg.unpackedOffset, seg.unpackedOffset + seg.length);
    const actualSha256 = createHash("sha256").update(bytes).digest("hex");
    mem.load(seg.dstAddress, bytes);
    return { ...seg, actualSha256, shaOk: seg.sha256 !== null && actualSha256 === seg.sha256 };
  });
  const boot = decodeCm4Boot(mem, layout[1].dstAddress);
  return { pkg, mem, segments, boot, regions: EVIDENCED_REGIONS };
}
