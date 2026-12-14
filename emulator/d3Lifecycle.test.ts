/**
 * D3 attempt (Task CU) — the virtual-host connection lifecycle,
 * attempted from the genuine boot's quiescent state (Task CR/CS
 * run C configuration: genuine NVDM areas 0+1, the CK
 * reconstruction, the one labelled invented byte 0x1A3 := 0x00).
 *
 * Verdict: the lifecycle is blocked BEFORE any connection can
 * exist, at a named platform cause — not at pairing or
 * authentication, so the evidence's synthetic-redacted identity
 * material (paired-host tables, AB15/FC20) is never reached and
 * no conclusion in this file rests on it:
 *
 *   - The boot's last runtime act is a subsystem-block-0
 *     (0xA0040000) transfer issued through the dispatcher at
 *     0x081CB774 (6,819 calls over the boot): a 0x800-byte
 *     buffer at 0x0428F2D4, entered once into the completion
 *     wait at 0x081CBC74 (instruction 207,570,885). The wait
 *     polls, with no timeout: the per-index state byte in RAM2
 *     (0x1420904F, reads 1) selects the completion bit — state
 *     1 wants bit 16 of the block's +0x20 register, state 2
 *     bit 31, and +0x28 bit 6 is the abort exit. Model 5
 *     (emulator/peripherals.ts) posts only +0x28 bit 5 (the
 *     commit-ready flag, reads 0x20 here); +0x20 is STORE-ONLY
 *     (audit §4.2's own row names this poll loop), so the bit
 *     never sets and the wait never returns.
 *   - The wait runs at BASEPRI 0x10. The only enabled IRQs are
 *     14/17/18/19 (the CCNI IRQ 19 among them), at priority
 *     bytes 0x70/0xA0/0xF0/0x50 — all masked at that BASEPRI.
 *     So while the wait stands, no exception is taken, the
 *     RTOS never reschedules, the channel sends stay frozen
 *     at their 105,532 plateau, and nothing writes the AWS
 *     global (0x1424193C) or the RHOS context (0x142318B0)
 *     after instruction 20M. The three Phase-3 suspects and
 *     every AWS/RHOS/GAP event entry stay at 0 — there is no
 *     running stack left for a host to connect to.
 *   - The counterfactual test below (labelled, scratch-grade:
 *     it posts the unmodelled bit by hand) shows the blocker
 *     is a family, not a bit: the first wait returns, the
 *     firmware issues a second subsystem wait (waiter count
 *     2), and the run then takes a BusFault on a read of the
 *     unmapped vendor-PPB address 0xE0101000, ending in the
 *     handler (ipsr 5) with the suspects still at 0.
 *
 * What would settle it: the subsystem family's completion
 * contract for +0x20 (which operation posts which bit, on
 * what event) read off the firmware's callers the way model
 * 5's +0x28 contract was — or a hardware trace of +0x20
 * across a subsystem transfer. Until then D3 cannot run, and
 * this file makes no claim about the suspects' behaviour or
 * the double-connection bug: suspect movement remains the
 * gate for that later task.
 *
 * The evidence lives outside the repo and is read read-only.
 * Skip-if-absent: needs the evidence, the corpus (package +
 * raw) and the source-built boot region, as in
 * evidenceBoot.test.ts. Full record: the Task CU addendum in
 * emulator/docs/fault-model.md and audit §5.4.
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
const WAITER = 0x081cbc74;
const WAIT_LOOP_LO = 0x081cbc7c;
const WAIT_LOOP_HI = 0x081cbc90;
const SUBSYS0 = 0xa0040000;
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

async function runUntil(m: Ab1571Machine, maxCycles: number): Promise<void> {
  while (!m.core.halted && m.core.cycles < maxCycles) {
    m.runCycles(10_000_000);
    await new Promise((r) => setTimeout(r, 0));
  }
}

describe.skipIf(!haveAll)("D3 attempt (Task CU)", () => {
  it(
    "the quiescent state is a non-returning subsystem completion wait; the lifecycle surface never moves",
    async () => {
      const m = bootedMachine();
      m.addBreak(SEND, 200_000);
      m.addBreak(DISPATCHER, 20_000);
      m.addBreak(WAITER, 64);
      for (const pc of Object.values(LIFECYCLE_ENTRIES)) m.addBreak(pc, 512);
      m.addWatch(0x1424193c, 0x14241950, { writes: true, limit: 4096 }); // AWS global
      m.addWatch(0x142318b0, 0x142318f0, { writes: true, limit: 4096 }); // RHOS context
      await runUntil(m, 600_000_000);

      // Same trajectory as run C, then the wait.
      expect(m.core.instructions).toBe(304_186_361);
      expect(m.faultEvents.length).toBe(0);
      expect(m.breakCount(SEND)).toBe(105_532);
      expect(m.breakCount(DISPATCHER)).toBe(6_819);
      // The wait was entered exactly once, for subsystem 0's
      // 0x800-byte transfer on the buffer at 0x0428F2D4.
      const waits = m.breakHits.filter((h) => h.pc === WAITER);
      expect(waits.length).toBe(1);
      expect(waits[0].instructions).toBe(207_570_885);
      expect(waits[0].regs[0]).toBe(0);
      expect(waits[0].regs[1]).toBe(0x0428f2d4);
      expect(waits[0].regs[2]).toBe(0x800);
      expect(waits[0].regs[3]).toBe(0x0830c24c);
      expect(waits[0].regs[14]).toBe(0x081cbcfb);
      // Still inside it at budget end: state byte 1 selected,
      // +0x28 shows model 5's ready bit only, +0x20 unposted.
      expect(m.core.pc).toBeGreaterThanOrEqual(WAIT_LOOP_LO);
      expect(m.core.pc).toBeLessThan(WAIT_LOOP_HI);
      expect(m.core.ipsr).toBe(0);
      expect(m.read(0x1420904f, 1).value).toBe(1);
      expect(m.read(0x14209056, 1).value).toBe(1);
      expect(m.read(SUBSYS0 + 0x28, 4).value).toBe(0x20);
      expect(m.read(SUBSYS0 + 0x20, 4).value).toBe(0);
      // BASEPRI 0x10 in the wait masks the whole enabled set.
      expect(m.core.primask).toBe(0);
      expect(m.core.basepri).toBe(0x10);
      const vtor = m.read(0xe000ed08, 4).value;
      expect(vtor).toBe(0x04000000);
      const enabled: number[] = [];
      for (let w = 0; w < 8; w++) {
        const en = m.read(0xe000e100 + w * 4, 4).value >>> 0;
        for (let b = 0; b < 32; b++) if (en & (1 << b)) enabled.push(w * 32 + b);
      }
      expect(enabled).toEqual([14, 17, 18, 19]);
      const prio: Record<number, number> = { 14: 0x70, 17: 0xa0, 18: 0xf0, 19: 0x50 };
      for (const n of enabled) {
        // IPR is word-served by the PPB path; extract the byte.
        const word = m.read(0xe000e400 + (n & ~3), 4).value >>> 0;
        expect((word >>> (8 * (n & 3))) & 0xff).toBe(prio[n]);
        expect(m.read(vtor + 4 * (16 + n), 4).value).toBe(0x04000529);
      }
      // The lifecycle surface: nothing entered, nothing written late.
      for (const pc of Object.values(LIFECYCLE_ENTRIES)) expect(m.breakCount(pc)).toBe(0);
      expect(m.watchHits.length).toBeGreaterThan(0);
      expect(Math.max(...m.watchHits.map((h) => h.instructions))).toBeLessThanOrEqual(20_000_000);

      // Time alone changes nothing: 100M further cycles, sampled
      // every 1M — the core never leaves the wait, no exception
      // is taken, every count stays frozen.
      for (let i = 0; i < 100; i++) {
        m.runCycles(1_000_000);
        expect(m.core.pc).toBeGreaterThanOrEqual(WAIT_LOOP_LO);
        expect(m.core.pc).toBeLessThan(WAIT_LOOP_HI);
        expect(m.core.ipsr).toBe(0);
      }
      expect(m.breakCount(SEND)).toBe(105_532);
      expect(m.breakCount(WAITER)).toBe(1);
      for (const pc of Object.values(LIFECYCLE_ENTRIES)) expect(m.breakCount(pc)).toBe(0);
    },
    900_000,
  );

  it(
    "counterfactual (labelled): posting the unmodelled +0x20 bit releases wait 1 — a second wait and an unmapped 0xE0101000 read stand behind it",
    async () => {
      const m = bootedMachine();
      m.addBreak(SEND, 200_000);
      m.addBreak(WAITER, 64);
      for (const pc of Object.values(LIFECYCLE_ENTRIES)) m.addBreak(pc, 512);
      await runUntil(m, 600_000_000);
      expect(m.breakCount(WAITER)).toBe(1);
      // Scratch-grade hand post of the hardware-owned bit; this
      // is an exploration probe, not a model change.
      m.write(SUBSYS0 + 0x20, 4, 0x00010000);
      await runUntil(m, 900_000_000);
      // The first wait returned and a second was issued; the
      // run then faulted on the unmapped vendor-PPB read and
      // ended in the BusFault handler. Suspects still silent.
      expect(m.breakCount(WAITER)).toBe(2);
      expect(m.breakCount(SEND)).toBe(105_532);
      for (const pc of Object.values(LIFECYCLE_ENTRIES)) expect(m.breakCount(pc)).toBe(0);
      expect(m.faultEvents.length).toBe(1);
      expect(m.faultEvents[0].info).toContain("0xe0101000");
      expect(m.core.ipsr).toBe(5);
    },
    900_000,
  );
});
