/**
 * The integrated AB1571AM SoC emulator: ONE firmware file in, BOTH cores
 * up (docs/timing-model.md §8).
 *
 * Composition:
 *  - Ab1571Machine is the shared memory map / bus (flash XIP, SYSRAM, the
 *    aliased RAM window, the DSP SYSRAM window, PPB, MMIO stubs, fault
 *    plumbing) and hosts the cycle-counting Cortex-M4 core.
 *  - DspEndpoint implements the DSP side of the EmulatorCore contract:
 *    a real Xtensa core behind the interface, the firmware's own CCNI
 *    as the inter-core interface (register model in peripherals.ts
 *    model 8, DSP-side dispatch in dspCore.ts; docs/ccni-model.md),
 *    and the labelled-model mailbox contract the ANC lab's modelled
 *    path consumes.
 *
 * Scheduling: lockstep quanta on a single time base. The master time base
 * is CM4 cycles; each quantum advances the CM4 by Q cycles and the DSP by
 * Q * (dspHz / cm4Hz) cycles of its own clock (2Q at the default
 * 208/416 MHz tree). Cross-core interactions are visible to the peer core
 * at quantum boundaries, so measured cross-core latency has a resolution
 * of one quantum (≈4.8 µs at the default Q=1024 and 208 MHz) — stated
 * plainly in the timing model; shrink Q when measuring IPC latency.
 */
import { Ab1571Machine } from "./machine";
import { Cm4Core } from "./cm4";
import { DspEndpoint, type DspBusView, MB_DOORBELL_TO_DSP } from "./dspCore";
import { CCNI_IRQ, CCNI_REG_BASE } from "./peripherals";
import { DEFAULT_CLOCK_TREE, type ClockTree, type CoreStatus, type EmulatorCore } from "./core";

/** CM4 adapter: presents the machine's core through the EmulatorCore contract. */
export class Cm4Adapter implements EmulatorCore {
  readonly id = "cm4";
  readonly clockHz: number;
  private machine: Ab1571Machine;
  constructor(machine: Ab1571Machine, clockHz: number) {
    this.machine = machine;
    this.clockHz = clockHz;
  }
  step(budgetCycles: number): number {
    const before = this.machine.core.cycles;
    this.machine.runCycles(budgetCycles);
    return this.machine.core.cycles - before;
  }
  status(): CoreStatus {
    const c = this.machine.core;
    return { pc: c.pc, cycles: c.cycles, instructions: c.instructions, halted: c.halted, faultInfo: c.faultInfo };
  }
  reset(): void {
    this.machine.boot();
  }
}

export interface SocReport {
  reason: string;
  quanta: number;
  cm4: CoreStatus;
  dsp: CoreStatus;
  modelledMicroseconds: number;
  ipcEvents: number;
  dspReleased: boolean;
}

export class Ab1571Soc {
  machine: Ab1571Machine;
  cm4: Cm4Adapter;
  dsp: DspEndpoint;
  clockTree: ClockTree;
  quantumCm4Cycles: number;
  private dspEventsSeen = 0;
  /** NVIC IRQ number the SoC pends on DSP->CM4 service completion (MODELLED assignment). */
  ipcIrq = 40;

  constructor(clockTree: ClockTree = DEFAULT_CLOCK_TREE, quantumCm4Cycles = 1024) {
    this.clockTree = clockTree;
    this.quantumCm4Cycles = quantumCm4Cycles;
    this.machine = new Ab1571Machine();
    this.cm4 = new Cm4Adapter(this.machine, clockTree.cm4Hz);
    const busView: DspBusView = {
      readWord: (addr) => this.machine.read(addr, 4).value,
      writeWord: (addr, value) => { this.machine.write(addr, 4, value); },
      read: (addr, size) => this.machine.read(addr, size).value,
      write: (addr, size, value) => { this.machine.write(addr, size, value); },
    };
    this.dsp = new DspEndpoint(busView, clockTree.dspHz);
    this.dsp.onServiceComplete = () => this.machine.pendIrq(this.ipcIrq);
  }

