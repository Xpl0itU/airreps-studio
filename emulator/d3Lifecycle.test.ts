/**
 * D3 attempt (Tasks CU + CW) — the virtual-host connection
 * lifecycle, attempted from the genuine boot (Task CR/CS run C
 * configuration: genuine NVDM areas 0+1, the CK reconstruction,
 * the one labelled invented byte 0x1A3 := 0x00).
 *
 * Task CU's verdict was a non-returning subsystem completion
 * wait. Task CW derived the wait's contract from the
 * dispatcher's callers and modelled it (model 5b in
 * emulator/peripherals.ts; census + derivation in the Task CW
 * addendum of emulator/docs/fault-model.md). The picture now:
 *
 *   - Both subsystem waits COMPLETE on the modelled contract —
 *     no hand-posted bits anywhere. Subsystem init runs for
 *     index 0 (waiter entered at instruction 207,570,885) and
 *     index 2, the diagnostic function reads the vendor-PPB
 *     words at 0xE0101000/0xE0101004 (now routed, read 0), and
 *     the machine runs ~296M instructions past the old freeze
 *     into a timer-driven wait loop in sysram (0x04000A66:
 *     spin until a counter at [r0+24] advances) from which a
 *     periodic service pass emerges at instruction
 *     502,390,070 and completes a second full subsystem wait.
 *   - It is NOT yet a connectable idle. No interrupt is taken
 *     in the entire run (the shared IRQ trampoline at
 *     0x04000529 is never entered), the channel task at
 *     0x08232228 never runs, and the trajectory ends ~1.5M
 *     instructions after the service pass begins, in the
 *     firmware's own deliberate fatal: the state-checked
 *     transfer wrapper at 0x08267E20 finds the engine-state
 *     query behind sysram veneer 0x8309770 (target sysram
 *     0x040019F8, argument 0) not returning 4, records
 *     {2, 0x0600DB16, 0x0600DAD5, 0x40C} at 0x14240558, sets
 *     SCB_CCR UNALIGN_TRP and stores through 0xFFFFFFF1 —
 *     the run's only fault (UsageFault, cycle 1,075,968,801),
 *     after which the core sits in the fatal handler's wait
 *     (ipsr 6). Task CY censused that query end to end:
 *     it reads the CM4 host stack's own init-stage byte
 *     (module-state table at 0x0428FCDC; 4 = host-init
 *     complete), whose only writer of 4 is the sysram
 *     host-init 0x04000120 — called solely from the common
 *     fault-handler prologue, so in this trajectory the
 *     fatal's own handler runs it 2,468 instructions after
 *     the check read 1. The CCNI/DSP hypothesis is refuted
 *     for this word; nothing is hand-posted and nothing is
 *     modelled — the blocker is a scheduling-order
 *     question (full record: the Task CY addendum in
 *     emulator/docs/fault-model.md).
 *   - The lifecycle surface still never moves: the three
 *     Phase-3 suspects and every AWS/RHOS/GAP event entry
 *     stay at 0. D3 remains blocked, one level further on —
 *     at the fatal path, not at pairing or authentication —
 *     so the evidence's synthetic-redacted identity material
 *     is still never reached and no conclusion here rests on
 *     it. Suspect movement remains the gate for the lifecycle
 *     task proper.
 *
 * The evidence lives outside the repo and is read read-only.
 * Skip-if-absent: needs the evidence, the corpus (package +
 * raw) and the source-built boot region, as in
 * evidenceBoot.test.ts. Full record: the Task CU and Task CW
 * addenda in emulator/docs/fault-model.md and audit §5.4.
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import {
  Ab1571Machine,
  NVDM_AREA0_PHYS,
  NVDM_AREA0_LENGTH,
} from "./machine";
import { parseNvdmArea, liveItem } from "./nvdmParse";
import { reconstructSecurityRegisters } from "./securityReconstruction";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG_865 = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW_865 = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");
const haveAll = existsSync(RAW_865) && existsSync(PKG_865) && existsSync(BUILT) && existsSync(AREA1_FILE) && existsSync(FULL_IMAGE);

const SEND = 0x081d10bc;
const DISPATCHER = 0x081cb774;
const COMMIT = 0x081cc1ca;
const WAITER = 0x081cbc74;
const OPEN = 0x081cbcdc;
const START = 0x081cb884;
const INIT = 0x081e3284;
const DIAG = 0x081e5678;
const FATAL2 = 0x08267e20;
const IRQ_TRAMP = 0x04000529;
const SYSRAM_WAIT_LO = 0x04000a66;
const SYSRAM_WAIT_HI = 0x04000a76;
const CRASH_RECORD = 0x14240558;
const LIFECYCLE_ENTRIES: Record<string, number> = {
  rhos_retry_check: 0x081fa390,
  rhos_schedule: 0x081fa608,
  rhos_event_handler: 0x081fab14,
  aws_mce_event_handler: 0x08295158,
  aws_mce_sync_proc: 0x08295c10,
  aws_mce_conn_proc: 0x08296038,
  aws_mce_state_proc: 0x08295798,
  aws_mce_link_proc: 0x08295a78,
  aws_mce_msg_proc: 0x08295b50,
  aws_mce_partner_state_update: 0x082954dc,
  aws_mce_role_scan: 0x082966b8,
  gap_auth_complete_proc: 0x0827801c,
};

function evidenceAreas(): { area1: Uint8Array; area0: Uint8Array } {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  return { area1, area0: full.slice(NVDM_AREA0_PHYS, NVDM_AREA0_PHYS + NVDM_AREA0_LENGTH) };
}

function bootedMachine(): Ab1571Machine {
  const { area1, area0 } = evidenceAreas();
  const items = new Map<string, Uint8Array>();
  const recs = parseNvdmArea(area1);
  for (const id of ["2000", "2016", "2017", "2018", "201C", "201D", "201E"]) {
    items.set(id, liveItem(recs, "AB15", id)!);
  }
  const regs = reconstructSecurityRegisters(items);
  regs[0x1a3] = 0x00; // run C's one labelled invented byte
  const m = new Ab1571Machine();
  m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
  m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  m.setNvdmArea(area1);
  m.setNvdmArea0(area0);
  m.setSecurityRegisters(regs);
  m.boot();
  return m;
}

async function runUntil(m: Ab1571Machine, maxCycles: number, stopOnFault = false): Promise<void> {
  while (!m.core.halted && m.core.cycles < maxCycles) {
    m.runCycles(10_000_000);
    if (stopOnFault && m.faultEvents.length > 0) break;
    await new Promise((r) => setTimeout(r, 0));
  }
}

describe.skipIf(!haveAll)("D3 attempt (Tasks CU + CW)", () => {
  it(
    "both subsystem waits complete on the modelled contract; the run ends in the firmware's deliberate fatal, lifecycle still silent",
    async () => {
      const m = bootedMachine();
      m.addBreak(SEND, 200_000);
      m.addBreak(DISPATCHER, 20_000);
      m.addBreak(COMMIT, 2_000_000);
      m.addBreak(WAITER, 64);
      m.addBreak(OPEN, 64);
      m.addBreak(START, 64);
      m.addBreak(INIT, 64);
      m.addBreak(DIAG, 64);
      m.addBreak(FATAL2, 64);
      m.addBreak(IRQ_TRAMP, 64);
      for (const pc of Object.values(LIFECYCLE_ENTRIES)) m.addBreak(pc, 512);
      await runUntil(m, 1_100_000_000, true);

      // The boot's subsystem traffic, same as before the waits.
      expect(m.breakCount(SEND)).toBe(105_532);
      expect(m.breakCount(DISPATCHER)).toBe(6_819);
      expect(m.breakCount(COMMIT)).toBe(1_955_967);
      // Both waits entered AND returned on model 5b: init for
      // index 0, init for index 2 (no wait — its wait-state was
      // 0), then the periodic service pass re-opening index 0.
      const waits = m.breakHits.filter((h) => h.pc === WAITER);
      expect(waits.length).toBe(2);
      expect(waits[0].instructions).toBe(207_570_885);
      expect(waits[0].regs[0]).toBe(0);
      expect(waits[0].regs[1]).toBe(0x0428f2d4);
      expect(waits[0].regs[2]).toBe(0x800);
      expect(waits[0].regs[14]).toBe(0x081cbcfb);
      expect(waits[1].instructions).toBe(502_390_082);
      expect(waits[1].regs[0]).toBe(0);
      expect(waits[1].regs[14]).toBe(0x081cbcfb);
      expect(m.breakCount(OPEN)).toBe(3);
      expect(m.breakCount(START)).toBe(2);
      expect(m.breakCount(INIT)).toBe(2);
      expect(m.breakCount(DIAG)).toBe(1);
      // No interrupt is taken anywhere in the run.
      expect(m.breakCount(IRQ_TRAMP)).toBe(0);
      // The state-checked transfer's fatal wrapper fired once,
      // from the periodic loop at 0x081D93BE, and left its
      // record; the run's only fault is its deliberate trap.
      const fatals = m.breakHits.filter((h) => h.pc === FATAL2);
      expect(fatals.length).toBe(1);
      expect(fatals[0].instructions).toBe(502_092_767);
      expect(fatals[0].regs[0]).toBe(0x0600db16);
      expect(fatals[0].regs[1]).toBe(0x0600dad5);
      expect(fatals[0].regs[2]).toBe(0x40c);
      expect(fatals[0].regs[14]).toBe(0x081d93c3);
      expect([0, 4, 8, 12].map((o) => m.read(CRASH_RECORD + o, 4).value)).toEqual([
        2, 0x0600db16, 0x0600dad5, 0x40c,
      ]);
      expect(m.faultEvents.length).toBe(1);
      expect(m.faultEvents[0].exc).toBe(6);
      expect(m.faultEvents[0].addr).toBe(0xfffffff1);
      expect(m.faultEvents[0].cycle).toBe(1_075_968_801);
      expect(m.faultEvents[0].info).toContain("Unaligned 32-bit write at 0xfffffff1");
      // The core rests in the fatal handler's sysram wait.
      expect(m.core.ipsr).toBe(6);
      expect(m.core.pc).toBeGreaterThanOrEqual(SYSRAM_WAIT_LO);
      expect(m.core.pc).toBeLessThan(SYSRAM_WAIT_HI);
      // The lifecycle surface never moved.
      for (const pc of Object.values(LIFECYCLE_ENTRIES)) expect(m.breakCount(pc)).toBe(0);
    },
    900_000,
  );

  it(
    "the 0xE0101000 vendor-PPB words are served read-0: the diagnostic pass runs fault-free (Task CW)",
    async () => {
      const m = bootedMachine();
      m.addBreak(DIAG, 64);
      await runUntil(m, 500_000_000);
      // The diagnostic function (the image's only reader of the
      // two words) ran once, past both reads, with no fault.
      expect(m.breakCount(DIAG)).toBe(1);
      expect(m.faultEvents.length).toBe(0);
      expect(m.read(0xe0101000, 4).value).toBe(0);
      expect(m.read(0xe0101004, 4).value).toBe(0);
    },
    900_000,
  );
});
