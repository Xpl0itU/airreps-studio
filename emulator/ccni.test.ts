/**
 * CCNI model tests (Task CG): the firmware's own CM4<->DSP0
 * interface, replacing the SoC's former invented mailbox.
 *
 * Three layers, matching docs/ccni-model.md:
 *  1. The register contract on a standalone Cm4Peripherals with
 *     a fake link (doorbell latching, hardware-owned busy,
 *     in-service/pending handshake, DSP->CM4 posts).
 *  2. The ROM release in the mapped stock boot: the release is
 *     a ROM step (no CM4 code performs it), and boot posts NO
 *     channel-8 "DSP-up" event — Task DB proved the channel-8
 *     callback (flash 0x081D014C) is a fatal stub (it sets the
 *     flag byte at 0x14209798 and tail-calls the fatal funnel),
 *     so a channel-8 message is fatal-by-design and the real
 *     DSP never sends one (Task DD removed CG's post; the
 *     fatal-by-design delivery itself is pinned in
 *     d1Closure.test.ts WS1(a)). Here the boot must run with
 *     the stub never invoked: flag byte stays 0, pending word
 *     stays 0, and the CCNI init chain's writes land.
 *  3. One genuine message end-to-end: the CM4 firmware's send
 *     funnel (flash 0x081D92F8) builds and sends an ANC-gain
 *     message (msgid 0x0D33, param 0x063F — dsp-emu/docs/
 *     dsp-control-parameters.md §9) across the modelled CCNI
 *     into the DSP registration table's dispatch, and the
 *     registered handler (0x0805D18C, the builder-proven address
 *     for 0x0D33) executes on the real Xtensa core and returns,
 *     with the payload intact. The gain block the message points
 *     at is the caller's buffer (test-supplied data, as any
 *     caller's would be); the CCNI message itself — both payload
 *     words in the TX window — is written by firmware code
 *     executing on the CM4 core, never by the test.
 */
import { describe, expect, it } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Cm4Peripherals, CCNI_CM4_BASE, CCNI_DSP_BASE, CCNI_TX_BASE, CCNI_REG_BASE } from "./peripherals";
import { Ab1571Soc } from "./soc";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const haveCorpus = existsSync(PKG) && existsSync(RAW) && existsSync(BUILT);

const FLAG_BYTE = 0x14209798;
const FUNNEL = 0x081d92f8;
const REGISTRAR = 0x080462f4;
const ANC_HANDLER = 0x0805d18c;
const GAIN_BLOCK = 0x04258500;

function rd(soc: Ab1571Soc, addr: number, size: 1 | 2 | 4 = 4): number {
  return soc.machine.read(addr, size).value >>> 0;
}

function bootedSoc(): Ab1571Soc {
  const soc = new Ab1571Soc();
  soc.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  soc.machine.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  soc.boot();
  return soc;
}

/**
 * Run the mapped boot until the CCNI init chain's writes have
 * landed on the CM4 block (its +0x08 word reads 0xFFFFFFFF),
 * and confirm the channel-8 fatal stub was never invoked (its
 * flag byte stays 0 — no channel-8 message exists to deliver).
 */
function runBootPastCcniInit(soc: Ab1571Soc): void {
  for (let i = 0; i < 40 && rd(soc, CCNI_CM4_BASE + 0x08) !== 0xffffffff; i++) soc.run(1_000_000);
  expect(rd(soc, CCNI_CM4_BASE + 0x08)).toBe(0xffffffff);
  expect(rd(soc, FLAG_BYTE, 1)).toBe(0);
}

/**
 * Run the mapped boot until host-init completes on the boot's
 * own trajectory — the two-module state table's word 0 (the
 * host stack's init-stage byte, Task CY) reads 4. The funnel
 * test below needs this state: its send path only succeeds
 * once host-init has run. The pre-DD warmup reached it as a
 * side effect — the channel-8 delivery's fatal fault ran
 * host-init inside its handler at ≈3.9M instructions; with
 * the post gone, the boot reaches the same state unaided at
 * ≈17.7M instructions (its own early fault runs the same
 * prologue). The fatal stub stays untouched throughout.
 */