  loadImage(pkgBytes: Uint8Array, raw: Uint8Array): void {
    this.machine.loadImage(pkgBytes, raw);
    // DSP0 is mover segment 0 of the raw image (offset 0, 0xA8000
    // bytes): attach it to the DSP endpoint's Xtensa core.
    if (raw.length >= 0xa8000) {
      this.dsp.attachXtensa(raw.subarray(0, 0xa8000));
    }
  }

  boot(): void {
    this.dsp.reset();
    this.dspEventsSeen = 0;
    this.machine.boot();
    if (this.dsp.xtensa) {
      // The ROM step (Task CG): the boot ROM releases DSP0
      // before the CM4 application runs — no CM4 firmware code
      // performs the release (the boundary census found no
      // CM4-side release doorbell).
      //
      // No channel-8 "DSP-up" post (Task DD, correcting CG):
      // Task DB (WS1(a)) proved the registered channel-8
      // callback (flash 0x081D014C) is a FATAL stub — it sets
      // the flag byte at 0x14209798 and tail-calls the fatal
      // funnel (line 82). A DSP->CM4 channel-8 message is
      // fatal-by-design in this firmware; the real DSP never
      // sends one (the evidence bud boots with its DSP up),
      // and CG's "benign callback" reading covered only the
      // stub's first half. The post was a model artefact: on
      // the genuine trajectory its delivery was the boot's
      // first exception and funnelled the boot. The release's
      // firmware-visible link-up effect is instead the
      // DSP-side CCNI driver advancing the shared link-state
      // word 1 -> 2 once the CM4 funnel registers — modelled
      // in serviceCcniLinkState() below.
      this.dsp.romRelease();
    }
  }

  /** Forward new CM4->DSP-window bus writes to the DSP endpoint. */
  private drainDspWrites(): void {
    const evs = this.machine.dspEvents;
    for (; this.dspEventsSeen < evs.length; this.dspEventsSeen++) {
      const e = evs[this.dspEventsSeen];
      this.dsp.cm4CycleNow = this.machine.core.cycles;
      this.dsp.notifyBusWrite(e.addr, e.value);
      void MB_DOORBELL_TO_DSP;
    }
  }

  /**
   * Service the CCNI doorbells the CM4 firmware rang since the
   * last service point (Task CG): each latched delivery goes to
   * the DSP endpoint (channel 0 dispatches into the DSP
   * firmware's registration table), and the channel's busy bit
   * is retired once the DSP side has consumed the message.
   * Called at every quantum boundary in run(); also public so
   * harnesses that drive the CM4 core directly (callFunction)
   * can service a send the same way.
   */
  drainCcniDoorbells(): void {
    for (const d of this.machine.peripherals.takeCcniDoorbells()) {
      this.dsp.deliverCcniMessage(d.channel, d.word0, d.word1);
      this.machine.peripherals.ccniCompleteFromDsp(d.channel);
    }
  }

  /**
   * Advance only the DSP side (drain pending CM4->DSP writes, step the DSP
   * by `quanta` quanta worth of DSP cycles) without stepping the CM4.
   * Used by tests and by hosts that drive the CM4 separately.
   */
  pumpDsp(quanta: number): void {
    const ratio = this.clockTree.dspHz / this.clockTree.cm4Hz;
    for (let i = 0; i < quanta; i++) {
      this.drainDspWrites();
      this.dsp.cm4CycleNow = this.machine.core.cycles;
      this.dsp.step(Math.round(this.quantumCm4Cycles * ratio));
      this.serviceCcniPend();
      this.serviceCcniLinkState();
    }
  }

