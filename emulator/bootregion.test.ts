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
 *     past it;
 *   - Task AZ: the status poll that parked this configuration
 *     in Task AU (the sysram loop at 0x04001696 polling MMIO
 *     0xA0070044) is crossed — the operation block at
 *     0xA0070000 is peripheral model 7, and the second GPT
 *     block's counter (0xA2130418) is modelled with model 1.
 *     Bring-up reaches the sysram host-init task in the
 *     ordinary course (it arms log level 4) and performs
 *     further registry searches (eight in total).
 *   - Task BI: the fetch at address 0x50 that then stopped
 *     host-init (RAM2 object constructor → calloc → the sysram
 *     heap allocator's first-call path) was an emulator defect,
 *     not firmware behaviour: dpLogic's Rd=1111 discard set
 *     omitted CMN, so calloc's `cmn.w r0, #81` wrote r0+81 to
 *     the PC. Fixed in cm4.ts (synthetic regressions in
 *     cm4.test.ts); calloc and the allocator's first-call path
 *     now complete. The boot's new furthest point is the
 *     firmware's own fatal-assert path ~97K instructions later:
 *     host-init reads 12 bytes at registry region 7's base
 *     (0x087F0000) through the RAM2 bounded-read service, whose
 *     range check fails because its descriptor's limit word
 *     (RAM2 0x142094D4) is never initialised above zero in
 *     emulation; the wrapper asserts (line 437) and the assert
 *     handler's deliberate crash store (0xFFFFFFF1) parks the
 *     core in the same WFI park at flash 0x082676D0 (ipsr 6).
 *     Characterised in docs/fault-model.md (Task BI addendum);
 *     the descriptor's initialiser is the named next question.
 *     The erased configuration converges to the same park
 *     through its MemManage fault (cm4.test.ts).
 *   - Task BK: the descriptor's initialiser is identified and
 *     the wall is gone. The initialiser is the flash driver's
 *     probe chain — RAM2 storage-init wrapper (0x14200C88) →
 *     probe gate (flash 0x081CF1F4, armed by its scatter-loaded
 *     state byte −5) → constructor (flash 0x081CEF64), which
 *     reads the SPI flash's JEDEC ID through the operation
 *     block's transfer engine (RAM2 0x14200F2C), matches it
 *     against the firmware's own chip table (flash
 *     0x0830C6C0), and populates the descriptor from the
 *     matched geometry record (limit = 0x800000). It ran in
 *     emulation all along; it aborted because the engine's
 *     data path was store-and-return, so the ID read back as
 *     the command byte (0x9F) and matched nothing. Model 7 now
 *     carries the transfer contract (peripherals.ts, Task BK):
 *     the window is byte-accurate and the modelled flash
 *     deposits its response when the acknowledge posts (RDID
 *     answers the modelled chip's JEDEC ID, EF 60 17). The
 *     probe completes, the descriptor populates, the region-7
 *     read succeeds, and the boot advances ~150K instructions
 *     to a new wall: an NVDM read (wrapper at flash
 *     0x081E843C, key "NVDM", via the read entry at
 *     0x081E9326) asserts at line 452 and the run parks in the
 *     same handler WFI. See docs/fault-model.md (Task BK
 *     addendum).
 *
 * The erased configuration's pins stay in cm4.test.ts; Task AZ
 * re-pinned its end state there for the same model-1 reason
 * (the handler's own delay waited on the second GPT block).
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

  it("boot acceptance: index builds, search(3) found, op block crossed, storage probe completes, host-init reached, furthest point is the fatal-assert park (Tasks AZ/BI/BK)", () => {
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
    // Bring-up performs six further searches after the operation
    // block is crossed (Task AZ), and with the storage layer
    // alive the NVDM/storage paths perform eight more (Task BK):
    // sixteen entries in total.
    const searches = m.breakHits.filter((h) => h.pc === 0x081e5a68);
    expect(searches.length).toBe(16);
    expect(searches[0].instructions).toBe(1_421_852);
    expect(searches[0].regs[0]).toBe(3);
    expect(searches[0].regs[14]).toBe(0x081e5c03);
    expect(searches[1].instructions).toBe(1_421_899);
    expect(searches[1].regs[14]).toBe(0x081e5c2b);
    // The storage probe completed (Task BK): the descriptor's
    // limit word holds the matched geometry's total (0x800000),
    // its ops/context fields are populated, the probe gate's
    // state byte is back to 0 (probed), and the ID cell holds
    // the modelled chip's JEDEC ID (EF 60 17, byte 3 unused).
    expect(m.read(0x142094d4, 4).value).toBe(0x800000);
    expect(m.read(0x142094d8, 4).value).toBe(0x1420964c);
    expect(m.read(0x142094dc, 4).value).toBe(0x14209558);
    expect(m.read(0x14206d5a, 1).value).toBe(0);
    expect(m.read(0x142094bc, 4).value).toBe(0x001760ef);
    // Exactly one assert in the whole run: the Task BK wall
    // (NVDM read, line 452) pinned below — not at the
    // searches, which all succeed.
    expect(m.breakCount(0x08267e20)).toBe(1);

    // All nine type-2 channel sends completed (AH4 milestone kept).
    expect(m.breakCount(0x081d10bc)).toBe(9);

    // Furthest point (pinned, Task BK): the 0xA0070044 poll is
    // crossed (model 7) and the second GPT block's counter is
    // modelled (model 1), so bring-up reaches the sysram
    // host-init task (one entry, log level armed to 4). The
    // Task AZ wall — a fetch at address 0x50 inside calloc —
    // is gone: it was the core's CMN misdecode (see the file
    // header), and calloc + the heap allocator's first-call
    // path now complete. The Task BI wall behind it — the
    // bounded-read range check against a never-initialised
    // limit word — is also gone: the storage probe that
    // initialises the descriptor now completes, because model
    // 7 carries the operation block's transfer data path and
    // the modelled flash answers the probe's JEDEC ID read
    // (see the file header and docs/fault-model.md, Task BK
    // addendum). The 12-byte read at registry region 7's base
    // (0x087F0000) now succeeds (entered at instruction
    // 2,748,351 through the same wrapper/shim/service chain),
    // and the boot runs ~90K instructions further before it
    // dies on the firmware's own fatal assert in the NVDM
    // read path: the wrapper at flash 0x081E843C issues a
    // 4-byte read of the "NVDM" key through the read entry at
    // flash 0x081E9326, whose subtree logs and asserts at
    // line 452 (assert strings at 0x0601B203/0x0601B1CD, in
    // the corpus-missing BT string window). The assert
    // handler deliberately crashes (store to 0xFFFFFFF1 — the
    // single fault event) and the core parks in the handler's
    // WFI at flash 0x082676D0 in the UsageFault context
    // (ipsr 6) at instruction 2,849,804 — long before the
    // 120M-cycle budget, so the count is exact. What the NVDM
    // read path asserts on is the next wall's question; it is
    // characterised, not modelled, in the Task BK addendum.
    expect(m.core.lockup).toBeFalsy();
    expect(m.core.halted).toBe("wfi");
    expect(m.core.instructions).toBe(2_849_804);
    expect(m.core.pc).toBe(0x082676d0);
    expect(m.core.ipsr).toBe(6);
    expect(m.faultEvents.length).toBe(1);
    expect(m.faultEvents[0].exc).toBe(6);
    expect(m.faultEvents[0].addr).toBe(0xfffffff1);
    expect(m.breakCount(0x04000120)).toBe(1);
    expect(m.read(0x0428fcdc, 1).value).toBe(4);
  }, 300_000);
});