function runBootToHostInit(soc: Ab1571Soc): void {
  for (let i = 0; i < 40 && rd(soc, CCNI_REG_BASE, 1) !== 4; i++) soc.run(1_000_000);
  expect(rd(soc, CCNI_REG_BASE, 1)).toBe(4);
  expect(rd(soc, FLAG_BYTE, 1)).toBe(0);
}

describe("CCNI register model (standalone)", () => {
  it("doorbell latches payload + busy; busy is hardware-owned; in-service retires pending", () => {
    const p = new Cm4Peripherals(() => 208_000_000);
    const rxWrites: Array<[number, number, number]> = [];
    let pends = 0;
    p.ccniLink = {
      readTxPayload: (ch) => (ch === 0 ? [0x11112222, 0x33334444] : [0, 0]),
      writeRxPayload: (ch, w0, w1) => { rxWrites.push([ch, w0, w1]); },
      pendIrq: () => { pends++; },
    };
    // Init-chain word: stored on both blocks.
    p.write(CCNI_CM4_BASE + 0x08, 4, 0xffffffff, 0);
    p.write(CCNI_DSP_BASE + 0x08, 4, 0xffffffff, 0);
    expect(p.read(CCNI_CM4_BASE + 0x08, 0)).toBe(0xffffffff);
    expect(p.read(CCNI_DSP_BASE + 0x08, 0)).toBe(0xffffffff);
    // Busy word is hardware-owned: a firmware write is ignored.
    p.write(CCNI_CM4_BASE + 0x0c, 4, 0xffffffff, 0);
    expect(p.ccniBusyWord).toBe(0);
    // Ring channel 0: payload latched from the TX window, busy set,
    // and the doorbell register itself reads back 0 (write-is-event).
    p.write(CCNI_TX_BASE, 4, 0, 0); // not the model's concern; link supplies payload
    p.write(CCNI_CM4_BASE + 0x04, 4, 1, 0);
    expect(p.read(CCNI_CM4_BASE + 0x04, 0)).toBe(0);
    expect(p.ccniBusyWord).toBe(1);
    expect(p.takeCcniDoorbells()).toEqual([{ channel: 0, word0: 0x11112222, word1: 0x33334444 }]);
    expect(p.takeCcniDoorbells()).toEqual([]);
    // DSP consumption retires the busy bit.
    p.ccniCompleteFromDsp(0);
    expect(p.ccniBusyWord).toBe(0);
    // DSP->CM4 post: RX payload written, pending bit set, IRQ pended.
    p.ccniPostFromDsp(2, 0xaaaa, 0xbbbb);
    expect(rxWrites).toEqual([[2, 0xaaaa, 0xbbbb]]);
    expect(p.ccniPendingWord).toBe(1 << 2);
    expect(pends).toBe(1);
    // The dispatcher's in-service write (0->1) retires the pending bit.
    p.write(CCNI_DSP_BASE + 0x00, 4, 1 << 2, 0);
    expect(p.ccniInServiceWord).toBe(1 << 2);
    expect(p.ccniPendingWord).toBe(0);
  });
});

