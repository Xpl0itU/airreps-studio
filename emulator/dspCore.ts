/**
 * DSP0 endpoint for the integrated emulator (docs/timing-model.md §8).
 *
 * Implements the EmulatorCore contract for the Tensilica Xtensa DSP.
 * Two layers:
 *
 *  - The IPC/timing contract (mailbox, doorbell release, service
 *    latency, ANC deadline accounting), modelled as before — the CM4
 *    firmware's observable behaviour depends on it, and the real CCNI
 *    register map is still UNKNOWN from firmware evidence.
 *  - Route E execution (emulator/xtensa.ts): when the SoC loads a
 *    firmware image, attachXtensa() gives the endpoint a real Xtensa
 *    interpreter core loaded with the DSP0 segment. The doorbell
 *    release boots it at the image base; with the tranche-8 system
 *    model (region TLB, window exceptions, WAITI idle, timer MMIO)
 *    the stock reset path now runs through scatter copy and RTOS
 *    start into the scheduler steady state, and runDspFunction()
 *    executes the ANC control path (anc_init, coefficient setters,
 *    OMIX switch, CCNI pool init) on real code, while
 *    XtensaCore.callLive() invokes entry points (anc_init,
 *    stream_init) against the booted state. With no image attached
 *    the endpoint is the original contract-only model, unchanged.
 *
 *  - Clock: the DSP runs on the shared clock tree (416 MHz PUBLIC-DOC
 *    maximum; operating point UNKNOWN). A held-in-reset DSP consumes no
 *    cycles; once released it is modelled as clocked for the full quantum
 *    (its internal active/idle split is UNKNOWN).
 *  - Boot: the DSP starts held in reset. The CM4 side loads the DSP image
 *    into the DSP SYSRAM window (mover segment 0 of the FOTA image IS the
 *    DSP0 image) and releases it through the mailbox doorbell modelled
 *    below; the endpoint flips to "released" when the SoC reports that
 *    doorbell write.
 *  - CCNI/IPC: two 32-bit mailbox slots + doorbells at the base of the DSP
 *    SYSRAM window (MODELLED register placement — the real CCNI register
 *    map is UNKNOWN from firmware evidence so far). Messages are serviced
 *    after a modelled service latency in DSP cycles; completion raises
 *    the return doorbell and, when the SoC wires it, a CM4 IRQ. Every
 *    message is logged with BOTH cores' cycle stamps so cross-core
 *    latency is measured on the single SoC time base.
 *  - ANC deadline accounting: audio-frame messages (type 0xA0) carry a
 *    deadline in DSP cycles (frame duration at the modelled DSP clock);
 *    the endpoint records frames serviced on time vs overruns — the same
 *    accounting the audio bridge reports (docs/audio-bridge.md).
 *
 * When the decomp track lands a real Xtensa core, it replaces this
 * endpoint behind the same interface; the IPC/timing contract above is
 * the integration surface and does not change.
 */
import type { EmulatorCore, CoreStatus } from "./core";
import { DSP_SYSRAM_PHYS, DSP_SYSRAM_SIZE } from "./machine";
import { XtensaCore, XtensaSparseMemory, type XtensaMemory, type XtensaRunOptions, type XtensaRunResult } from "./xtensa";

export const MB_BASE = DSP_SYSRAM_PHYS;
export const MB_MSG0 = MB_BASE + 0x0;
export const MB_MSG1 = MB_BASE + 0x4;
export const MB_DOORBELL_TO_DSP = MB_BASE + 0x8;
export const MB_DOORBELL_TO_CM4 = MB_BASE + 0xc;
export const MB_STATUS = MB_BASE + 0x10;
export const MSG_AUDIO_FRAME = 0xa0;

export interface IpcEvent {
  /** SoC time base (CM4 cycles) when the message was posted. */
  cm4Cycle: number;
  /** DSP cycles when the message was posted / serviced. */
  dspCyclePosted: number;
  dspCycleServiced: number | null;
  msg0: number;
  msg1: number;
  /** For audio-frame messages: deadline met (true) / overrun (false). */
  deadlineMet: boolean | null;
}

