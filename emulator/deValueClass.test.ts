import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "./machine";
import { parseNvdmArea, liveItem } from "./nvdmParse";
import { reconstructSecurityRegisters } from "./securityReconstruction";

/**
 * Task DE — the value class Task DC bounded D1's remainder
 * to: always-readable inputs the model fixes at 0. This
 * file pins the census and sweep outcomes (fault-model.md,
 * Task DE addendum):
 *
 *  - Of the ten pin-bank words DC named, only three are
 *    inputs the firmware consumes (A203 +0xB30, +0xB60 and
 *    A222 +0x300, read by the sysram pin helper at
 *    0x04000C48, op 0); the rest are config registers the
 *    helper read-modify-writes (ops 1/2), where the model's
 *    store-only 0 is the firmware's own reset state.
 *  - The consumed input bits steer exactly two gates in
 *    bring-up: pin 54 (HIGH runs the pinmux-apply at
 *    0x040014B4 before each GPT setup) and the periodic
 *    pin scan at sysram 0x04001248, whose per-feature
 *    fallbacks (clock-field setters at RAM2 0x14200094,
 *    A204 power steps at 0x1420015C / 0x142003E0) run for
 *    every feature whose pin reads inactive. In the model
 *    (all pins LOW = active) six of the eight fallbacks
 *    already run; the all-HIGH sweep adds exactly
 *    f90(26) and f90(42).
 *  - The all-HIGH sweep (every DIN word reads all-ones,
 *    the maximal board-state divergence) over 700M cycles:
 *    no fault, the deliberate fatal never entered, and
 *    host-init never entered. The pin value class steers
 *    configuration, never a fault-class path.
 *  - A204 +0x200 is not a value-class member: bit 0 is a
 *    firmware-owned re-entry guard (the SAR calibration
 *    at RAM2 0x142007D6 sets it itself before trimming),
 *    and the two trim fields [29:24] / [20:16] are consumed
 *    branch-free (logged and published, never steered on).
 *    The calibration's own read sequence is pinned below.
 */

const CORPUS = resolve(process.cwd(), "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");
const haveAll = existsSync(RAW) && existsSync(PKG) && existsSync(BUILT) && existsSync(AREA1_FILE) && existsSync(FULL_IMAGE);

const HOST_INIT = 0x04000120;
const FATAL = 0x08267e20;
const APPLY = 0x040014b4;
const SCAN = 0x04001248;
const F90 = 0x14200094;
const F30 = 0x1420015c;
const F40 = 0x142003e0;
const DIN_WORDS = [0xa2030b00, 0xa2030b30, 0xa2030b60, 0xa2220300, 0xa2220330, 0xa2220360];

function genuine(): Ab1571Machine {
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

/** Model every DIN word as all-ones: the maximal board-state divergence. */
function allHigh(m: Ab1571Machine): void {
  const orig = m.read.bind(m);
  m.read = (addr: number, size: 1 | 2 | 4) => {
    const a = (addr & ~3) >>> 0;
    if (size === 4 && DIN_WORDS.includes(a)) return { value: 0xffffffff, wait: 1 };
    return orig(addr, size);
  };
}

describe.skipIf(!haveAll)("Task DE — the pin/status value class, censused and swept", () => {
  it("baseline scan: six of eight fallbacks run; f90(26) and f90(42) do not", () => {
    const m = genuine();
    for (const a of [SCAN, F90, F30, F40]) m.addBreak(a, 100000);
    m.boot();
    const core = m.core;
    while (core.instructions < 10_000_000 && m.faultEvents.length === 0) m.runCycles(500_000);
    expect(m.faultEvents).toEqual([]);
    expect(m.breakHits.filter(h => h.pc === SCAN).map(h => h.instructions)).toEqual([3_038_866, 3_062_264]);
    const ids = m.breakHits.filter(h => h.pc === F90).map(h => h.regs[0]);
    expect(ids).toEqual([18, 21, 29, 45, 18, 21, 29, 45]);
    expect(m.breakHits.filter(h => h.pc === F30).map(h => h.instructions)).toEqual([3_041_129, 3_064_527]);
    expect(m.breakHits.filter(h => h.pc === F40).map(h => h.regs[0])).toEqual([5, 5]);
  }, 300_000);

  it("all-HIGH scan: all eight fallbacks run — the sweep delta is exactly f90(26) + f90(42)", () => {
    const m = genuine();
    allHigh(m);
    for (const a of [SCAN, F90, F30, F40]) m.addBreak(a, 100000);
    m.boot();
    const core = m.core;
    while (core.instructions < 10_000_000 && m.faultEvents.length === 0) m.runCycles(500_000);
    expect(m.faultEvents).toEqual([]);
    expect(m.breakHits.filter(h => h.pc === SCAN).map(h => h.instructions)).toEqual([3_038_881, 3_062_091]);
    const ids = m.breakHits.filter(h => h.pc === F90).map(h => h.regs[0]);
    expect(ids).toEqual([18, 26, 42, 21, 29, 45, 18, 26, 42, 21, 29, 45]);
    expect(m.breakHits.filter(h => h.pc === F30).map(h => h.instructions)).toEqual([3_040_956, 3_064_166]);
    expect(m.breakHits.filter(h => h.pc === F40).map(h => h.regs[0])).toEqual([5, 5]);
  }, 300_000);

  it("all-HIGH full run: pin-54 apply runs, and 700M cycles bring no fault and no host-init", () => {
    const m = genuine();
    allHigh(m);
    for (const a of [HOST_INIT, FATAL, APPLY]) m.addBreak(a, 5000);
    m.boot();
    const core = m.core;
    while (core.cycles < 700_000_000 && m.faultEvents.length === 0) m.runCycles(20_000_000);
    expect(m.faultEvents).toEqual([]);
    expect(m.breakCount(HOST_INIT)).toBe(0);
    expect(m.breakCount(FATAL)).toBe(0);
    const apply54 = m.breakHits.filter(h => h.pc === APPLY && h.regs[0] === 54).map(h => h.instructions);
    expect(apply54).toEqual([1_074_248, 1_090_883, 1_382_578]);
  }, 600_000);

  it("A204 +0x200: the calibration sets bit 0 itself and SAR-trims both fields in a bounded loop", () => {
    const m = genuine();
    m.addWatch(0xa2040200, 0xa2040204, { reads: true, writes: false, limit: 100000 });
    m.boot();
    const core = m.core;
    while (core.instructions < 3_200_000 && m.faultEvents.length === 0) m.runCycles(500_000);
    expect(m.faultEvents).toEqual([]);
    const calib = m.watchHits
      .filter(h => h.pc >= 0x142007d6 && h.pc < 0x14200900)
      .map(h => h.value);
    const dedup = calib.filter((v, i) => i === 0 || v !== calib[i - 1]);
    expect(dedup[0]).toBe(0);
    expect(dedup).toContain(1); // bit 0 set by the firmware's own write, then read back
    expect(dedup[dedup.length - 1]).toBe(0x3f1f0101); // converged: [29:24]=0x3F, [20:16]=0x1F, bits 8+0 set
  }, 300_000);
});
