/**
 * Layer C — AB1562 loader (implemented + tested). Execution: this
 * file's CpuCore stub stays a stub (no boot is modelled — boot needs
 * the stage-1 region-TLB programming the core cannot yet represent),
 * but function-level execution of the real image on the Xtensa core
 * exists and is verified: see emulator/ab1562mp.test.ts and
 * dsp-emu/docs/xtensa-execution.md (Task BA section).
 *
 * IMPORTANT CORRECTION vs the AB157x layer: the AB1562 application is NOT
 * ARM Cortex-M code. Byte-level evidence from the unpacked S505/S305/S45
 * images (docs/firmware-analysis.md, AB1562 section):
 *  - No Cortex-M vector table exists anywhere in the image (whole-image scan).
 *  - ARM Thumb signatures are at chance level (`bx lr` 5× in 684k halfwords).
 *  - The code decodes coherently as Tensilica Xtensa windowed ABI
 *    (`entry`/`retw.n`/`call8`/`l32r` throughout; `retw.n` 14,452×), with
 *    HiFi DSP vector instructions (~4% of sampled decodes) in the same
 *    segment — a combined MCU+DSP image.
 *  - Runtime data addresses sit in a 0x28xxxxxx range (descriptor tables in
 *    seg1 rodata; seg0's address table stores 0x00282xxx forms).
 *  - Segment 0 is a header/config page (93.7% 0xFF), NOT a bootloader —
 *    no bootloader is shipped in these packages, and neither segment 0 nor
 *    segment 1 starts with executable code (both start with tables), so
 *    no entry point is claimed. Boot/entry on AB1562 happens from on-chip
 *    ROM / the mover mechanism, which we cannot observe from the package.
 *
 * What IS implemented here: loading an unpacked AB1562 image into a
 * MemoryMap at the mover-table flash destinations (0x14000 / 0x15000 /
 * 0x19B000 / 0x1A6000 — note these differ from AB157x), segment placement
 * verification, an ARM vector-table probe that honestly reports
 * "not plausible" for the real image, and a documented MMIO stub map.
 * Execution is an explicit stub: a future Xtensa core can implement the
 * CpuCore interface from cpu.ts; nothing here fakes instruction execution.
 */
import { MemoryMap, decodeVectorTable, UnimplementedExecution, type CpuCore, type MemoryRegion, type VectorTable } from "./cpu";
import { segmentLayout, unpackedSize, type SegmentLayout } from "./unpack";
import type { EmuFotaPackage } from "./fotaPackage";

/**
 * Peripheral/MMIO stub map for AB1562. HONESTY NOTE: no AB1562 register map
 * is public and none can be read from the image alone. The regions below are
 * address-space CONVENTIONS for a Xtensa LX-class SoC (peripheral space in
 * the 0x40000000+ range, data RAM evidenced at 0x28xxxxxx), recorded so a
 * future core has somewhere to hang stubs — every access currently throws
 * via the stub core; nothing is emulated behind these names yet.
 */
export const AB1562_MMIO_STUBS: MemoryRegion[] = [
  { name: "Data RAM / runtime data (evidenced range)", base: 0x28000000, length: 0x00100000, kind: "ram", evidence: "Descriptor tables in seg1 rodata hold 0x28022xxx/0x2812FFF0 addresses; seg0 address table stores 0x00282xxx forms (docs/firmware-analysis.md AB1562 §2)" },
  { name: "Peripheral MMIO (stub — no register map known)", base: 0x40000000, length: 0x10000000, kind: "mmio", evidence: "CONVENTION ONLY (Xtensa SoC peripheral space); no chip-evidenced addresses — stub, accesses unimplemented" },
  { name: "Internal flash (evidenced window)", base: 0x00000000, length: 0x00200000, kind: "flash", evidence: "Mover destinations 0x14000..0x1F6000 in all 12 AB1562 packages" },
];

export interface LoadedAb1562 {
  segments: SegmentLayout[];
  unpackedSize: number;
  /** Per-segment ARM vector-table probe (expected: not plausible — AB1562 is Xtensa). */
  vectorProbes: Array<{ index: number; dstAddress: number; probe: VectorTable | { error: string } }>;
}

/**
 * Load an unpacked AB1562 image (the byte stream scripts/unpack_tb.py
 * produces) into `mem` at the mover destinations from its package header.
 * Verifies each segment fits the unpacked image; returns the layout and
 * per-segment vector-table probes.
 */
export function loadAb1562Image(mem: MemoryMap, pkg: EmuFotaPackage, raw: Uint8Array): LoadedAb1562 {
  const segments = segmentLayout(pkg);
  const total = unpackedSize(pkg);
  if (raw.length !== total) {
    throw new Error(`Unpacked image size mismatch: got ${raw.length} bytes, mover table implies ${total}`);
  }
  for (const seg of segments) {
    mem.load(seg.dstAddress, raw.subarray(seg.unpackedOffset, seg.unpackedOffset + seg.length));
  }
  const vectorProbes = segments.map((seg) => {
    try {
      return { index: seg.index, dstAddress: seg.dstAddress, probe: decodeVectorTable(mem, seg.dstAddress) };
    } catch (e) {
      return { index: seg.index, dstAddress: seg.dstAddress, probe: { error: String(e) } };
    }
  });
  return { segments, unpackedSize: total, vectorProbes };
}

/**
 * Stub Xtensa core for AB1562: reset() records that there is no vector
 * table to fetch (Xtensa boots via a reset vector in ROM/flash windows we
 * cannot identify from the package), and step() refuses — no Xtensa
 * execution is implemented or claimed.
 */
export class StubXtensaCore implements CpuCore {
  readonly isa = "Tensilica Xtensa (windowed ABI) + HiFi DSP — identified, not executed";
  pc = 0; sp = 0;
  reset(_mem: MemoryMap, _vectorBase: number): VectorTable {
    throw new UnimplementedExecution(
      "AB1562 has no Cortex-M vector table (image scan: none exists) and no entry point is " +
      "identifiable from the FOTA package — boot is via on-chip ROM/mover. Reset cannot be modelled yet.",
    );
  }
  step(): never {
    throw new UnimplementedExecution(
      "Boot-level execution not implemented here: the stage-1 stub's region-TLB programming " +
      "exceeds the core's memory model (see dsp-emu/docs/xtensa-execution.md, Task BA). " +
      "Function-level execution of this image on XtensaCore is implemented and verified " +
      "(emulator/ab1562mp.test.ts); this CpuCore stub remains the honest boot placeholder.",
    );
  }
}
