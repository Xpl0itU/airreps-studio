/**
 * Task DL — D3 attempted from the accepted steady state.
 *
 * Starting state: the integrated SoC's modelled idle that
 * closed D1 by maintainer acceptance (audit B-1/B-2): genuine
 * NVDM areas 0+1, the CK reconstruction, 0x1A3 := 0x00 (proven
 * inert), ROM release with no channel-8 post, CCNI link
 * complete (module table words 1 and 2), sends plateaued at
 * 105,543, 620M instructions fault-free.
 *
 * What the idle is, measured here (the map):
 *   - A sysram framework service loop, not an RTOS idle:
 *     SysTick is never configured (CTRL = 0), the PendSV /
 *     SVCall handlers in RAM2 are never entered, and the core
 *     sits in thread mode at BASEPRI 0x10 — 100/100 samples
 *     across the idle window. Every enabled IRQ's priority
 *     (0x50–0xF0 where recorded, Task CU) is masked by that
 *     BASEPRI, so no interrupt can be taken in this state.
 *   - Its cadence is polled: GPT counter reads (A213 +0x218)
 *     and a timed poll of the A009 block's +0x24 word, bit 0
 *     (helper 0x081D0BFC; block table at flash 0x0830C904 =
 *     {A008, A009, 0, A00A, A00A}; the poll waits for the bit
 *     to CLEAR, reads 1 throughout, and times out per call —
 *     the loop's record iteration aborts and restarts; the
 *     bit is a stored config word in the model, A009 having
 *     no model of its own).
 *   - The interrupt arrival chain is armed but sourceless:
 *     ISER0 = 0xE4052 (IRQs 1, 4, 6, 14, 17, 18, 19 enabled),
 *     every IRQ vectors through the shared trampoline
 *     (0x04000529), and its handler table (RAM2 0x1420905C)
 *     is populated — IRQ 1 → the A001 aggregator dispatcher
 *     0x081CC8E0, IRQ 4/6 → the subsystem-module dispatch
 *     0x081CC2AC, IRQ 14 → the GPT-page service scan
 *     0x081CD3E4, IRQ 17 → sysram 0x0400087C, IRQ 18 → RAM2
 *     0x14200B8C, IRQ 19 → the CCNI dispatcher 0x081D0074.
 *     The aggregator status words (A001/A00A +0x00) read 0:
 *     model 14 holds them hardware-owned-0 until an
 *     interrupt source exists, and none does.
 *
 * The attempt (the furthest honest lifecycle drive):
 *   - Each enabled non-CCNI IRQ is pended through the NVIC —
 *     the hardware's own arrival mechanism, the same surface
 *     the SoC itself uses for IPC/CCNI pends. All six pends
 *     accumulate in ISPR (exactly 0x64052) and are NEVER
 *     taken across ~20M cycles each: trampoline entries 0,
 *     handler entries 0, aggregator dispatchers 0. The mask
 *     measured above is the mechanism: this is the
 *     firmware's own state at this trajectory point, not a
 *     model refusal — on hardware the same loop at the same
 *     stage polls the same way.
 *   - A CCNI channel-0 post (the one live inter-core
 *     surface; its registered callback 0x081DA06C exists in
 *     the flash callback table at 0x0830C850) likewise never
 *     reaches its dispatcher: the SoC's pend service refuses
 *     entry while masked, exactly as its conditions state.
 *   - The RACE / virtual-device route is not an input
 *     surface into the running firmware: emulator/
 *     virtualDevice.ts is a Studio-side fake bud, and the
 *     firmware's own RACE handlers sit behind the same
 *     uninitialised stack and unmodelled transports.
 *
 * Verdict: no lifecycle ran; D3 is not claimed. The
 * suspects and every lifecycle entry remain at 0 — but the
 * blocker is now measured at the idle itself, not inferred
 * from the boot: a host connection's arrival is
 * interrupt-shaped at every stage the firmware defines,
 * and the accepted idle cannot take an interrupt. What
 * unblocks it is (1) B-1's single accepted unknown — the
 * host-init completion whose trajectory unmasks and starts
 * the scheduler — and (2) model work, necessary but not
 * sufficient: an aggregator interrupt source (model 14's
 * named gap), which from THIS idle would still pend
 * untaken behind the mask. No new evidence item surfaced.
 * Full record: audit §5.4, Task DL attempt.
 *
 * The evidence lives outside the repo and is read read-only.
 * Skip-if-absent, as in d1Closure.test.ts.
 */
import { describe, expect, it } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Soc } from "./soc";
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

