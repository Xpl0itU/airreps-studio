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
 *   - Task BM: the BK wall is characterised and gone. The
 *     "read" was a WRITE: host-init formats the blank NVDM
 *     area at region 7 (the 12-byte header read returned all
 *     0xFF), and the failing operation is the checked Page
 *     Program of the 4-byte "NVDM" magic at phys 0x7F0000 —
 *     it failed its verify because model 7's data path never
 *     mutated the flash array. Model 7 now carries the write
 *     side (peripherals.ts): WREN/WRDI move a write-enable
 *     latch, Page Program / Sector Erase / Block Erase /
 *     Chip Erase apply to the machine's flash store at the
 *     finalise commit posting — which replaces BK's
 *     acknowledge posting as the transfer execution point
 *     for responses too (the boot's window log shows every
 *     stream staged after its start request, before the
 *     commit; BK's deposit only worked because the staging
 *     word overwrote the deposited byte with the value the
 *     status function needed). RDSR/RDSR2 answer the
 *     modelled status registers (SR1: WIP 0, WEL = latch;
 *     SR2: 0) — the bits the driver's program-status
 *     function gates on. The NVDM format completes, the
 *     firmware scans the stock NVDM segment (region 1,
 *     32 units) and the boot advances ~7.1M instructions to
 *     a new wall: a fatal assert at line 501 (strings at
 *     0x0600411D/0x060040ED, a different file) during that
 *     scan, parking in the same handler WFI. See
 *     docs/fault-model.md (Task BM addendum).
 *   - Task BN: the line-501 wall is characterised — and it
 *     is not in the scan. The scan completes: the stock
 *     segment parses cleanly under the scanner's own rules
 *     (header word at +4, state byte at +8 per unit; units
 *     0..13 data-bearing with state 0xE0, units 14..31 free
 *     with state 0xFE — a well-formed free tail, the last
 *     unit's 0xFE included). Host-init continues into a
 *     factory-configuration init chain whose fourth reader
 *     (flash 0x081D1EE0) requires the byte at storage offset
 *     0x1A3 to differ from 0xFF — and that offset is not
 *     NVDM: the storage layer's checked reads land in the
 *     flash part's security registers (Read Security
 *     Register, opcode 0x48; offset 0x1A3 = register 2,
 *     byte 0xA3), a factory-programmed space no corpus
 *     artefact holds. Model 7 now implements 0x48 (dummy
 *     byte + register byte from the machine's
 *     security-register store); the store starts blank, so
 *     the byte is genuinely 0xFF, the assert is the
 *     firmware's designed response to an unprogrammed
 *     module, and every pin below stands unchanged. See
 *     docs/fault-model.md (Task BN addendum).
 *   - Task BR: both of Task BQ's emulator defects are fixed.
 *     The flash store is segment-accurate (machine.ts), so the
 *     NVDM scan reads the real segment and the by-name
 *     directory is built in full (320 entries, marker 0xFC —
 *     asserted below); and the core's hint/IT decode is
 *     corrected (cm4.ts), which removes the storage-read
 *     over-deposit that corrupted each unit's last directory
 *     entry AND the handler's fake "WFI park" (the halfword
 *     at 0x082676CE is ITTTE EQ, not a WFI). The boot reaches
 *     the same line-501 assert earlier (7,809,092) and then
 *     stays in the UsageFault context's poll loop until the
 *     cycle budget ends — the furthest-point pins below are
 *     the budget-bound totals, re-pinned with reasons inline.
 *     See docs/fault-model.md (Task BR addendum).
 *   - Task CH: the GPT counters now run at their
 *     firmware-proven 32.768 kHz rate (peripherals.ts model
 *     1) instead of microseconds at the core clock. The
 *     trajectory is unchanged — same assert, fault, search /
 *     send / host-init counts and NVDM directory — but every
 *     GPT-mediated delay spins ~30.5x more polls, so the
 *     instruction indices and the budget-bound total are
 *     re-pinned with reasons inline (assert entry now at
 *     17,253,287; total 63,824,827).
 *   - Task DX: the furthest-point pin moved once more —
 *     Task CW's model 5b completes this configuration's
 *     handler poll too, the fifth boot to show the
 *     mechanism Task DA re-characterised for the four
 *     cm4.test.ts boots. The line-501 assert's handler
 *     ends in the same waiter (0x081CBC74) polling the
 *     subsystem block's +0x20 bit 16, and the firmware
 *     arms kind 1 itself during bring-up (the profile
 *     setter's +0x48 write, value 0x177 at instruction
 *     3,064,852), so under the modelled completion
 *     contract the bit posts and the wait returns: the
 *     handler never parks, it cycles its full service
 *     body in the UsageFault context (ipsr 6) until the
 *     budget ends — the same end-state shape as the
 *     genuine boot's accepted idle (Task DL). The
 *     pre-5b park at 0x081CBC84 was the store-only +0x20
 *     model's artefact. Re-pinned below with the phase
 *     identity and a liveness continuation, Task DA
 *     style. See docs/fault-model.md (Task DX addendum).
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

  it("boot acceptance: index builds, search(3) found, op block crossed, storage probe completes, host-init reached, NVDM directory fully built, furthest point is the fatal assert, whose handler cycles its service body (Tasks AZ/BI/BK/BM, re-pinned by BR, re-characterised by DX)", () => {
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
    // First two searches at 1,421,857 / 1,421,904 (Task BR:
    // +5 over the AZ/BK-era pins — the corrected IT-block
    // executions in bring-up reach the same searches five
    // instructions later; the searches themselves are
    // unchanged in count, key and callers).
    // RE-PINNED by Task CH (searches now at 3,386,517 /
    // 3,386,564): the GPT counters run at their proven
    // 32.768 kHz rate, so bring-up's GPT-mediated delays spin
    // ~1.96M more instructions before the first search; the
    // searches are unchanged in count, key and callers.
    expect(searches[0].instructions).toBe(3_386_517);
    expect(searches[0].regs[0]).toBe(3);
    expect(searches[0].regs[14]).toBe(0x081e5c03);
    expect(searches[1].instructions).toBe(3_386_564);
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
    // Exactly one assert in the whole run: the Task BM wall
    // (line 501, in the NVDM segment scan) pinned below —
    // not at the searches, which all succeed.
    expect(m.breakCount(0x08267e20)).toBe(1);

    // The NVDM by-name directory for area 1 (RAM2 0x1420C468,
    // 600 entries x 5 bytes) is fully built (Task BR): the
    // scan reads the real segment through the segment-
    // accurate flash store, the per-unit walker runs for the
    // 14 data units, and all 320 item entries carry the
    // live marker 0xFC — including each unit's last item,
    // whose entry the storage-read over-deposit (Task BQ
    // defect 2, the core's ITT EQ misdecode in the memcpy
    // tail) used to leave born-free at 0xFF.
    for (let e = 0; e < 320; e++) {
      expect(m.read(0x1420c468 + e * 5, 1).value).toBe(0xfc);
    }

    // All nine type-2 channel sends completed (AH4 milestone kept).
    expect(m.breakCount(0x081d10bc)).toBe(9);

    // Furthest point (pinned, Task BM): the 0xA0070044 poll is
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
    // 2,748,351 through the same wrapper/shim/service chain).
    // The Task BK wall behind that — mislabelled a read: the
    // NVDM format's checked Page Program of the "NVDM" magic
    // at phys 0x7F0000 failing its data-polling verify — is
    // also gone: model 7's write side applies program/erase
    // effects to the flash store at the finalise commit
    // posting, and RDSR/RDSR2 answer the modelled status
    // registers the program path polls (Task BM addendum).
    // The format completes (48 wrapper entries, 240 storage
    // operations in the instrumented run), the firmware then
    // scans the stock NVDM segment — region 1 (base
    // 0x08408000 = the package NVDM segment at phys 0x408000),
    // reading header fields at offsets 4 and 8 of each of its
    // 32 units. The scan's last storage read (unit idx 0x1F,
    // offset 8, one byte: 0xFE) entered at instruction
    // 8,358,241. Task BN: the scan completes there — the
    // segment is well-formed under the scanner's rules
    // (units 0..13 data-bearing, state byte 0xE0; units
    // 14..31 free, state byte 0xFE) — and host-init
    // continues for ~1.57M instructions (mostly the syslog
    // port's byte-streaming) into a factory-configuration
    // init chain, whose fourth reader (flash 0x081D1EE0)
    // dies on the firmware's own fatal assert at line 501
    // (assert strings at 0x0600411D/0x060040ED — a different
    // file from the line-452 assert's): the reader requires
    // the byte at storage offset 0x1A3 to differ from 0xFF,
    // and that offset addresses the flash part's security
    // registers (opcode 0x48; register 2, byte 0xA3) — a
    // factory-programmed space the corpus does not hold, so
    // the modelled part is blank and the byte is genuinely
    // 0xFF. The assert is entered at instruction 9,925,169;
    // the handler deliberately crashes (store to 0xFFFFFFF1
    // — the single fault event) and the core parks in the
    // handler's WFI at flash 0x082676D0 in the UsageFault
    // context (ipsr 6) at instruction 9,936,039 — long before
    // the 120M-cycle budget, so the count is exact. See
    // docs/fault-model.md (Task BN addendum).
    // RE-PINNED by Task BP (was 9,935,675 / assert entry
    // 9,924,870): the decoder ate the `bls.w` at flash
    // 0x08261BD8 in main's registry loop (F240 8085 matches
    // the MOVW template in hw0) as a MOVW into r0, so the
    // loop's back-edge never fired; with the branch honoured
    // the loop iterates as written and the same wall is
    // reached 364 instructions later (cycle 21,668,516).
    // Every qualitative pin is unchanged: same assert, same
    // fault event, same park address/context, host-init
    // entry count 1, log-level byte 4.
    // RE-PINNED by Task BR (both of Task BQ's defects landed):
    // (1) the CM4 flash store is segment-accurate, so the
    // scan above now reads the REAL segment — every unit
    // takes its data path instead of the erased-byte repair
    // path, the per-unit walker runs and builds the by-name
    // directory (pinned below: all 320 entries carry marker
    // 0xFC) — and the same line-501 assert is reached
    // ~2.1M instructions earlier, at 7,809,092. The two
    // search pins above moved +5 with the corrected IT
    // executions in bring-up. (2) The handler's "WFI park"
    // was the core's hint-decode defect (the ITTTE EQ at
    // 0x082676CE misread as a WFI); the handler now completes
    // its crash-record work and the core remains in the
    // UsageFault context in the poll loop at flash
    // 0x081CBC7C until the 120M-cycle budget ends — the
    // furthest point is budget-bound at 66,135,342
    // instructions, pc 0x081CBC80, ipsr 6. Same assert, same
    // single fault event, host-init entry count 1, log-level
    // byte 4. See docs/fault-model.md (Task BR addendum).
    // RE-PINNED by Task CH (GPT counters at their proven
    // 32.768 kHz rate; was 66,135,342 / pc 0x081CBC80): the
    // same line-501 assert is now entered at instruction
    // 17,253,287 (+9,444,195 — the storage/NVDM path's
    // GPT-mediated waits spin ~30.5x more polls per tick;
    // GPT block-0 reads over the run: 65,985 -> 2,010,567,
    // at ~4.9 instructions per poll), and the budget-bound
    // total falls to 63,824,827 because those spins consume
    // cycles the handler poll loop previously used, cutting
    // the loop at pc 0x081CBC86. Every qualitative pin is
    // unchanged: same assert (count 1), same single fault
    // event, 16 recorded searches, 9 sends, host-init entry
    // count 1, log-level byte 4, the full NVDM directory.
    expect(m.core.lockup).toBeFalsy();
    expect(m.core.halted).toBeNull();
    // RE-PINNED by Task CM (was 63,824,827 / pc 0x081CBC86;
    // assert entry 17,253,287 -> 17,307,263): model 9 posts
    // the A208 commit busy bit (+0x74 bit 8) for the modelled
    // 10 µs, so each of the 62 commit polls spins (~1,477
    // reads of +0x74 over the run vs ~197 stored-0 exits)
    // instead of exiting immediately. The spins consume cycles
    // the handler poll loop previously used, so the
    // budget-bound total falls and cuts the loop at
    // pc 0x081CBC84. Every qualitative pin is unchanged: same
    // assert (count 1), same single fault event, 16 searches,
    // 9 sends, host-init entry 1, log-level byte 4, full NVDM
    // directory.
    // RE-CHARACTERISED by Task DX (was 63,814,595 /
    // pc 0x081CBC84): Task CW's model 5b (commit
    // efc2041) completes this handler's +0x20
    // completion poll, exactly as it did for the four
    // cm4.test.ts boots Task DA re-characterised. The
    // firmware arms kind 1 during bring-up — the
    // profile setter at 0x081CC1F0 writes 0x177 to
    // +0x48 (bit 8 set) at instruction 3,064,852,
    // after the reset helper at 0x081CC366/0x081CC374
    // clears +0x20 and +0x48 — so the completion bit
    // (bit 16) posts 10 µs later and latches. When
    // the line-501 assert's handler reaches the
    // waiter at 0x081CBC74 the wait returns at once,
    // and the handler cycles its full service body
    // (sysram, RAM2-alias code, flash service
    // functions) in the UsageFault context until the
    // budget ends; the service passes re-run the
    // reset/arm cycle (next arm at instruction
    // 17,608,199), so the wait keeps completing.
    // Steady rate after the assert: ~2,358,410
    // instructions per 5M cycles — the handler-body
    // rate Task DA measured on the mapped
    // configuration. Every qualitative pin is
    // unchanged: same assert (count 1, entry
    // 17,307,263 — pinned below), same single fault
    // event, 16 searches, 9 sends, host-init entry 1,
    // log-level byte 4, full NVDM directory. The
    // total and pc below are the deterministic phase
    // at the budget cut; the posted-bit fingerprint
    // and the continuation prove the mechanism and
    // the cycle's liveness.
    expect(m.core.instructions).toBe(56_107_034);
    expect(m.core.cycles).toBe(120_000_022);
    expect(m.core.pc).toBe(0x14201dca);
    expect(m.core.ipsr).toBe(6);
    expect(m.read(0xa0040020, 4).value).toBe(0x10000);
    expect(
      m.breakHits.filter((h) => h.pc === 0x08267e20)[0].instructions,
    ).toBe(17_307_263);
    expect(m.faultEvents.length).toBe(1);
    expect(m.faultEvents[0].exc).toBe(6);
    expect(m.faultEvents[0].addr).toBe(0xfffffff1);
    expect(m.breakCount(0x04000120)).toBe(1);
    expect(m.read(0x0428fcdc, 1).value).toBe(4);
    // Liveness continuation (Task DA pattern): ten
    // 1M-cycle samples visit the handler's service
    // body (7 distinct pcs in the characterisation
    // run: sysram 0x040005F8–0x0400097E, flash
    // 0x081CFCxx–0x081E50A0, RAM2 0x14201DCA), never
    // the waiter loop, still in the UsageFault
    // context with the single fault.
    const phases = new Set<number>();
    for (let i = 0; i < 10; i++) {
      m.runCycles(1_000_000);
      phases.add(m.core.pc);
    }
    expect(phases.size).toBeGreaterThanOrEqual(3);
    expect(
      [...phases].every((p) => p >= 0x081cbc74 && p <= 0x081cbc8c),
    ).toBe(false);
    expect(m.faultEvents.length).toBe(1);
    expect(m.core.ipsr).toBe(6);
    expect(m.core.halted).toBeNull();
  }, 300_000);
});
