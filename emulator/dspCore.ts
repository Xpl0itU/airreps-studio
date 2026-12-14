/**
 * DSP0 endpoint for the integrated emulator (docs/timing-model.md §8).
 *
 * Implements the EmulatorCore contract for the Tensilica Xtensa DSP.
 * Two layers:
 *
 *  - The IPC/timing contract (mailbox, doorbell release, service
 *    latency, ANC deadline accounting), modelled as before — this
 *    layer serves the labelled-model consumers (the ANC lab's
 *    modelled path); it is NOT the firmware's IPC interface.
 *  - The firmware's own IPC interface is CCNI (Task CG): register
 *    blocks at 0xA2200000/0xA2210000 modelled in peripherals.ts
 *    (model 8), payload windows in the shared sysram, and — on
 *    this side — delivery into the DSP firmware's registration
 *    table dispatch (deliverCcniMessage below; contract in
 *    docs/ccni-model.md). The DSP release is a ROM step, not a
 *    firmware action: romRelease() performs it at SoC boot.
 *  - Route E execution (emulator/xtensa.ts): when the SoC loads a
 *    firmware image, attachXtensa() gives the endpoint a real Xtensa
 *    interpreter core loaded with the DSP0 segment. The release
 *    boots it at the image base; with the tranche-8 system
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
 *  - Boot: the DSP starts held in reset. The DSP image reaches
 *    its SYSRAM window as mover segment 0 of the FOTA image, and
 *    the release is performed by the boot ROM before the CM4 app
 *    runs — no CM4 firmware code releases the DSP (the boundary
 *    census, dsp-emu/docs/cm4-dsp-boundary-cm4side.md §2/§5).
 *    Ab1571Soc.boot() therefore calls romRelease() when an image
 *    is attached, and posts the release's first CM4-visible
 *    signal, the CCNI channel-8 DSP-up event. The mailbox
 *    doorbell below still releases the endpoint in the
 *    contract-only configuration (no image attached), where the
 *    synthetic SoC contract tests exercise it.
 *  - Mailbox (labelled model only): two 32-bit mailbox slots +
 *    doorbells at the base of the DSP SYSRAM window (MODELLED
 *    register placement — an integration surface for the ANC
 *    lab's labelled-model path, never claimed as the firmware's
 *    interface; the firmware's interface is CCNI, above).
 *    Messages are serviced after a modelled service latency in
 *    DSP cycles; completion raises the return doorbell and, when
 *    the SoC wires it, a CM4 IRQ. Every message is logged with
 *    BOTH cores' cycle stamps so cross-core latency is measured
 *    on the single SoC time base.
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

/**
 * CCNI shared windows (Task CG): the payload window (TX/RX
 * arrays + per-channel registration area, 0x0428FC00..0x0428FE00)
 * and the bulk staging window (0x04258500..0x04258D00) are
 * ordinary shared sysram — on hardware both cores address the
 * same cells. attachXtensa exposes exactly these two windows
 * of the machine's RAM2 to the DSP core (the rest of the DSP's
 * 0x04000000..0x04800000 space stays core-local; see
 * docs/ccni-model.md for why the sharing is scoped to the
 * windows the CCNI contract touches).
 */
export const CCNI_SHARED_WINDOW_BASE = 0x0428fc00;
export const CCNI_SHARED_WINDOW_SIZE = 0x200;
export const CCNI_STAGING_WINDOW_BASE = 0x04258500;
export const CCNI_STAGING_WINDOW_SIZE = 0x800;
/**
 * The DSP audio-message context (registration table owner):
 * proven from the registrar/builder code (DSP file
 * 0x322F4/0x31408) — pool pointer at +0x24, list head at +0x28,
 * nodes {+0: u16 msgid, +2: u8 class, +4: u32 handler,
 * +8: u32 next}, 12 bytes each.
 */
export const CCNI_TABLE_CTX = 0x04557e90;
export const CCNI_TABLE_HEAD_OFFSET = 0x28;