const SEND = 0x081d10bc;
const FATAL2 = 0x08267e20;
const HOST_INIT = 0x04000120;
const IRQ_TRAMP = 0x04000529;
const AGG_DISP_A = 0x081cc8e0;
const AGG_DISP_B = 0x081cc874;
const CCNI_DISP = 0x081d0074;
const CCNI_CH0_CB = 0x081da06c;
const IRQ_TABLE = 0x1420905c;
const TABLE = 0x0428fcdc;
const A009_STATUS = 0xa0090024;
const HANDLERS: Record<number, number> = {
  1: 0x081cc8e1,
  4: 0x081cc2ad,
  6: 0x081cc2ad,
  14: 0x081cd3e5,
  17: 0x0400087d,
  18: 0x14200b8d,
  19: 0x081d0075,
};
const LIFECYCLE: Record<string, number> = {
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

function genuineSoc(): Ab1571Soc {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  const recs = parseNvdmArea(area1);
  const items = new Map<string, Uint8Array>();
  for (const id of ["2000", "2016", "2017", "2018", "201C", "201D", "201E"]) items.set(id, liveItem(recs, "AB15", id)!);
  const regs = reconstructSecurityRegisters(items);
  regs[0x1a3] = 0x00;
  const soc = new Ab1571Soc();
  soc.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  soc.machine.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  soc.machine.setNvdmArea(area1);
  soc.machine.setNvdmArea0(full.slice(0x7f0000, 0x800000));
  soc.machine.setSecurityRegisters(regs);
  return soc;
}

describe.skipIf(!haveAll)("Task DL — D3 attempted from the accepted steady state", () => {
  it("the idle is a masked polled loop; NVIC pends and a CCNI post accumulate untaken; no lifecycle surface moves", () => {
    const soc = genuineSoc();
    const m = soc.machine;
    for (const a of [FATAL2, HOST_INIT, IRQ_TRAMP, AGG_DISP_A, AGG_DISP_B, CCNI_DISP, CCNI_CH0_CB]) m.addBreak(a, 256);
    m.addBreak(SEND, 400_000);
    for (const pc of Object.values(LIFECYCLE)) m.addBreak(pc, 512);
    soc.boot();
    for (let chunk = 0; chunk < 26; chunk++) soc.run(50_000_000);

    // The accepted steady state, as pinned by Task DB/DD.
    expect(m.faultEvents).toEqual([]);
    expect(m.breakCount(FATAL2)).toBe(0);
    expect(m.breakCount(HOST_INIT)).toBe(0);
    expect(m.breakCount(SEND)).toBe(105_543);
    expect(m.read(TABLE, 1).value).toBe(1);
    expect(m.read(TABLE + 4, 1).value).toBe(2);
    expect(m.core.instructions).toBeGreaterThan(620_000_000);

    // The map: no RTOS tick, the armed-but-sourceless chain.
    expect(m.read(0xe000e010, 4).value).toBe(0); // SysTick CTRL
    expect(m.read(0xe000e100, 4).value).toBe(0xe4052); // ISER0
    for (const [irq, handler] of Object.entries(HANDLERS)) {
      expect(m.read(IRQ_TABLE + Number(irq) * 4, 4).value >>> 0).toBe(handler);
    }
    expect(m.read(0xa0010000, 4).value).toBe(0);
    expect(m.read(0xa00a0000, 4).value).toBe(0);

    // The loop's poll: A009 +0x24 bit 0, read from the timed
    // helper's load at 0x081D0C32 (watchpoint pc = next insn),
    // value 1, never a write.
    m.addWatch(A009_STATUS, A009_STATUS + 4, { reads: true, writes: false, limit: 8 });
    for (let i = 0; i < 10; i++) soc.run(1_000_000);
    expect(m.watchHits.length).toBeGreaterThan(0);
    expect(m.watchHits[0].pc >>> 0).toBe(0x081d0c34);
    expect(m.watchHits[0].value).toBe(1);
    expect(m.watchHits[0].write).toBe(false);

    // The mask: 100 samples across the idle, all identical.
    for (let i = 0; i < 100; i++) {
      soc.run(1_000_000);
      expect(m.core.primask).toBe(0);
      expect(m.core.basepri).toBe(0x10);
      expect(m.core.ipsr).toBe(0);
    }

    // The attempt: pend every enabled non-CCNI IRQ through
    // the NVIC. None is taken; ISPR accumulates exactly the
    // pended set.
    for (const irq of [1, 4, 6, 14, 17, 18]) {
      m.pendIrq(irq);
      for (let i = 0; i < 20; i++) soc.run(1_000_000);
    }
    expect(m.read(0xe000e200, 4).value).toBe(0x64052); // ISPR0
    expect(m.breakCount(IRQ_TRAMP)).toBe(0);
    expect(m.breakCount(AGG_DISP_A)).toBe(0);
    expect(m.breakCount(AGG_DISP_B)).toBe(0);
    expect(m.breakCount(HOST_INIT)).toBe(0);
    expect(m.faultEvents).toEqual([]);

    // The one live inter-core surface: a channel-0 post
    // never reaches its dispatcher or its callback.
    m.peripherals.ccniPostFromDsp(0, 0, 0);
    for (let i = 0; i < 20; i++) soc.run(1_000_000);
    expect(m.breakCount(CCNI_DISP)).toBe(0);
    expect(m.breakCount(CCNI_CH0_CB)).toBe(0);
    expect(m.breakCount(SEND)).toBe(105_543);
    expect(m.faultEvents).toEqual([]);

    // The lifecycle surface never moved.
    for (const pc of Object.values(LIFECYCLE)) expect(m.breakCount(pc)).toBe(0);
  }, 900_000);
});
