/**
 * Layer C — Firmware execution scaffold (evidence-bounded).
 *
 * What the evidence supports (docs/firmware-analysis.md):
 *  - AB1571AM application code is ARM Cortex-M4 ("CM4") code: Studio calls the
 *    main partition "CM4", and scripts/build_ultra_launch.py patches Thumb-2
 *    instructions in it (e.g. `01207047` = movs r0,#1; bx lr) and mentions
 *    "Unicorn ARM verification" of the unpacked image.
 *  - BUT the FOTA payload that carries that code is AES-CBC encrypted and
 *    LZMA-compressed, and the key/IV are NOT in this repo (the community
 *    builders take FOTA_KEY_HEX/FOTA_IV_HEX from their local environment).
 *    Without the key there is no plaintext code to execute, so a cycle- or
 *    instruction-accurate CPU is NOT claimed here.
 *
 * This module therefore provides: a flash memory map built from evidenced
 * addresses, a partition loader (for an *unpacked* image, if one is ever
 * supplied), ARM vector-table decoding, and a stub CPU whose step() fails
 * loudly instead of faking execution.
 */

export interface MemoryRegion { name: string; base: number; length: number; kind: "flash" | "ram" | "mmio" | "unknown"; evidence: string }

/** Flash is memory-mapped with bit 27 (0x08000000) set in build-script addresses; RACE/FOTA use the masked form. */
export const FLASH_XIP_BASE = 0x08000000;

export const EVIDENCED_REGIONS: MemoryRegion[] = [
  { name: "Bootloader & partition table", base: 0x00000000, length: 0x00014000, kind: "flash", evidence: "src/lib/dumper.ts DUMP_PRESETS[bootloader]" },
  { name: "Mover region 0 (dst)", base: 0x00014000, length: 0x000a8000, kind: "flash", evidence: "FOTA TLV 0x0012 mover[0] in all 6 bundled packages" },
  { name: "CM4 application (active)", base: 0x001ca000, length: 0x0019d000, kind: "flash", evidence: "FOTA mover[1]; models.ts activePartitions.cm4 (length 0x195000 on S705)" },
  { name: "NVDM (mover dst)", base: 0x00408000, length: 0x00020000, kind: "flash", evidence: "FOTA mover[2] in all 6 bundled packages" },
  { name: "ROFS chimes (active)", base: 0x0046f000, length: 0x00032000, kind: "flash", evidence: "FOTA mover[3]; models.ts activePartitions.rofs" },
  { name: "FOTA staging partition", base: 0x004a0000, length: 0x00260000, kind: "flash", evidence: "DemoTransport FOTA_TWS_QUERY_PARTITION reply (transport.ts)" },
  { name: "NVDM/settings dump region", base: 0x007e0000, length: 0x00020000, kind: "flash", evidence: "src/lib/dumper.ts DUMP_PRESETS[nvdm-config]" },
  { name: "Full internal flash", base: 0x00000000, length: 0x00800000, kind: "flash", evidence: "dumper.ts full-8mb preset: 8 MB internal SPI flash" },
];

export class MemoryMap {
  private regions = new Map<number, Uint8Array>();
  constructor(readonly size = 0x00800000) {}
  /** Load an unpacked partition image at a (masked) flash address. */
  load(base: number, image: Uint8Array): void {
    const masked = base & 0x07ffffff;
    const buf = new Uint8Array(image.length); buf.set(image);
    this.regions.set(masked, buf);
  }
  read32(addr: number): number {
    const masked = addr & 0x07ffffff;
    for (const [base, buf] of this.regions) {
      if (masked >= base && masked + 4 <= base + buf.length) {
        return (buf[masked - base] | (buf[masked - base + 1] << 8) | (buf[masked - base + 2] << 16) | (buf[masked - base + 3] << 24)) >>> 0;
      }
    }
    throw new Error(`MemoryMap: read32 from unloaded address 0x${addr.toString(16)}`);
  }
  isLoaded(addr: number): boolean {
    const masked = addr & 0x07ffffff;
    for (const [base, buf] of this.regions) if (masked >= base && masked < base + buf.length) return true;
    return false;
  }
}

export interface VectorTable { initialSp: number; resetHandler: number; plausible: boolean; why: string }

/** Decode an ARM Cortex-M vector table at `base`: [0]=initial SP, [1]=reset handler (Thumb bit set). */
export function decodeVectorTable(mem: MemoryMap, base: number): VectorTable {
  const initialSp = mem.read32(base);
  const resetHandler = mem.read32(base + 4);
  const spPlausible = initialSp >= 0x20000000 && initialSp < 0x20100000 && initialSp % 8 === 0;
  const resetPlausible = (resetHandler & 1) === 1 && mem.isLoaded(resetHandler & ~1);
  return {
    initialSp, resetHandler,
    plausible: spPlausible && resetPlausible,
    why: `SP 0x${initialSp.toString(16)} ${spPlausible ? "in SRAM range, 8-aligned" : "NOT in expected SRAM range/alignment"}; reset 0x${resetHandler.toString(16)} ${resetPlausible ? "Thumb, in loaded flash" : "not a loaded Thumb address"}`,
  };
}

export class UnimplementedExecution extends Error {}

export interface CpuCore {
  readonly isa: string;
  reset(mem: MemoryMap, vectorBase: number): VectorTable;
  step(): never;
}

/**
 * Stub Cortex-M4 core: reset() performs the evidenced part (vector-table fetch)
 * and step() refuses — no instruction execution is implemented or claimed until
 * a plaintext image (unpacked with the out-of-repo AES key) and a register-level
 * spec are available. A future Unicorn/TS ARM core can implement this interface.
 */
export class StubCm4Core implements CpuCore {
  readonly isa = "ARMv7E-M (Cortex-M4, Thumb-2) — identified, not executed";
  pc = 0; sp = 0;
  reset(mem: MemoryMap, vectorBase: number): VectorTable {
    const vt = decodeVectorTable(mem, vectorBase);
    this.sp = vt.initialSp; this.pc = vt.resetHandler & ~1;
    return vt;
  }
  step(): never {
    throw new UnimplementedExecution(
      "CPU execution not implemented: no Thumb-2 core exists yet. Plaintext CM4 images ARE available locally (see ab157x.ts, which loads them for real); executing them is future work. See emulator/README.md roadmap.",
    );
  }
}
