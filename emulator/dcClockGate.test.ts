/**
 * Task DC pins: the genuine trajectory's clock-gating order.
 *
 * The complete bring-up census (fault-model.md, Task DC
 * addendum) cleared access-before-clock-enable as the first
 * exception's mechanism. These pins hold the facts that
 * clearance rests on, so a future model change that alters
 * the ordering fails loudly instead of silently reopening
 * the question:
 *
 *  - the only CKSYS gate-enable events in the window are
 *    the two +0x288 writes at insns 3,036,597 (0x00010000)
 *    and 3,037,660 (0x00010100); +0x284 is only ever
 *    written 0;
 *  - the pre-gate blocks' first accesses (pin inputs, GPT,
 *    the A21E engine, A201) sit exactly where the census
 *    found them, all before the first gate event, none of
 *    them preceded by any gate write;
 *  - the first framework-gated block (A205) is first read
 *    after both gate events;
 *  - every MMIO word touched in the window falls inside a
 *    family the completeness audit's section 4.2 already
 *    classifies (no absent-aperture access);
 *  - the window runs fault-free.
 *
 * Construction is Task DB's genuine machine (both NVDM
 * areas from the evidence dump, the CK reconstruction,
 * security register 0x1A3 = 0x00, proven inert), CM4-only —
 * instruction-identical to the integrated run B through
 * the first completion waiter.
 */
import { describe, expect, it } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "./machine";
import { parseNvdmArea, liveItem } from "./nvdmParse";
import { reconstructSecurityRegisters } from "./securityReconstruction";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");
const haveAll = existsSync(RAW) && existsSync(PKG) && existsSync(BUILT) && existsSync(AREA1_FILE) && existsSync(FULL_IMAGE);

function genuineMachine(): Ab1571Machine {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  const recs = parseNvdmArea(area1);
  const items = new Map<string, Uint8Array>();
  for (const id of ["2000", "2016", "2017", "2018", "201C", "201D", "201E"]) items.set(id, liveItem(recs, "AB15", id)!);
  const regs = reconstructSecurityRegisters(items);
  regs[0x1a3] = 0;
  const m = new Ab1571Machine();
  m.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  m.setNvdmArea(area1);
  m.setNvdmArea0(full.slice(0x7f0000, 0x800000));
  m.setSecurityRegisters(regs);
  return m;
}

function isMmio(addr: number): boolean {
  if (addr >= 0xa0000000 && addr < 0xb0000000) return true;
  if (addr >= 0xe0000000 && addr < 0xe0200000) return true;
  if (addr >= 0x40000000 && addr < 0x60000000) {
    const phys = addr & 0x0fffffff;
    if (phys >= 0x04000000 && phys < 0x04030000) return false;
    if (phys >= 0x04200000 && phys < 0x042c0000) return false;
    if (phys >= 0x04500000 && phys < 0x04700000) return false;
    return true;
  }
  return false;
}

// The audit section 4.2 families (word ranges).
const FAMILIES: [number, number][] = [
  [0xa0010000, 0xa001ffff], [0xa0020000, 0xa002ffff],
  [0xa0040000, 0xa007ffff], [0xa00a0000, 0xa00affff],
  [0xa00c0000, 0xa00dffff], [0xa2010000, 0xa213ffff],
  [0xa21e0000, 0xa224ffff], [0xe0000000, 0xe000ffff],
  [0xe0101000, 0xe0101007], [0xe0180000, 0xe019ffff],
];

interface Touch { insn: number; pc: number; value: number }

describe.skipIf(!haveAll)("Task DC clock-gate order pins", () => {
  it("gate timeline, pre-gate first accesses, no wild apertures, fault-free window", () => {
    const m = genuineMachine();
    const firstRead = new Map<number, Touch>();
    const firstWrite = new Map<number, Touch>();
    const gate288: { insn: number; value: number }[] = [];
    const gate284: { insn: number; value: number }[] = [];
    const origRead = m.read.bind(m);
    const origWrite = m.write.bind(m);
    const core = m.core;
    m.read = (addr: number, size: 1 | 2 | 4) => {
      const r = origRead(addr, size);
      if (isMmio(addr)) {
        const key = (addr & ~3) >>> 0;
        if (!firstRead.has(key)) firstRead.set(key, { insn: core.instructions, pc: core.pc >>> 0, value: r.value >>> 0 });
      }
      return r;
    };
    m.write = (addr: number, size: 1 | 2 | 4, value: number) => {
      const r = origWrite(addr, size, value);
      if (isMmio(addr)) {
        const key = (addr & ~3) >>> 0;
        if (!firstWrite.has(key)) firstWrite.set(key, { insn: core.instructions, pc: core.pc >>> 0, value: value >>> 0 });
        if (key === 0xa2020288) gate288.push({ insn: core.instructions, value: value >>> 0 });
        if (key === 0xa2020284) gate284.push({ insn: core.instructions, value: value >>> 0 });
      }
      return r;
    };
    m.boot();
    while (core.instructions < 215_000_000 && m.faultEvents.length === 0) m.runCycles(2_000_000);

    expect(m.faultEvents).toEqual([]);

    // The gate timeline: exactly two enable events before the
    // synchroniser's no-change rewrites; +0x284 only ever 0.
    expect(gate288[0]).toEqual({ insn: 3_036_597, value: 0x00010000 });
    expect(gate288[1]).toEqual({ insn: 3_037_660, value: 0x00010100 });
    expect(gate288.every((g) => g.value === 0x00010000 || g.value === 0x00010100)).toBe(true);
    expect(gate284.every((g) => g.value === 0)).toBe(true);

    const fr = (addr: number) => firstRead.get(addr);
    const fw = (addr: number) => firstWrite.get(addr);
    const FIRST_GATE = 3_036_597;

    // Pre-gate first accesses, all before the first gate event.
    expect(fr(0xa2030b10)).toEqual({ insn: 1_069_900, pc: 0x04000cea, value: 0 });
    expect(fr(0xa2220310)).toEqual({ insn: 1_072_630, pc: 0x04000cea, value: 0 });
    expect(fr(0xa2040200)).toEqual({ insn: 1_074_093, pc: 0x081ce2fa, value: 0 });
    expect(fw(0xa2130208)).toEqual({ insn: 1_074_248, pc: 0x04000a60, value: 0xc });
    expect(fr(0xa2130218)).toEqual({ insn: 1_074_256, pc: 0x04000a66, value: 0x11e });
    expect(fw(0xa21e0008)).toEqual({ insn: 1_383_220, pc: 0x04001d9c, value: 0 });
    expect(fw(0xa2010a00)).toEqual({ insn: 2_119_142, pc: 0x081d6ea2, value: 1 });
    for (const t of [fr(0xa2030b10)!, fr(0xa2220310)!, fr(0xa2040200)!, fw(0xa2130208)!, fw(0xa21e0008)!, fw(0xa2010a00)!]) {
      expect(t.insn).toBeLessThan(FIRST_GATE);
    }

    // The first framework-gated block is first read only
    // after both gate events.
    expect(fr(0xa2050004)!.insn).toBe(3_041_131);
    expect(fr(0xa2050004)!.insn).toBeGreaterThan(gate288[1].insn);

    // No touched word outside the classified families.
    const touched = new Set([...firstRead.keys(), ...firstWrite.keys()]);
    expect(touched.size).toBe(364);
    for (const a of touched) {
      expect(FAMILIES.some(([lo, hi]) => a >= lo && a <= hi)).toBe(true);
    }
  }, 1_500_000);
});