/** One CCNI delivery into the DSP side (Task CG). */
export interface CcniDelivery {
  channel: number;
  word0: number;
  word1: number;
  /** word0 >> 16 for channel-0 messages; null for bare events. */
  msgid: number | null;
  /** The registered handler the dispatch invoked, if any. */
  handler: number | null;
  /** callLive status of the handler run; null when no handler ran. */
  handlerStatus: string | null;
}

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
  /** CCNI deliveries into the DSP side, in order (Task CG). */
  ccniLog: CcniDelivery[] = [];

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
    this.ccniLog = [];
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
    // CCNI shared windows (Task CG): the payload window and the
    // bulk staging window are shared sysram — the DSP core
    // addresses the same machine RAM2 cells the CM4 writes.
    mem.addExternal(CCNI_SHARED_WINDOW_BASE, CCNI_SHARED_WINDOW_SIZE, windowMem);
    mem.addExternal(CCNI_STAGING_WINDOW_BASE, CCNI_STAGING_WINDOW_SIZE, windowMem);
    // Shared peripheral aperture (Task CM): the DSP core's whole
    // 0xA0000000-0xB0000000 window routes to the machine's bus,
    // registered BEFORE the XtensaCore constructor installs its
    // standalone private store for the same range (external
    // ranges are searched in registration order, first match
    // wins). Before this, DSP accesses to the CCNI blocks (and
    // every other A-family both cores touch: A202/A203/A211/
    // A213/A21F...) landed in a private shadow store — a
    // DSP-initiated CCNI send (DSP file 0x17840: busy-check
    // 0xA221000C, doorbell 0xA2210004) read busy=0 forever and
    // rang a shadow doorbell, silently vanishing instead of
    // delivering. Now both cores address the same modelled
    // registers (peripherals.ts models 1-15) and the same
    // generic store, with the machine's first-touch log
    // recording DSP touches too. Standalone DSP drives (no SoC)
    // keep the core-local store.
    mem.addExternal(0xa0000000, 0x10000000, windowMem);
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

  /**
   * The ROM release step (Task CG): on real hardware the boot
   * ROM releases DSP0 from reset before the CM4 application
   * runs — no CM4 firmware code performs or gates the release
   * (the boundary census found no CM4-side release doorbell;
   * dsp-emu/docs/cm4-dsp-boundary-cm4side.md §2/§5). The SoC
   * calls this at boot when an image is attached; the attached
   * core is reset to its image base and stepped by the normal
   * scheduler from there. The release's first CM4-visible
   * signal — the CCNI channel-8 DSP-up event — is posted by
   * the SoC through the CCNI model (peripherals.ts model 8).
   * With no image attached this only flips the released flag
   * (the contract-only configuration).
   */
  romRelease(): void {
    this.released = true;
    if (this.xtensa && !this.xtensaBooted) {
      this.xtensa.reset();
      this.xtensa.pc = 0;
      this.xtensaBooted = true;
    }
  }

  /**
   * Deliver one CCNI message to the DSP side (Task CG): the
   * SoC calls this for each doorbell the CM4 firmware rings
   * (peripherals.ts model 8 latched the payload from the TX
   * window at ring time). Channel 0 is the audio-message
   * channel: the delivery performs the firmware's own
   * registration-table dispatch — the table the DSP firmware's
   * registrar built in DSP memory is walked for the message's
   * id (word0 >> 16) and the registered handler is invoked on
   * the real core with the proven argument convention
   * (a2 = word0, a3 = word1: the PEQ handler thunk forwards a3
   * as the descriptor pointer, the ANC-gain handler routes on
   * a2's param field and carries a3 into its leaves —
   * dsp-control-parameters.md §9.5). The RTOS/framework
   * plumbing between the CCNI hardware and the dispatch (the
   * framework receive callback registered by the pool init) is
   * NOT modelled — no corpus artefact names it — so the
   * delivery enters at the dispatch, the same level the
   * boundary analysis recommends modelling the DSP side at.
   * Other channels are consumed and logged: their DSP-side
   * handling is framework-internal and uncharacterised, and
   * the CM4 side only requires the busy bit to retire (the
   * SoC clears it after this call). Returns the delivery
   * record.
   */
  deliverCcniMessage(channel: number, word0: number, word1: number): CcniDelivery {
    const rec: CcniDelivery = {
      channel, word0: word0 >>> 0, word1: word1 >>> 0,
      msgid: channel === 0 ? (word0 >>> 16) & 0xffff : null,
      handler: null, handlerStatus: null,
    };
    this.ccniLog.push(rec);
    if (channel !== 0 || !this.xtensa || !this.released || !this.xtensaBooted) return rec;
    const mem = this.xtensa.memory;
    let node = mem.read((CCNI_TABLE_CTX + CCNI_TABLE_HEAD_OFFSET) >>> 0, 4) >>> 0;
    for (let i = 0; i < 256 && node !== 0; i++) {
      const id = mem.read(node, 2) & 0xffff;
      const handler = mem.read((node + 4) >>> 0, 4) >>> 0;
      const next = mem.read((node + 8) >>> 0, 4) >>> 0;
      if (id === rec.msgid) {
        rec.handler = handler;
        const res = this.xtensa.callLive(handler, [rec.word0, rec.word1], { maxInstructions: 2_000_000 });
        rec.handlerStatus = res.status;
        return rec;
      }
      node = next;
    }
    return rec;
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
