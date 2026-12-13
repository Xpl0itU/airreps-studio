/**
 * Boot-region acceptance tests (Task AU).
 *
 * The machine maps the SOURCE-BUILT boot region (flash phys
 * [0, 0x14000), decomp/tools/bootregion_build.py output) via
 * setBootRegion(). These tests pin the boot acceptance on that
 * configuration:
 *
 *   - the registry index build succeeds (descriptor built flag 1,
 *     count 11, the six registered keys recorded);
 *   - the formerly faulting registry search (key 3) succeeds —
 *     twice, from get_base and get_size — and the boot continues
 *     past it with zero faults and zero asserts;
 *   - the new furthest point is a status poll: after the nine
 *     type-2 channel sends complete, the boot settles into the
 *     sysram loop at 0x04001696 that polls MMIO 0xA0070044,
 *     whose completion condition the peripheral models do not
 *     yet post. The sysram host-init task is NOT reached in this
 *     configuration within the budget: under the erased
 *     configuration (cm4.test.ts, AH4 pins) it ran only because
 *     the registry fault's handler path scheduled it; with the
 *     table present, bring-up reaches this poll first.
 *
 * The erased configuration's pins are unchanged (machine default:
 * no boot region mapped) and stay in cm4.test.ts.
 *
 * Skip-if-absent: needs the corpus (package + raw) and the build
 * output (run decomp/tools/bootregion_build.py first).
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "./machine";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const PKG_865 = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW_865 = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const haveAll = existsSync(RAW_865) && existsSync(PKG_865) && existsSync(BUILT);

const DESC = 0x04024694; // registry descriptor in sysram

function bootedMachine(): Ab1571Machine {
  const m = new Ab1571Machine();
  m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
  m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  m.boot();
  return m;
}

describe.skipIf(!haveAll)("boot region (source-built, mapped)", () => {
  it("setBootRegion validates the region length", () => {
    const m = new Ab1571Machine();
    expect(() => m.setBootRegion(new Uint8Array(0x13fff))).toThrow();
    expect(() => m.setBootRegion(new Uint8Array(0x14000))).not.toThrow();
    m.setBootRegion(null);
    expect(m.bootRegionImage).toBeNull();
  });

  it("unmapped reads stay erased; mapped reads return the built bytes", () => {
    const m = new Ab1571Machine();
    m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
    // phys 0 (masked alias): registry word0 of slot 0 is id 0.
    expect(m.read(0x08000000, 4).value).toBe(0xffffffff);
    m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
    expect(m.read(0x08000000, 4).value).toBe(0);
    // slot 3 base at phys 0x90+0x0C: the CM4 XIP base.
    expect(m.read(0x0800009c, 4).value).toBe(0x081ca000);
    // slot 5 base at phys 0xF0+0x0C (its top byte was the
    // registry-tiling recovery at intake).
    expect(m.read(0x080000fc, 4).value).toBe(0x084b1000);
    // terminator magic at phys 0x210: "DUMMYEND" low word.
    expect(m.read(0x08000210, 4).value).toBe(0x4d4d5544);
  });

  it("boot acceptance: index builds, search(3) found, zero faults, furthest point is the 0xA0070044 status poll", () => {
    const m = bootedMachine();
    m.addBreak(0x081e5a68, 16); // registry search entries
    m.addBreak(0x08267e20, 4); // assert entry
    m.addBreak(0x081d10bc, 4096); // channel-send wrapper
    m.addBreak(0x04000120, 4); // sysram host-init entry
    while (!m.core.halted && m.core.cycles < 120_000_000) m.runCycles(5_000_000);

    // Index build succeeded: built=1, count=11, index and the
    // registered-key table recorded (6 keys: {0,1,3,4,8,9}).
    expect(m.read(DESC + 0x00, 4).value).toBe(1);
    expect(m.read(DESC + 0x04, 4).value).toBe(11);
    expect(m.read(DESC + 0x08, 4).value).toBe(0x1420b610);
    expect(m.read(DESC + 0x0c, 4).value).toBe(0x083222e4);
    expect(m.read(DESC + 0x10, 4).value).toBe(6);

    // search(3) ran twice (get_base, then get_size) and did not
    // fault — the AH4 MemManage fault is gone in this configuration.
    const searches = m.breakHits.filter((h) => h.pc === 0x081e5a68);
    expect(searches.length).toBe(2);
    expect(searches[0].instructions).toBe(1_421_852);
    expect(searches[0].regs[0]).toBe(3);
    expect(searches[0].regs[14]).toBe(0x081e5c03);
    expect(searches[1].instructions).toBe(1_421_899);
    expect(searches[1].regs[14]).toBe(0x081e5c2b);
    expect(m.faultEvents.length).toBe(0);
    expect(m.breakCount(0x08267e20)).toBe(0);

    // All nine type-2 channel sends completed (AH4 milestone kept).
    expect(m.breakCount(0x081d10bc)).toBe(9);

    // Furthest point (pinned, Task AU): the boot parks in the
    // sysram status-poll loop at 0x0400169C (thread mode), polling
    // MMIO 0xA0070044 — it consumes the rest of the budget there,
    // so the instruction count at 120M cycles is exact. Host-init
    // is not reached in this configuration (see file header).
    expect(m.core.lockup).toBeFalsy();
    expect(m.core.instructions).toBe(60_120_648);
    expect(m.core.pc).toBe(0x0400169c);
    expect(m.core.ipsr).toBe(0);
    expect(m.breakCount(0x04000120)).toBe(0);
    expect(m.read(0x0428fcdc, 1).value).toBe(1);
  }, 300_000);
});