export interface DspBusView {
  readWord(addr: number): number;
  writeWord(addr: number, value: number): void;
  /** Optional sized access (the Xtensa core's shared-window backing). */
  read?(addr: number, size: 1 | 2 | 4): number;
  write?(addr: number, size: 1 | 2 | 4, value: number): void;
}

export class DspEndpoint implements EmulatorCore {
  readonly id = "dsp0";
  readonly clockHz: number;
  private bus: DspBusView;
  released = false;
  private cycles = 0;
  private serviceLatencyCycles: number;
  private pending: { readyAtDspCycle: number; ev: IpcEvent } | null = null;
  events: IpcEvent[] = [];
  framesOnTime = 0;
  framesOverrun = 0;
  /** Wired by the SoC: called when a serviced message should IRQ the CM4. */
  onServiceComplete: ((ev: IpcEvent) => void) | null = null;
  /** Current SoC time base, pushed by the scheduler each quantum. */
  cm4CycleNow = 0;
  /**
   * The real Xtensa core (Route E, emulator/xtensa.ts), attached by
   * attachXtensa() when the SoC loads a firmware image. Null when no
   * image is loaded: the endpoint then behaves exactly as the original
   * contract-only model.
   */
  xtensa: XtensaCore | null = null;
  /** True once the doorbell release has booted the Xtensa core. */
  xtensaBooted = false;

  constructor(bus: DspBusView, clockHz: number, serviceLatencyCycles = 200) {
    this.bus = bus;
    this.clockHz = clockHz;
    this.serviceLatencyCycles = serviceLatencyCycles;
  }

  reset(): void {
    this.released = false;
    this.cycles = 0;
    this.pending = null;
    this.events = [];
    this.framesOnTime = 0;
    this.framesOverrun = 0;
    this.xtensaBooted = false;
    this.xtensa?.reset();
  }

  /**
   * Attach the real Xtensa core with the DSP0 segment from the loaded
   * FOTA image. The core's memory shares the SoC's DSP SYSRAM window
   * through the bus (writes by either core are visible to the other at
   * quantum boundaries); the segment is additionally mapped at its
   * file-offset base and runtime views inside the core's own space.
   * The core boots when the doorbell releases the DSP: its reset path
   * executes from image offset 0 on real code, and with the tranche-8
   * system model it proceeds past the reset path's WITLB (phase 1
   * faulted there) through scatter copy and RTOS start.
   */
  attachXtensa(segment: Uint8Array): void {
    const bus = this.bus;
    const windowMem: XtensaMemory = {
      read: (addr, size) => (bus.read ? bus.read(addr, size) : bus.readWord(addr)),
      write: (addr, size, value) => {
        if (bus.write) bus.write(addr, size, value);
        else bus.writeWord(addr, value);
      },
    };
    const mem = new XtensaSparseMemory();
    mem.addExternal(DSP_SYSRAM_PHYS, DSP_SYSRAM_SIZE, windowMem);
    this.xtensa = new XtensaCore(this.clockHz, mem);
    this.xtensa.loadSegment(segment);
    this.xtensaBooted = false;
  }

  /**
   * Execute a DSP firmware function on the real Xtensa core (the ANC
   * control path: anc_init, the coefficient setters, the OMIX switch,
   * the CCNI pool init). Runtime callees are stubbed only when the
   * caller registered stubs on `xtensa` first. Throws when no image
   * has been attached.
   */
  runDspFunction(entry: number, args: number[] = [], opts: XtensaRunOptions = {}): XtensaRunResult {
    if (!this.xtensa) throw new Error("DspEndpoint.runDspFunction: no DSP image attached (call attachXtensa via Ab1571Soc.loadImage first)");
    return this.xtensa.runFunction(entry, args, opts);
  }