  /**
   * Advance the CCNI channel-1 link state (Task CG): the CM4
   * registration function (flash 0x081D053C) writes state 1
   * into word 1 of the two-module state table
   * (0x0428FCDC + 1*4, low byte — Task CY census: word 0 of
   * the same table is the CM4 host stack's own init-stage
   * byte and is never touched here), the state query
   * (sysram 0x040019F8) reads that byte, and the send funnel
   * (flash 0x081D92F8) waits for it to become 2 or 3 before
   * any channel-0 send. No code in either image ever writes
   * 2 or 3 — the DSP-side CCNI driver advances the state in
   * the shared window as the link comes up. That driver is
   * framework code (the same unmodelled layer as the receive
   * plumbing), so the SoC performs its observable effect
   * here: once the DSP is released and booted and the CM4
   * has registered (state 1), the state advances to 2 (link
   * up). MODELLED — the transition and its values are
   * firmware-proven; only the writer is modelled, because
   * the writing code is not in either firmware image.
   */
  private serviceCcniLinkState(): void {
    if (!this.dsp.released || !this.dsp.xtensaBooted) return;
    const addr = (CCNI_REG_BASE + 4) >>> 0;
    if (this.machine.read(addr, 1).value === 1) {
      this.machine.write(addr, 1, 2);
    }
  }

  /**
   * Reflect the CCNI model's DSP-side pending word into the
   * CM4's NVIC (Task CG): a posted message's pending bit is a
   * HELD indication, retired only by the dispatcher's
   * in-service handshake (peripherals.ts model 8) — not an
   * edge. The firmware's own registration path proves the
   * distinction matters: the IRQ-register helper (flash
   * 0x081CC4E8) writes the NVIC clear-pending register for the
   * IRQ being registered, so a one-shot pend posted before
   * registration would be discarded by the firmware itself;
   * the held reflection re-asserts it at the next quantum
   * boundary, and the dispatcher's handshake is what finally
   * retires it.
   *
   * Delivery: the machine's step loop (runCycles) does not
   * poll NVIC exceptions — in this emulator exceptions are
   * taken inside Cm4Core.run() — so the SoC enters the CCNI
   * exception itself at a quantum boundary when the NVIC
   * conditions the hardware would check are all met (IRQ
   * enabled and pending, core in thread mode, interrupts
   * unmasked). Making runCycles poll every exception is the
   * cleaner long-term shape, but it would move every pinned
   * boot trajectory (SysTick/PendSV would suddenly preempt
   * everywhere); it belongs to the audit's D1 work, not here.
   * The entry itself is the core's own enterException: the
   * firmware's vector trampoline and dispatcher run as real
   * code from that point.
   */
  private serviceCcniPend(): void {
    if (this.machine.peripherals.ccniPendingWord === 0) return;
    this.machine.pendIrq(CCNI_IRQ);
    const core = this.machine.core;
    if (core.halted || core.ipsr !== 0 || core.primask !== 0 || core.basepri !== 0) return;
    const enabled = (this.machine.read(0xe000e100, 4).value >>> CCNI_IRQ) & 1;
    if (!enabled) return;
    core.enterException(CCNI_IRQ + 16);
  }

  /**
   * Run the SoC for up to maxCm4Cycles of master time base.
   * Returns the stop reason: the CM4 halt/reset state, or "budget".
   */
  run(maxCm4Cycles: number): SocReport {
    const ratio = this.clockTree.dspHz / this.clockTree.cm4Hz;
    let quanta = 0;
    let reason = "budget";
    const endCycle = this.machine.core.cycles + maxCm4Cycles;
    while (this.machine.core.cycles < endCycle) {
      this.cm4.step(this.quantumCm4Cycles);
      this.drainDspWrites();
      this.drainCcniDoorbells();
      this.dsp.step(Math.round(this.quantumCm4Cycles * ratio));
      this.serviceCcniPend();
      this.serviceCcniLinkState();
      quanta++;
      if (this.machine.core.halted) { reason = this.machine.core.halted; break; }
      if (this.machine.resetRequested) { reason = "reset"; break; }
      if (this.machine.core.lockup) { reason = "fault"; break; }
    }
    const cm4Status = this.cm4.status();
    return {
      reason,
      quanta,
      cm4: cm4Status,
      dsp: this.dsp.status(),
      modelledMicroseconds: (cm4Status.cycles / this.clockTree.cm4Hz) * 1e6,
      ipcEvents: this.dsp.events.length,
      dspReleased: this.dsp.released,
    };
  }
}
