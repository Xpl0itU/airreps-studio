/**
 * The integrated AB1571AM SoC emulator: ONE firmware file in, BOTH cores
 * up (docs/timing-model.md §8).
 *
 * Composition:
 *  - Ab1571Machine is the shared memory map / bus (flash XIP, SYSRAM, the
 *    aliased RAM window, the DSP SYSRAM window, PPB, MMIO stubs, fault
 *    plumbing) and hosts the cycle-counting Cortex-M4 core.
 *  - DspEndpoint implements the DSP side of the EmulatorCore contract
 *    (CCNI mailbox + timing) with its internals stubbed at documented
 *    fidelity; a real Xtensa core replaces it behind the same interface.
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
    // bytes): attach it to the DSP endpoint's Xtensa core. The CM4
    // side is untouched — in the stock boot the DSP stays held in
    // reset, so the CM4 trace is unchanged by the attachment.
    if (raw.length >= 0xa8000) {
      this.dsp.attachXtensa(raw.subarray(0, 0xa8000));
    }
  }

  boot(): void {
    this.dsp.reset();
    this.dspEventsSeen = 0;
    this.machine.boot();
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
    }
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
      this.dsp.step(Math.round(this.quantumCm4Cycles * ratio));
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