  /**
   * Boot the attached Xtensa core from reset (XtensaCore.boot) — the
   * fuller-boot path: reset code, TLB programming, scatter copy, RTOS
   * start, ending in the scheduler steady state (status
   * "instruction-limit" when the budget ends with the core still
   * running). Throws when no image has been attached.
   */
  bootXtensa(maxInstructions = 10_000_000): ReturnType<XtensaCore["boot"]> {
    if (!this.xtensa) throw new Error("DspEndpoint.bootXtensa: no DSP image attached (call attachXtensa via Ab1571Soc.loadImage first)");
    const res = this.xtensa.boot(maxInstructions);
    this.xtensaBooted = true;
    return res;
  }

  /**
   * Invoke a firmware entry point on the BOOTED Xtensa core
   * (XtensaCore.callLive): anc_init, stream_init and the stream
   * process entries operate on state the boot built, so they must be
   * called this way rather than through runDspFunction's fresh reset.
   * Throws when no image has been attached.
   */
  callDspFunctionLive(entry: number, args: number[] = [], opts: XtensaRunOptions = {}): XtensaRunResult {
    if (!this.xtensa) throw new Error("DspEndpoint.callDspFunctionLive: no DSP image attached (call attachXtensa via Ab1571Soc.loadImage first)");
    return this.xtensa.callLive(entry, args, opts);
  }

  /** SoC reports a CM4-side write inside the DSP SYSRAM window. */
  notifyBusWrite(addr: number, _value: number): void {
    if (addr === MB_DOORBELL_TO_DSP && !this.released) {
      this.released = true;
      if (this.xtensa && !this.xtensaBooted) {
        // Doorbell release boots the real core at the image base.
        this.xtensa.reset();
        this.xtensa.pc = 0;
        this.xtensaBooted = true;
      }
    }
    if (addr === MB_DOORBELL_TO_DSP && this.bus.readWord(MB_DOORBELL_TO_DSP) !== 0 && this.pending === null) {
      const ev: IpcEvent = {
        cm4Cycle: this.cm4CycleNow,
        dspCyclePosted: this.cycles,
        dspCycleServiced: null,
        msg0: this.bus.readWord(MB_MSG0),
        msg1: this.bus.readWord(MB_MSG1),
        deadlineMet: null,
      };
      this.pending = { readyAtDspCycle: this.cycles + this.serviceLatencyCycles, ev };
      this.events.push(ev);
    }
  }

  step(budgetCycles: number): number {
    if (!this.released) return 0; // held in reset: clock gated, no cycles burn
    this.cycles += budgetCycles;
    // The real Xtensa core executes on the same budget (its own clock
    // domain) until it halts/faults; the mailbox contract below is
    // independent of how far the reset path gets.
    if (this.xtensa && this.xtensaBooted && !this.xtensa.halted) {
      this.xtensa.step(budgetCycles);
    }
    if (this.pending && this.cycles >= this.pending.readyAtDspCycle) {
      const { ev, readyAtDspCycle } = this.pending;
      this.pending = null;
      ev.dspCycleServiced = readyAtDspCycle;
      // Audio-frame deadline accounting: msg1 carries the frame deadline
      // in DSP cycles from posting (frame duration at the DSP clock).
      if ((ev.msg0 >>> 24) === MSG_AUDIO_FRAME) {
        const deadline = ev.dspCyclePosted + ev.msg1;
        ev.deadlineMet = readyAtDspCycle <= deadline;
        if (ev.deadlineMet) this.framesOnTime++;
        else this.framesOverrun++;
      }
      this.bus.writeWord(MB_DOORBELL_TO_DSP, 0);
      this.bus.writeWord(MB_DOORBELL_TO_CM4, 1);
      this.onServiceComplete?.(ev);
    }
    return budgetCycles;
  }

  status(): CoreStatus {
    if (this.xtensa && this.xtensaBooted) {
      const s = this.xtensa.status();
      return {
        pc: s.pc,
        cycles: this.cycles,
        instructions: s.instructions,
        halted: s.halted,
        faultInfo: s.faultInfo,
      };
    }
    return {
      pc: 0,
      cycles: this.cycles,
      instructions: 0,
      halted: this.released ? null : "held-in-reset",
      faultInfo: null,
    };
  }
}