describe.skipIf(!haveCorpus)("CCNI in the integrated SoC (stock S865 image)", () => {
  it("ROM release boots the DSP; no channel-8 post — the fatal stub is never invoked", () => {
    const soc = bootedSoc();
    // The ROM step ran at boot: DSP released and booted. Boot
    // posts nothing (Task DD): the channel-8 "DSP-up" event CG
    // posted was a model artefact — its registered callback is
    // a fatal stub, so the pending word is 0 before the app runs.
    expect(soc.dsp.released).toBe(true);
    expect(soc.dsp.xtensaBooted).toBe(true);
    expect(soc.machine.peripherals.ccniPendingWord).toBe(0);
    runBootPastCcniInit(soc);
    // The CCNI init chain's writes landed on both blocks.
    expect(rd(soc, CCNI_CM4_BASE + 0x08)).toBe(0xffffffff);
    expect(rd(soc, CCNI_DSP_BASE + 0x08)).toBe(0xffffffff);
    // Nothing was ever posted, so nothing needed retiring, and
    // the fatal stub's flag byte was never set (checked in the
    // helper, re-asserted here as this test's core claim).
    expect(soc.machine.peripherals.ccniPendingWord).toBe(0);
    expect(rd(soc, FLAG_BYTE, 1)).toBe(0);
    // The genuine boot itself sends nothing before its wall: the
    // init writes are the only CM4->DSP CCNI traffic, so the DSP
    // endpoint's delivery log is empty.
    expect(soc.dsp.ccniLog).toEqual([]);
  }, 120_000);

  it("one genuine ANC-gain message end-to-end through the firmware funnel", () => {
    const soc = bootedSoc();
    runBootToHostInit(soc);
    const x = soc.dsp.xtensa!;

    // Register the ANC-gain handler with the DSP firmware's own
    // registrar, executing on the real core (builder-proven
    // triple: msgid 0x0D33, handler 0x0805D18C, class 2).
    const reg = soc.dsp.callDspFunctionLive(REGISTRAR, [0x0d33, ANC_HANDLER, 2], { maxInstructions: 200_000 });
    expect(reg.status).toBe("returned");
    expect(reg.returnValue).toBe(1);

    // The caller's gain block: six s16 gains at the staging
    // address the message will point at (test-supplied data;
    // the CCNI message itself is built by the firmware funnel).
    const gains = [0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666];
    gains.forEach((g, i) => soc.machine.write(GAIN_BLOCK + i * 2, 2, g));

    // Drive the real send funnel on the booted CM4 core,
    // debugger-style (interrupts masked so the RTOS tick cannot
    // preempt the call; sliced so the SoC can service the CCNI
    // link-state advance the funnel waits on).
    const core = soc.machine.core;
    const saved = { pc: core.pc, lr: core.lr, sp: core.sp, primask: core.primask };
    core.primask = 1;
    core.sp = 0x04030000;
    core.r[0] = 0x0d33;
    core.r[1] = 0x063f;
    core.r[2] = GAIN_BLOCK;
    core.r[3] = 0;
    core.lr = (core.trapAddress | 1) >>> 0;
    core.pc = FUNNEL & ~1;
    let res = "";
    for (let i = 0; i < 40 && res !== "returned"; i++) {
      core.halted = null;
      res = core.run({ maxCycles: 4_000_000 });
      soc.pumpDsp(1);
      if (res !== "returned" && res !== "budget") break;
    }
    expect(res).toBe("returned");
    expect(core.r[0]).toBe(0); // ccni_send success propagated by the funnel

    // The funnel + ccni_send wrote the payload words into the TX
    // window and rang channel 0: busy is set until the DSP side
    // consumes the message.
    expect(rd(soc, CCNI_TX_BASE)).toBe(0x0d33063f);
    expect(rd(soc, CCNI_TX_BASE + 4)).toBe(GAIN_BLOCK);
    expect(soc.machine.peripherals.ccniBusyWord).toBe(1);
    // The gain block is intact in the DSP core's shared view.
    const dspGains = gains.map((_, i) => x.memory.read(GAIN_BLOCK + i * 2, 2));
    expect(dspGains).toEqual(gains);

    // Drain across the modelled CCNI: the endpoint's dispatch
    // walks the registration table, invokes the registered
    // handler on the real core, and the busy bit retires.
    soc.drainCcniDoorbells();
    expect(soc.machine.peripherals.ccniBusyWord).toBe(0);
    expect(soc.dsp.ccniLog.length).toBe(1);
    const rec = soc.dsp.ccniLog[0];
    expect(rec.channel).toBe(0);
    expect(rec.word0).toBe(0x0d33063f);
    expect(rec.word1).toBe(GAIN_BLOCK);
    expect(rec.msgid).toBe(0x0d33);
    expect(rec.handler).toBe(ANC_HANDLER);
    expect(rec.handlerStatus).toBe("returned");
    // Payload still intact after the handler ran.
    const dspGainsAfter = gains.map((_, i) => x.memory.read(GAIN_BLOCK + i * 2, 2));
    expect(dspGainsAfter).toEqual(gains);

    core.pc = saved.pc; core.lr = saved.lr; core.sp = saved.sp; core.primask = saved.primask;
    core.halted = null;
  }, 120_000);
});
