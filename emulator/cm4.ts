/**
 * Cycle-counting Cortex-M4 (ARMv7E-M, Thumb-2) interpreter core.
 *
 * This is the execution heart of the local AB1571AM firmware emulator.
 * Design choice (vs driving Unicorn from TS): a hand interpreter gives
 * per-instruction cycle attribution, which is the entire point of the
 * timing model (docs/timing-model.md) — Unicorn counts instructions but
 * does not expose a Cortex-M4 pipeline timing model, so benchmark numbers
 * from it would be instruction counts dressed as time. The interpreter
 * implements the Thumb-2 subset the firmware uses (integer + DSP
 * extensions + the VFP single/double basics the soft-float ABI leaves in
 * the instruction stream), with base cycle costs from the ARM Cortex-M4
 * TRM instruction-timing table plus per-region wait states charged by
 * the bus (machine.ts). Decode tables were fitted against assembler
 * ground truth (clang --target=armv7em), not recalled documentation.
 *
 * Honest limits (see timing-model.md §4): no pipeline interlock
 * modelling beyond the TRM table, no flash-cache hit/miss modelling,
 * SDIV/UDIV early termination approximated, FPU exception/lazy-stacking
 * behaviour simplified. Undefined instructions throw — loudly, with the
 * PC — instead of being silently skipped.
 */

export interface Bus {
  /** Instruction fetch (16-bit). No cycle charge: fetch cost lives in the base instruction costs. */
  fetch16(addr: number): number;
  /** Data read; returns value and the region wait-state cycles to add. */
  read(addr: number, size: 1 | 2 | 4): { value: number; wait: number };
  /** Data write; returns the region wait-state cycles to add. */
  write(addr: number, size: 1 | 2 | 4, value: number): { wait: number };
}

export class UndefinedInstruction extends Error {
  constructor(public pc: number, public hw0: number, public hw1: number) {
    super(`Undefined/unimplemented instruction at 0x${pc.toString(16)}: ${hw0.toString(16).padStart(4, "0")}${hw1 ? " " + hw1.toString(16).padStart(4, "0") : ""}`);
  }
}

/**
 * Raised by the bus for accesses the real chip would fault on:
 * kind "mem" -> MemFault (4), "bus" -> BusFault (5), "usage" -> UsageFault (6).
 * The core converts these to exception entry when faultsAsExceptions is set
 * (boot runs), and rethrows them otherwise (benchmarks/unit tests), exactly
 * the fail-faithful split documented in docs/fault-model.md.
 */
export class BusFault extends Error {
  constructor(public kind: "mem" | "bus" | "usage", public addr: number, msg: string) {
    super(msg);
  }
}

export type HaltReason = "budget" | "breakpoint" | "returned" | "wfi" | "fault";

/**
 * One instruction recorded by the ring-buffer trace (see
 * Cm4Core.startTrace). `insn` is the number of instructions the core
 * had completed when this one was fetched — the same convention as
 * the machine's breakpoint hits, so a trace entry and a break hit
 * for the same instruction carry the same number. `regs` is the
 * register state BEFORE the instruction executes:
 * [r0..r12, sp, lr]. `hw` is the raw encoding (hw0 in the low half,
 * hw1 in the high half for a 32-bit instruction); it stays 0 when
 * the fetch itself faulted, so a faulting fetch still leaves an
 * entry naming the address that could not be fetched.
 */
export interface TraceEntry {
  insn: number;
  pc: number;
  hw: number;
  regs: number[];
}

const N_BIT = 1 << 31, Z_BIT = 1 << 30, C_BIT = 1 << 29, V_BIT = 1 << 28, Q_BIT = 1 << 27;

export class Cm4Core {
  r = new Uint32Array(13); // r0..r12
  msp = 0; psp = 0;
  lr = 0; pc = 0;
  // APSR flags kept as fields for speed; composed into xpsr on demand.
  n = false; z = false; c = false; v = false; q = false;
  ge = 0; // APSR GE[3:0]
  itState = 0; // 8-bit IT state (0 = not in a block)
  ipsr = 0; // current exception number (0 = thread mode)
  primask = 0; basepri = 0; faultmask = 0; control = 0; // CONTROL: bit0 nPRIV, bit1 SPSEL, bit2 FPCA
  s = new Float32Array(32); // VFP single regs; d[i] = s[2i] pair viewed as float64 via scratch
  d = new Float64Array(16);
  fpscrN = false; fpscrZ = false; fpscrC = false; fpscrV = false;
  cycles = 0;
  instructions = 0;
  exclusiveAddr = -1;
  halted: HaltReason | null = null;
  faultInfo = "";
  /** Set by the machine: returns an exception number to take before the next instruction, or null. */
  pollException: (() => number | null) | null = null;
  /**
   * True while executing a non-final instruction of an IT block: the
   * architecture suppresses APSR updates there (the predicated encodings
   * behave as their non-flag-setting forms), so conditions later in the
   * block still see the flags the block was entered with.
   */
  suppressFlags = false;
  /** Set by the machine: called on SVC instruction (returns true if handled as a hook, skipping exception entry). */
  onSvc: ((imm: number) => boolean) | null = null;
  trapAddress = 0xfffffffe; // callFunction return sentinel
  // Fail-faithful fault model (docs/fault-model.md)
  div0Trp = false; // CCR.DIV_0_TRP (set by the machine when firmware writes CCR)
  unalignTrp = false; // CCR.UNALIGN_TRP
  faultsAsExceptions = false; // boot runs: true; benchmarks/tests: false (faults throw)
  onFault: ((exc: number, addr: number, info: string) => void) | null = null;
  lockup = false;
  private excStack: number[] = [];
  // Ring-buffer instruction trace (debug tooling, Task BI). Null =
  // disabled; stepInner pays one null check per instruction when
  // off, and recording never touches cycles/instructions/register
  // state, so pinned runs are bit-identical with the facility
  // present, on or off. The buffer survives resetAt() (it is a
  // debugger facility, like the machine's breakpoints).
  private traceBuf: TraceEntry[] | null = null;
  private traceHead = 0; // next write slot
  private traceLen = 0; // entries currently valid (<= capacity)

  /** Start recording the last `capacity` executed instructions. */
  startTrace(capacity: number): void {
    this.traceBuf = new Array(Math.max(1, capacity | 0));
    this.traceHead = 0;
    this.traceLen = 0;
  }

  /** Stop recording (recorded entries are discarded). */
  stopTrace(): void {
    this.traceBuf = null;
    this.traceHead = 0;
    this.traceLen = 0;
  }

  get tracing(): boolean { return this.traceBuf !== null; }

  /** The recorded entries, oldest first. Empty when disabled. */
  traceEntries(): TraceEntry[] {
    if (!this.traceBuf) return [];
    const cap = this.traceBuf.length;
    const out: TraceEntry[] = [];
    const start = (this.traceHead - this.traceLen + cap) % cap;
    for (let i = 0; i < this.traceLen; i++) out.push(this.traceBuf[(start + i) % cap]);
    return out;
  }

  constructor(public bus: Bus) {}

  get sp(): number { return this.ipsr !== 0 || (this.control & 2) === 0 ? this.msp : this.psp; }
  set sp(val: number) { if (this.ipsr !== 0 || (this.control & 2) === 0) this.msp = val >>> 0; else this.psp = val >>> 0; }

  getReg(i: number): number {
    if (i < 13) return this.r[i];
    if (i === 13) return this.sp;
    if (i === 14) return this.lr;
    return this.pc;
  }
  setReg(i: number, val: number): void {
    val = val >>> 0;
    if (i < 13) this.r[i] = val;
    else if (i === 13) this.sp = val;
    else if (i === 14) this.lr = val;
    else this.pc = val;
  }

  xpsr(): number {
    let x = this.ipsr & 0x1ff;
    if (this.n) x |= N_BIT; if (this.z) x |= Z_BIT; if (this.c) x |= C_BIT; if (this.v) x |= V_BIT; if (this.q) x |= Q_BIT;
    x |= (this.ge & 0xf) << 16;
    x |= ((this.itState & 0x3) << 25) | ((this.itState & 0xfc) << 8);
    x |= 1 << 24; // Thumb bit
    return x >>> 0;
  }
  loadXpsr(x: number): void {
    this.n = !!(x & N_BIT); this.z = !!(x & Z_BIT); this.c = !!(x & C_BIT); this.v = !!(x & V_BIT); this.q = !!(x & Q_BIT);
    this.ge = (x >> 16) & 0xf;
    this.itState = ((x >> 25) & 0x3) | ((x >> 8) & 0xfc);
    // ipsr is NOT loaded from stacked xPSR on exception return path (handled by caller)
  }

  // ---- flag helpers -------------------------------------------------------
  private setNZ(res: number): void { if (this.suppressFlags) return; this.n = !!(res & 0x80000000); this.z = (res >>> 0) === 0; }
  private addFlags(a: number, b: number, carryIn: number): number {
    const sum = (a >>> 0) + (b >>> 0) + carryIn;
    const res = sum >>> 0;
    this.setNZ(res);
    if (!this.suppressFlags) {
      this.c = sum > 0xffffffff;
      this.v = (!!((a ^ res) & (b ^ res) & 0x80000000));
    }
    return res;
  }
  private subFlags(a: number, b: number, carryIn: number): number {
    // a - b - (1-carryIn) computed as a + ~b + carryIn
    return this.addFlags(a, (~b) >>> 0, carryIn);
  }
  private logicFlags(res: number, carry: boolean): void { this.setNZ(res); if (!this.suppressFlags) this.c = carry; }
  private condPassed(cond: number): boolean {
    let base: boolean;
    switch (cond >> 1) {
      case 0: base = this.z; break; // EQ/NE
      case 1: base = this.c; break; // CS/CC
      case 2: base = this.n; break; // MI/PL
      case 3: base = this.v; break; // VS/VC
      case 4: base = this.c && !this.z; break; // HI/LS
      case 5: base = this.n === this.v; break; // GE/LT
      case 6: base = this.n === this.v && !this.z; break; // GT/LE
      default: base = true; break; // AL
    }
    // Odd condition codes invert the even one's result (except AL=0xE).
    return (cond & 1) === 1 && cond !== 0xe ? !base : base;
  }
  /** Shift with carry-out. type: 0 LSL, 1 LSR, 2 ASR, 3 ROR. Returns [result, carry]. */
  private shiftC(val: number, type: number, amt: number): [number, boolean] {
    val = val >>> 0;
    if (amt === 0) return [val, this.c];
    switch (type) {
      case 0: // LSL
        if (amt > 32) return [0, false];
        if (amt === 32) return [0, (val & 1) !== 0];
        return [(val << amt) >>> 0, ((val >>> (32 - amt)) & 1) !== 0];
      case 1: // LSR
        if (amt > 32) return [0, false];
        if (amt === 32) return [0, (val & 0x80000000) !== 0];
        return [val >>> amt, ((val >>> (amt - 1)) & 1) !== 0];
      case 2: { // ASR
        const sv = val | 0;
        if (amt >= 32) return [val & 0x80000000 ? 0xffffffff : 0, (val & 0x80000000) !== 0];
        return [(sv >> amt) >>> 0, ((val >>> (amt - 1)) & 1) !== 0];
      }
      default: { // ROR
        const a = amt & 31;
        if (a === 0) return [val, (val & 0x80000000) !== 0];
        const res = ((val >>> a) | (val << (32 - a))) >>> 0;
        return [res, (res & 0x80000000) !== 0];
      }
    }
  }
  private thumbExpandImm(imm12: number): [number, boolean] {
    const top = imm12 >> 10;
    if (top === 0) {
      switch ((imm12 >> 8) & 3) {
        case 0: return [imm12 & 0xff, this.c];
        case 1: { const b = imm12 & 0xff; return [((b << 16) | b) >>> 0, this.c]; }
        case 2: { const b = imm12 & 0xff; return [((b << 24) | (b << 8)) >>> 0, this.c]; }
        default: { const b = imm12 & 0xff; return [((b << 24) | (b << 16) | (b << 8) | b) >>> 0, this.c]; }
      }
    }
    const unrot = 0x80 | (imm12 & 0x7f);
    const rot = (imm12 >> 7) & 0x1f;
    const res = ((unrot >>> rot) | (unrot << (32 - rot))) >>> 0;
    return [res, (res & 0x80000000) !== 0];
  }
  private divCycles(a: number, b: number): number {
    // Documented 2..12 range with early termination; approximation from
    // the operand bit-length difference (timing-model.md §4).
    if (b === 0) return 2;
    const bits = Math.max(0, (32 - Math.clz32(a >>> 0)) - (32 - Math.clz32(b >>> 0)));
    return Math.min(12, 2 + Math.ceil(bits / 3));
  }

  // ---- memory via bus (charges wait states) ------------------------------
  private rd(addr: number, size: 1 | 2 | 4): number {
    addr = addr >>> 0;
    if ((size === 4 && (addr & 3) !== 0) || (size === 2 && (addr & 1) !== 0)) {
      // Cortex-M4 permits unaligned single accesses when UNALIGN_TRP=0;
      // with the trap set (or for multi-accesses, checked by callers) it faults.
      if (this.unalignTrp) throw new BusFault("usage", addr, `Unaligned ${size * 8}-bit read at 0x${addr.toString(16)} (UNALIGN_TRP set)`);
    }
    const { value, wait } = this.bus.read(addr, size);
    this.cycles += wait;
    return value >>> 0;
  }
  private wr(addr: number, size: 1 | 2 | 4, value: number): void {
    addr = addr >>> 0;
    if ((size === 4 && (addr & 3) !== 0) || (size === 2 && (addr & 1) !== 0)) {
      if (this.unalignTrp) throw new BusFault("usage", addr, `Unaligned ${size * 8}-bit write at 0x${addr.toString(16)} (UNALIGN_TRP set)`);
    }
    const { wait } = this.bus.write(addr, size, value >>> 0);
    this.cycles += wait;
  }
  /** Alignment check for multi-word accesses (LDM/STM/LDRD/STRD fault on unaligned bases regardless of UNALIGN_TRP). */
  private checkMultiAligned(addr: number): void {
    if ((addr & 3) !== 0) throw new BusFault("usage", addr, `Unaligned multi-word access at 0x${addr.toString(16)}`);
  }
  rd8(a: number): number { return this.rd(a, 1); }
  rd16(a: number): number { return this.rd(a, 2); }
  rd32(a: number): number { return this.rd(a, 4); }
  wr8(a: number, v: number): void { this.wr(a, 1, v & 0xff); }
  wr16(a: number, v: number): void { this.wr(a, 2, v & 0xffff); }
  wr32(a: number, v: number): void { this.wr(a, 4, v); }

  // ---- exceptions ----------------------------------------------------------
  vtor = 0;
  /** Perform exception entry for exception number `exc` (vector from VTOR table). */
  enterException(exc: number): void {
    const usePsp = this.ipsr === 0 && (this.control & 2) !== 0;
    let sp = usePsp ? this.psp : this.msp;
    const fpca = (this.control & 4) !== 0;
    const ext = fpca; // extended frame when FPCA set (simplification: no lazy stacking)
    const frameSize = ext ? 0x68 : 0x20;
    sp = (sp - frameSize) >>> 0;
    // Stack frame: r0,r1,r2,r3,r12,lr,pc,xpsr (+ s0..s15, fpscr, reserved if ext)
    this.wr32(sp + 0x00, this.r[0]); this.wr32(sp + 0x04, this.r[1]);
    this.wr32(sp + 0x08, this.r[2]); this.wr32(sp + 0x0c, this.r[3]);
    this.wr32(sp + 0x10, this.r[12]); this.wr32(sp + 0x14, this.lr);
    this.wr32(sp + 0x18, this.pc); this.wr32(sp + 0x1c, this.xpsr());
    if (ext) {
      for (let i = 0; i < 16; i++) this.wr32(sp + 0x20 + i * 4, this.sBits(i));
      this.wr32(sp + 0x60, 0); // FPSCR (flags not stacked in this simplification)
    }
    if (usePsp) this.psp = sp; else this.msp = sp;
    const fromHandler = this.ipsr !== 0;
    this.lr = (fromHandler ? 0xfffffff1 : usePsp ? 0xfffffffd : 0xfffffff9) >>> 0;
    if (ext) this.lr = (this.lr & ~0x10) >>> 0;
    this.excStack.push(this.ipsr);
    this.ipsr = exc;
    this.itState = 0;
    const vec = this.rd32((this.vtor + exc * 4) >>> 0);
    this.pc = vec & ~1;
    this.cycles += 12; // documented stacking cost
  }
  private exceptionReturn(excRet: number): void {
    const toPsp = (excRet & 4) !== 0;
    const ext = (excRet & 0x10) === 0;
    let sp = toPsp ? this.psp : this.msp;
    this.r[0] = this.rd32(sp + 0x00); this.r[1] = this.rd32(sp + 0x04);
    this.r[2] = this.rd32(sp + 0x08); this.r[3] = this.rd32(sp + 0x0c);
    this.r[12] = this.rd32(sp + 0x10); this.lr = this.rd32(sp + 0x14);
    const retPc = this.rd32(sp + 0x18);
    const stackedXpsr = this.rd32(sp + 0x1c);
    if (ext) { for (let i = 0; i < 16; i++) this.setSbits(i, this.rd32(sp + 0x20 + i * 4)); }
    sp = (sp + (ext ? 0x68 : 0x20)) >>> 0;
    if (toPsp) this.psp = sp; else this.msp = sp;
    this.loadXpsr(stackedXpsr);
    this.ipsr = this.excStack.pop() ?? 0;
    this.pc = retPc & ~1;
    this.cycles += 10;
  }
  private sBits(i: number): number {
    const buf = new ArrayBuffer(4); const f = new Float32Array(buf); const u = new Uint32Array(buf);
    f[0] = this.s[i]; return u[0];
  }
  private setSbits(i: number, bits: number): void {
    const buf = new ArrayBuffer(4); const f = new Float32Array(buf); const u = new Uint32Array(buf);
    u[0] = bits >>> 0; this.s[i] = f[0];
  }
  private dBits(i: number): [number, number] { return [this.sBits(2 * i), this.sBits(2 * i + 1)]; }
  private setD(i: number, val: number): void {
    const buf = new ArrayBuffer(8); const f = new Float64Array(buf); const u = new Uint32Array(buf);
    f[0] = val; this.setSbits(2 * i, u[0]); this.setSbits(2 * i + 1, u[1]);
    this.d[i] = val;
  }
  private getD(i: number): number {
    const buf = new ArrayBuffer(8); const u = new Uint32Array(buf); const f = new Float64Array(buf);
    const [lo, hi] = this.dBits(i); u[0] = lo; u[1] = hi; return f[0];
  }

  /** Reset to a bare entry point (AB157x images have no vector table at the app base). */
  resetAt(entryPc: number, initialSp: number): void {
    this.pc = entryPc & ~1; this.msp = initialSp >>> 0; this.psp = 0;
    this.lr = 0xffffffff; this.ipsr = 0; this.itState = 0;
    this.primask = 0; this.faultmask = 0; this.basepri = 0; this.control = 0;
    this.cycles = 0; this.instructions = 0; this.halted = null; this.exclusiveAddr = -1;
  }

  /**
   * Call a function with the AAPCS (args in r0..r3, extra state set by caller).
   * Returns when the function returns (pc reaches the trap address).
   */
  callFunction(addr: number, args: number[], opts: { maxCycles?: number; sp?: number } = {}): { cycles: number; instructions: number; r0: number } {
    const savedPc = this.pc, savedLr = this.lr, savedSp = this.sp;
    if (opts.sp !== undefined) this.sp = opts.sp;
    for (let i = 0; i < Math.min(4, args.length); i++) this.r[i] = args[i] >>> 0;
    this.lr = (this.trapAddress | 1) >>> 0; // Thumb bit set so BX LR is not mistaken for EXC_RETURN
    this.pc = addr & ~1;
    const c0 = this.cycles, i0 = this.instructions;
    const res = this.run({ maxCycles: opts.maxCycles ?? 100_000_000 });
    const out = { cycles: this.cycles - c0, instructions: this.instructions - i0, r0: this.r[0] };
    if (res !== "returned" && res !== "budget") throw new Error(`callFunction 0x${addr.toString(16)} halted: ${res} ${this.faultInfo}`);
    this.pc = savedPc; this.lr = savedLr; this.sp = savedSp; this.halted = null;
    return out;
  }

  run(opts: { maxCycles: number; breakAt?: Set<number>; onStep?: (pc: number) => void }): HaltReason {
    const end = this.cycles + opts.maxCycles;
    while (this.cycles < end) {
      if (this.pc === this.trapAddress) { this.halted = "returned"; return "returned"; }
      if (opts.breakAt && opts.breakAt.has(this.pc)) { this.halted = "breakpoint"; return "breakpoint"; }
      if (this.pollException) {
        const exc = this.pollException();
        if (exc !== null) { this.enterException(exc); continue; }
      }
      if (opts.onStep) opts.onStep(this.pc);
      this.step();
      if (this.halted) return this.halted;
    }
    this.halted = "budget";
    return "budget";
  }

  // ---- execution -----------------------------------------------------------
  step(): void {
    try {
      this.stepInner();
    } catch (e) {
      if (e instanceof BusFault || e instanceof UndefinedInstruction) this.handleFault(e);
      else throw e;
    }
  }

  /**
   * Convert a raised fault into exception entry, escalation, or lockup —
   * or rethrow when faultsAsExceptions is off (benchmark/test mode).
   * Escalation (ARM ARM): a fault taken while a configurable fault handler
   * is active becomes HardFault; a fault inside HardFault is lockup.
   */
  private handleFault(e: BusFault | UndefinedInstruction): void {
    const exc = e instanceof UndefinedInstruction ? 6 : e.kind === "mem" ? 4 : e.kind === "bus" ? 5 : 6;
    const addr = e instanceof UndefinedInstruction ? e.pc : e.addr;
    if (!this.faultsAsExceptions) throw e;
    if (this.ipsr === 3 || this.lockup) {
      this.lockup = true;
      this.halted = "fault";
      this.faultInfo = `LOCKUP: fault inside HardFault handler: ${e.message}`;
      return;
    }
    this.onFault?.(exc, addr, e.message);
    if (this.ipsr >= 4 && this.ipsr <= 6) {
      this.onFault?.(3, addr, `escalated from exception ${exc}`);
      this.enterException(3);
      return;
    }
    this.enterException(exc);
  }

  private stepInner(): void {
    const pc0 = this.pc;
    // Trace recording (Task BI): snapshot BEFORE the fetch, so an
    // instruction whose fetch or execution faults still leaves an
    // entry; the encoding is filled in once fetched. Read-only —
    // no effect on cycles, registers or control flow.
    let traceEntry: TraceEntry | null = null;
    if (this.traceBuf !== null) {
      traceEntry = {
        insn: this.instructions, pc: pc0, hw: 0,
        regs: [...this.r, this.sp, this.lr],
      };
      this.traceBuf[this.traceHead] = traceEntry;
      this.traceHead = (this.traceHead + 1) % this.traceBuf.length;
      if (this.traceLen < this.traceBuf.length) this.traceLen++;
    }
    const inIt = (this.itState & 0xf) !== 0;
    const itCond = inIt ? (this.itState >> 4) & 0xf : -1;
    const hw0 = this.bus.fetch16(pc0);
    const is32 = (hw0 >> 13) === 0x7 && ((hw0 >> 11) & 0x3) !== 0;
    const len = is32 ? 4 : 2;
    const hw1 = is32 ? this.bus.fetch16(pc0 + 2) : 0;
    if (traceEntry) traceEntry.hw = (hw0 | (hw1 << 16)) >>> 0;
    this.instructions++;
    if (inIt && !this.condPassed(itCond)) {
      // Condition failed inside an IT block: instruction is a NOP, 1 cycle.
      this.cycles += 1;
      this.pc = pc0 + len;
      this.advanceIt();
      return;
    }
    // APSR updates are suppressed for non-final IT-block instructions.
    this.suppressFlags = inIt && (this.itState & 0xf) !== 0x8;
    let branched = false;
    const setPc = (target: number) => { this.pc = target >>> 0; branched = true; };
    if (is32) this.exec32(pc0, hw0, hw1, setPc);
    else this.exec16(pc0, hw0, setPc);
    if (!branched) this.pc = pc0 + len;
    // Advance IT state after any in-block instruction except IT itself.
    if (inIt && !(hw0 >= 0xbf00 && hw0 < 0xc000 && (hw0 & 0xff) !== 0)) this.advanceIt();
    else if (!inIt && hw0 >= 0xbf00 && hw0 < 0xc000 && (hw0 & 0xff) !== 0) { /* IT just set state */ }
  }
  private advanceIt(): void {
    const f = ((this.itState & 0x1f) << 1) & 0x1f;
    this.itState = (this.itState & 0xe0) | f;
  }

  private exec16(pc0: number, hw: number, setPc: (t: number) => void): void {
    const top = hw >> 8;
    // Shift / add / sub (0x00-0x1F)
    if (top < 0x20) {
      const op = (hw >> 11) & 0x3;
      const rm = (hw >> 6) & 0x7, rd = hw & 0x7;
      if (op === 3) {
        const sub = (hw >> 9) & 0x3; const rn = (hw >> 3) & 0x7;
        if (sub === 0) { const res = this.addFlags(this.r[rn], this.r[rm], 0); this.r[rd] = res; }
        else if (sub === 1) { const res = this.subFlags(this.r[rn], this.r[rm], 1); this.r[rd] = res; }
        else if (sub === 2) { const imm = (hw >> 6) & 0x7; const res = this.addFlags(this.r[rn], imm, 0); this.r[rd] = res; }
        else { const imm = (hw >> 6) & 0x7; const res = this.subFlags(this.r[rn], imm, 1); this.r[rd] = res; }
      } else {
        // Shift form: Rm is bits [5:3] (the rm above is the add/sub-form field at [8:6]).
        const rmShift = (hw >> 3) & 0x7;
        let imm = (hw >> 6) & 0x1f;
        if (op !== 0 && imm === 0) imm = 32;
        const [res, carry] = this.shiftC(this.r[rmShift], op, imm);
        this.r[rd] = res; this.logicFlags(res, carry);
      }
      this.cycles += 1; return;
    }
    // DP immediate (0x20-0x3F)
    if (top < 0x40) {
      const op = (hw >> 11) & 0x3, rd = (hw >> 8) & 0x7, imm = hw & 0xff;
      if (op === 0) { this.r[rd] = imm; this.setNZ(imm); }
      else if (op === 1) { this.subFlags(this.r[rd], imm, 1); }
      else if (op === 2) { this.r[rd] = this.addFlags(this.r[rd], imm, 0); }
      else { this.r[rd] = this.subFlags(this.r[rd], imm, 1); }
      this.cycles += 1; return;
    }
    // DP register ops (0x40-0x43)
    if (top < 0x44) {
      const op = (hw >> 6) & 0xf, rm = (hw >> 3) & 0x7, rd = hw & 0x7;
      const a = this.r[rd], b = this.r[rm];
      switch (op) {
        case 0x0: { const res = (a & b) >>> 0; this.r[rd] = res; this.logicFlags(res, this.c); break; }
        case 0x1: { const res = (a ^ b) >>> 0; this.r[rd] = res; this.logicFlags(res, this.c); break; }
        case 0x2: { const [res, cy] = this.shiftC(a, 0, b & 0xff); this.r[rd] = res; this.logicFlags(res, cy); break; }
        case 0x3: { const [res, cy] = this.shiftC(a, 1, b & 0xff); this.r[rd] = res; this.logicFlags(res, cy); break; }
        case 0x4: { const [res, cy] = this.shiftC(a, 2, b & 0xff); this.r[rd] = res; this.logicFlags(res, cy); break; }
        case 0x5: { this.r[rd] = this.addFlags(a, b, this.c ? 1 : 0); break; }
        case 0x6: { this.r[rd] = this.subFlags(a, b, this.c ? 1 : 0); break; }
        case 0x7: { const [res, cy] = this.shiftC(a, 3, b & 0xff); this.r[rd] = res; this.logicFlags(res, cy); break; }
        case 0x8: { const res = (a & b) >>> 0; this.logicFlags(res, this.c); break; }
        case 0x9: { this.r[rd] = (0 - b) >>> 0; this.setNZ(this.r[rd]); break; }
        case 0xa: { this.subFlags(a, b, 1); break; }
        case 0xb: { this.addFlags(a, b, 0); break; }
        case 0xc: { const res = (a | b) >>> 0; this.r[rd] = res; this.logicFlags(res, this.c); break; }
        case 0xd: { const res = (a * b) >>> 0; this.r[rd] = res; this.setNZ(res); break; }
        case 0xe: { const res = (a & ~b) >>> 0; this.r[rd] = res; this.logicFlags(res, this.c); break; }
        case 0xf: { const res = (~b) >>> 0; this.r[rd] = res; this.logicFlags(res, this.c); break; }
      }
      this.cycles += 1; return;
    }
    // High-register ops + BX/BLX (0x44-0x47)
    if (top < 0x48) {
      const op = (hw >> 8) & 0x3;
      const rd = ((hw >> 4) & 0x8) | (hw & 0x7);
      const rm = (hw >> 3) & 0xf;
      if (op === 3) {
        const target = this.getReg(rm);
        if (hw & 0x80) this.lr = (pc0 + 2) | 1; // BLX
        this.cycles += 3;
        if ((target & 0xffffff00) === 0xffffff00 && (target & 1) === 0) { this.exceptionReturn(target); return; }
        if ((target & 1) === 0) { this.halted = "fault"; this.faultInfo = `BX/BLX to non-Thumb address 0x${target.toString(16)} at 0x${pc0.toString(16)}`; return; }
        setPc(target & ~1); return;
      }
      const b = this.getReg(rm);
      if (op === 0) { const res = (this.getReg(rd) + b) >>> 0; this.setRegBranch(rd, res, setPc); }
      else if (op === 1) { this.subFlags(this.getReg(rd), b, 1); }
      else { this.setRegBranch(rd, b, setPc); }
      this.cycles += 1; return;
    }
    // LDR literal (0x48-0x4F)
    if (top < 0x50) {
      const rd = (hw >> 8) & 0x7, imm = (hw & 0xff) * 4;
      const addr = ((pc0 + 4) & ~3) + imm;
      this.r[rd] = this.rd32(addr);
      this.cycles += 2; return;
    }
    // Load/store register offset (0x50-0x5F)
    if (top < 0x60) {
      const kind = (hw >> 9) & 0x7, ro = (hw >> 6) & 0x7, rn = (hw >> 3) & 0x7, rd = hw & 0x7;
      const addr = (this.r[rn] + this.r[ro]) >>> 0;
      this.lsCommon(kind, addr, rd, false);
      this.cycles += 2; return;
    }
    // Load/store immediate word/byte (0x60-0x7F)
    if (top < 0x80) {
      const isLoad = (hw >> 11) & 1, isByte = (hw >> 12) & 1;
      const imm5 = (hw >> 6) & 0x1f, rn = (hw >> 3) & 0x7, rd = hw & 0x7;
      const addr = (this.r[rn] + (isByte ? imm5 : imm5 * 4)) >>> 0;
      const kind = isLoad ? (isByte ? 6 : 4) : isByte ? 2 : 0;
      this.lsCommon(kind, addr, rd, false);
      this.cycles += 2; return;
    }
    // Halfword immediate (0x80-0x8F)
    if (top < 0x90) {
      const isLoad = (hw >> 11) & 1;
      const imm5 = (hw >> 6) & 0x1f, rn = (hw >> 3) & 0x7, rd = hw & 0x7;
      const addr = (this.r[rn] + imm5 * 2) >>> 0;
      this.lsCommon(isLoad ? 5 : 1, addr, rd, false);
      this.cycles += 2; return;
    }
    // SP-relative (0x90-0x9F)
    if (top < 0xa0) {
      const isLoad = (hw >> 11) & 1, rd = (hw >> 8) & 0x7, imm = (hw & 0xff) * 4;
      const addr = (this.sp + imm) >>> 0;
      this.lsCommon(isLoad ? 4 : 0, addr, rd, false);
      this.cycles += 2; return;
    }
    // ADR / ADD SP (0xA0-0xAF)
    if (top < 0xb0) {
      const rd = (hw >> 8) & 0x7, imm = (hw & 0xff) * 4;
      this.r[rd] = ((hw & 0x800) ? this.sp + imm : ((pc0 + 4) & ~3) + imm) >>> 0;
      this.cycles += 1; return;
    }
    // Misc (0xB0-0xBF)
    if (top < 0xc0) {
      if ((hw & 0xff80) === 0xb000 || (hw & 0xff80) === 0xb080) {
        const imm = (hw & 0x7f) * 4;
        this.sp = (this.sp + ((hw & 0x80) ? -imm : imm)) >>> 0;
        this.cycles += 1; return;
      }
      if ((hw & 0xff00) === 0xb200) { // extend (SXTH/SXTB/UXTH/UXTB by bits [7:6])
        const op = (hw >> 6) & 0x3, rm = (hw >> 3) & 0x7, rd = hw & 0x7, b = this.r[rm];
        const res = op === 0 ? ((b << 16) >> 16) >>> 0 : op === 1 ? ((b << 24) >> 24) >>> 0 : op === 2 ? b & 0xffff : b & 0xff;
        this.r[rd] = res; this.cycles += 1; return;
      }
      if ((hw & 0xff00) === 0xba00) { // REV family
        const op = (hw >> 6) & 0x3, rm = (hw >> 3) & 0x7, rd = hw & 0x7, b = this.r[rm];
        let res: number;
        if (op === 0) res = (((b & 0xff) << 24) | ((b & 0xff00) << 8) | ((b >> 8) & 0xff00) | (b >>> 24)) >>> 0;
        else if (op === 1) res = (((b & 0xff) << 8) | ((b & 0xff00) << 16) | ((b >> 8) & 0xff) | ((b >> 16) & 0xff00)) >>> 0;
        else res = (((b & 0xff) << 24) | (b & 0x8000 ? 0x00ffff00 : 0) | ((b >> 8) & 0xff)) >>> 0; // REVSH (approx: byte swap low half + sign extend)
        if (op === 2) res = (((((b & 0xff) << 8) | ((b >> 8) & 0xff)) << 16) >> 16) >>> 0;
        this.r[rd] = res; this.cycles += 1; return;
      }
      if ((hw & 0xfe00) === 0xb400) { // PUSH
        const list = hw & 0xff, withLr = (hw >> 8) & 1;
        const count = popcount(list) + withLr;
        let sp = (this.sp - count * 4) >>> 0; const start = sp;
        for (let i = 0; i < 8; i++) if (list & (1 << i)) { this.wr32(sp, this.r[i]); sp += 4; }
        if (withLr) this.wr32(sp, this.lr);
        this.sp = start;
        this.cycles += 1 + count; return;
      }
      if ((hw & 0xfe00) === 0xbc00) { // POP
        const list = hw & 0xff, withPc = (hw >> 8) & 1;
        const count = popcount(list) + withPc;
        let sp = this.sp;
        for (let i = 0; i < 8; i++) if (list & (1 << i)) { this.r[i] = this.rd32(sp); sp += 4; }
        let target: number | null = null;
        if (withPc) { target = this.rd32(sp); sp += 4; }
        this.sp = sp;
        this.cycles += 1 + count;
        if (target !== null) {
          if ((target & 0xffffff00) === 0xffffff00 && (target & 1) === 0) { this.exceptionReturn(target); return; }
          this.cycles += 2; setPc(target & ~1);
        }
        return;
      }
      if ((hw & 0xff00) === 0xbe00) { // BKPT
        this.halted = "breakpoint"; this.faultInfo = `BKPT #${hw & 0xff} at 0x${pc0.toString(16)}`;
        this.cycles += 1; return;
      }
      if ((hw & 0xf500) === 0xb100) { // CBZ/CBNZ
        const isNz = (hw >> 11) & 1, rn = hw & 0x7;
        const imm = (((hw >> 9) & 1) << 6) | (((hw >> 3) & 0x1f) << 1);
        const isZero = this.r[rn] === 0;
        if (isZero !== (isNz === 1)) { this.cycles += 3; setPc(pc0 + 4 + imm); }
        else this.cycles += 1;
        return;
      }
      if ((hw & 0xffe0) === 0xb660) { // CPS
        const disable = (hw >> 4) & 1;
        if (hw & 1) this.primask = disable;
        if (hw & 2) this.faultmask = disable;
        this.cycles += 1; return;
      }
      if (top === 0xbf) {
        const imm8 = hw & 0xff;
        if (imm8 === 0) { this.cycles += 1; return; } // NOP
        if ((imm8 & 0xf) === 0) {
          // Hint space: the hint selector is imm8[7:4] and
          // imm8[3:0] is zero (NOP=0x00 handled above, YIELD=0x10,
          // WFE=0x20, WFI=0x30, SEV=0x40). Only WFI has an effect
          // in this core; the rest are NOPs. (Task BR: the
          // previous decode took the selector from the LOW nibble
          // with firstcond==0, which ate every IT whose firstcond
          // is EQ and whose mask is 1..4 — ITT EQ (mask 4) and
          // the ITTT/ITTTT forms were silently dropped so their
          // blocks ran unconditionally, and ITTTE EQ (mask 3)
          // was misread as hint 3 and halted the core with a fake
          // "wfi". The NVDM directory corruption of Task BQ and
          // the fault handler's early park both traced to this.)
          this.cycles += 1;
          if (imm8 === 0x30) { // WFI
            this.halted = "wfi"; this.faultInfo = `WFI at 0x${pc0.toString(16)}`;
          }
          return;
        }
        // IT: imm8 = firstcond[3:0] : mask[3:0], mask != 0.
        this.itState = imm8;
        this.cycles += 1; return;
      }
      throw new UndefinedInstruction(pc0, hw, 0);
    }
    // LDM/STM (0xC0-0xCF)
    if (top < 0xd0) {
      const isLoad = (hw >> 11) & 1, rn = (hw >> 8) & 0x7, list = hw & 0xff;
      const count = popcount(list);
      let addr = this.r[rn];
      if (isLoad) {
        for (let i = 0; i < 8; i++) if (list & (1 << i)) { this.r[i] = this.rd32(addr); addr += 4; }
        if (!(list & (1 << rn))) this.r[rn] = addr >>> 0;
      } else {
        for (let i = 0; i < 8; i++) if (list & (1 << i)) { this.wr32(addr, this.r[i]); addr += 4; }
        this.r[rn] = addr >>> 0;
      }
      this.cycles += 1 + count; return;
    }
    // Conditional branch / SVC (0xD0-0xDF)
    if (top < 0xe0) {
      const cond = (hw >> 8) & 0xf;
      if (cond === 0xf) { // SVC
        this.cycles += 1;
        const imm = hw & 0xff;
        if (this.onSvc && this.onSvc(imm)) return;
        this.pc = pc0 + 2;
        this.enterException(11);
        return;
      }
      if (cond === 0xe) throw new UndefinedInstruction(pc0, hw, 0);
      let imm = (hw & 0xff) << 1; if (imm & 0x100) imm -= 0x200;
      if (this.condPassed(cond)) { this.cycles += 3; setPc(pc0 + 4 + imm); }
      else this.cycles += 1;
      return;
    }
    // Unconditional branch (0xE0-0xE7)
    if (top < 0xe8) {
      let imm = (hw & 0x7ff) << 1; if (imm & 0x800) imm -= 0x1000;
      this.cycles += 3; setPc(pc0 + 4 + imm); return;
    }
    throw new UndefinedInstruction(pc0, hw, 0);
  }

  private setRegBranch(rd: number, val: number, setPc: (t: number) => void): void {
    if (rd === 15) {
      if ((val & 0xffffff00) === 0xffffff00 && (val & 1) === 0) { this.exceptionReturn(val); return; }
      this.cycles += 2; setPc(val & ~1);
    } else this.setReg(rd, val);
  }

  /** Shared load/store kinds: 0 STR, 1 STRH, 2 STRB, 3 LDRSB, 4 LDR, 5 LDRH, 6 LDRB, 7 LDRSH. */
  private lsCommon(kind: number, addr: number, rd: number, isPcDestOk: boolean): void {
    void isPcDestOk;
    switch (kind) {
      case 0: this.wr32(addr, this.getReg(rd)); break;
      case 1: this.wr16(addr, this.getReg(rd)); break;
      case 2: this.wr8(addr, this.getReg(rd)); break;
      case 3: { const b = this.rd8(addr); this.r[rd] = ((b << 24) >> 24) >>> 0; break; }
      case 4: this.r[rd] = this.rd32(addr); break;
      case 5: this.r[rd] = this.rd16(addr); break;
      case 6: this.r[rd] = this.rd8(addr); break;
      case 7: { const h = this.rd16(addr); this.r[rd] = ((h << 16) >> 16) >>> 0; break; }
    }
  }

  // ---- 32-bit Thumb-2 -------------------------------------------------------
  // Decode tables fitted against assembler ground truth (see file header).
  private exec32(pc0: number, hw0: number, hw1: number, setPc: (t: number) => void): void {
    const w = ((hw0 << 16) | hw1) >>> 0;
    const rn = hw0 & 0xf, rd = (hw1 >> 8) & 0xf, rm = hw1 & 0xf;
    const sBit = (hw0 >> 4) & 1;

    // MOVW / MOVT. The hw1[15]=0 gate is load-bearing: MOVW/MOVT
    // hw1 carries imm3 at [14:12], so bit 15 is a template 0, while
    // every B.W/BL encoding in the 0xF000 group has hw1[15]=1.
    // Without the gate this block — dispatched first — ate branch
    // encodings whose imm10 happens to match the MOV patterns
    // (hw0[7:4] = 0100/1100 with hw0[9:8] = 10): the formatter's
    // `bl memchr` at flash 0x083082C6 (F6C2 FF6B) executed as a
    // MOVT to r15 whose write stepInner then discarded, so the
    // call silently never happened and the caller looped on the
    // "found" pointer it had passed in (Task BP; the post-wall
    // survey's 5 MB format walk). Assembler ground truth: movw
    // F241 2534 / movt F2C1 2534 (hw1[15]=0) vs bl F000 F804 /
    // b.w F000 B802 / beq.w F000 8000 (hw1[15]=1).
    if (((hw0 & 0xfbf0) === 0xf240 || (hw0 & 0xfbf0) === 0xf2c0) && (hw1 & 0x8000) === 0) {
      // imm16 = imm4:i:imm3:imm8 with i at hw0[10] (assembler ground
      // truth: movw r0,#0x800 = F640 0000; movt r0,#0xABCD = F6CA
      // 30CD). This block previously read i from hw1[15] — a template
      // 0 — so every MOVW/MOVT whose immediate has bit 11 set decoded
      // with that bit cleared (Task BP; the DP-immediate block below
      // already reads i from hw0[10]).
      const imm16 = (((hw0 & 0xf) << 12) | (((hw0 >> 10) & 1) << 11) | (((hw1 >> 12) & 7) << 8) | (hw1 & 0xff)) >>> 0;
      if ((hw0 & 0xfbf0) === 0xf240) this.setReg(rd, imm16);
      else this.setReg(rd, ((this.getReg(rd) & 0xffff) | (imm16 << 16)) >>> 0);
      this.cycles += 1; return;
    }

    // LDM/STM wide, LDRD/STRD, LDREX/STREX, TBB/TBH  (hw0 in 0xE800..0xE8FF / 0xE900..)
    if ((hw0 & 0xfe00) === 0xe800) {
      const P = (hw0 >> 8) & 1, U = (hw0 >> 7) & 1, W = (hw0 >> 5) & 1, L = (hw0 >> 4) & 1;
      if (((hw0 >> 6) & 1) === 0) {
        // LDM/STM
        const list = hw1;
        const count = popcount(list);
        const total = count * 4;
        let addr: number;
        const mode = (P << 1) | U; // 0 DA, 1 IA, 2 DB, 3 IB
        const base = this.getReg(rn);
        if (mode === 1) addr = base; else if (mode === 2) addr = base - total; else if (mode === 0) addr = base - total + 4; else addr = base + 4;
        addr = addr >>> 0;
        this.checkMultiAligned(addr);
        let a = addr; let loadedPc: number | null = null;
        if (L) {
          for (let i = 0; i < 16; i++) if (list & (1 << i)) { const val = this.rd32(a); a += 4; if (i === 15) loadedPc = val; else this.setReg(i, val); }
          if (W && !(list & (1 << rn))) this.setReg(rn, (mode === 1 || mode === 3) ? (base + total) >>> 0 : (base - total) >>> 0);
        } else {
          for (let i = 0; i < 16; i++) if (list & (1 << i)) { this.wr32(a, this.getReg(i)); a += 4; }
          if (W) this.setReg(rn, (mode === 1 || mode === 3) ? (base + total) >>> 0 : (base - total) >>> 0);
        }
        this.cycles += 1 + count;
        if (loadedPc !== null) {
          if ((loadedPc & 0xffffff00) === 0xffffff00 && (loadedPc & 1) === 0) { this.exceptionReturn(loadedPc); return; }
          this.cycles += 2; setPc(loadedPc & ~1);
        }
        return;
      }
      // bit6 = 1: dual / exclusive / table branch
      if ((hw0 & 0xfff0) === 0xe8d0 && (hw1 & 0xffe0) === 0xf000) {
        // TBB (hw1 bit4=0) / TBH (bit4=1). hw1 is 1111 0000 000x Rm: the
        // compare value is 0xF000, not 0 — with ===0 no TBB/TBH ever
        // matched and execution fell into the LDRD/STRD decode below
        // (e.g. TBB at RAM 0x04001CFA / flash 0x08344522 raised a spurious
        // "unaligned multi-word access" UsageFault in the boot path).
        const isHalf = (hw1 >> 4) & 1;
        const idx = this.getReg(rm);
        const tableBase = (rn === 15) ? (pc0 + 4) >>> 0 : this.getReg(rn);
        const off = isHalf ? this.rd16((tableBase + idx * 2) >>> 0) : this.rd8((tableBase + idx) >>> 0);
        this.cycles += 3;
        setPc((pc0 + 4 + off * 2) >>> 0);
        return;
      }
      if ((hw0 & 0xfff0) === 0xe850) { // LDREX (word)
        const rt = (hw1 >> 12) & 0xf, imm = (hw1 & 0xff) * 4;
        const addr = (this.getReg(rn) + imm) >>> 0;
        this.setReg(rt, this.rd32(addr));
        this.exclusiveAddr = addr;
        this.cycles += 2; return;
      }
      if ((hw0 & 0xfff0) === 0xe840) { // STREX (word)
        const rt = (hw1 >> 12) & 0xf, rdStatus = (hw1 >> 8) & 0xf, imm = (hw1 & 0xff) * 4;
        const addr = (this.getReg(rn) + imm) >>> 0;
        if (this.exclusiveAddr === addr) { this.wr32(addr, this.getReg(rt)); this.setReg(rdStatus, 0); }
        else this.setReg(rdStatus, 1);
        this.exclusiveAddr = -1;
        this.cycles += 2; return;
      }
      // LDRD / STRD
      const rt = (hw1 >> 12) & 0xf, rt2 = (hw1 >> 8) & 0xf, imm = (hw1 & 0xff) * 4;
      let addr = this.getReg(rn);
      if (P) addr = (addr + (U ? imm : -imm)) >>> 0;
      this.checkMultiAligned(addr);
      if (L) { this.setReg(rt, this.rd32(addr)); this.setReg(rt2, this.rd32((addr + 4) >>> 0)); }
      else { this.wr32(addr, this.getReg(rt)); this.wr32((addr + 4) >>> 0, this.getReg(rt2)); }
      if (W) this.setReg(rn, (this.getReg(rn) + (U ? imm : -imm)) >>> 0);
      else if (!P) { /* post-indexed */ this.setReg(rn, (this.getReg(rn) + (U ? imm : -imm)) >>> 0); }
      this.cycles += 3; return;
    }

    // VFP (load/store 0xEDxx, data-processing 0xEExx, two-reg moves 0xEC4x/0xEC5x).
    // Mask is 0xFC00: the previous 0xFE00 mask excluded the whole 0xEExx
    // data-processing page (VMOV/VMUL/VDIV/VCVT/VCMP/VMRS), so every such
    // instruction threw UndefinedInstruction — first hit by the RAM float
    // delay helper at 0x040009FC (`vmov s16, r0`, EE08 0A10) (Task AH3).
    if ((hw0 & 0xfc00) === 0xec00) {
      this.execVfp(pc0, hw0, hw1, setPc); return;
    }

    // Saturating shifts (SSAT/USAT), bitfield (SBFX/BFI/UBFX) (hw0 in 0xF300..0xF3FF)
    // This group must be dispatched BEFORE the branch/DP-immediate
    // block below: that block's hw0 mask (0xF000..0xF7FF) also matches
    // 0xF3xx, so every BFI/SBFX/UBFX/SSAT/USAT with hw1[15]=0 was
    // misdecoded as a DP-immediate op (e.g. BFI F368 6318 executed
    // as SBC, scrambling the clock-config register writes at RAM
    // 0x040011D6..0x040011F2 and wedging the boot in the lock-wait
    // poll at 0xA2020404 — Task AH3). The 0xF3xx encodings that are
    // NOT bitfield ops (MRS 0xF3EF, MSR 0xF38x, barriers/hints
    // 0xF3AF/0xF3BF) stay with the branch block, which handles them.
    // The hw1[15]=0 gate is the same MOVW/MOVT collision class
    // (Task BP): every encoding in this group carries its shift
    // imm3 at hw1[14:12], so bit 15 is a template 0, and a B.W/BL
    // with hw0 in 0xF3xx (hw1[15]=1) must fall through to the
    // branch block instead of being read as a bitfield op. The
    // excluded MRS/MSR/barrier encodings fall through either way.
    if ((hw0 & 0xff00) === 0xf300 && (hw1 & 0x8000) === 0 && hw0 !== 0xf3ef && (hw0 & 0xfff0) !== 0xf380 && hw0 !== 0xf3bf && hw0 !== 0xf3af) {
      // Discriminator is hw0[7:4] (assembler ground truth): SSAT =
      // 0x0|shiftType, USAT = 0x8|shiftType, SBFX = 0x4, BFI/BFC =
      // 0x6, UBFX = 0xC. The previous (hw0>>6)&3 grouping conflated
      // SBFX and BFI (both read as group 1), so BFI executed as SBFX.
      const sub4 = (hw0 >> 4) & 0xf;
      const shiftAmt = (((hw1 >> 12) & 7) << 2) | ((hw1 >> 6) & 3);
      if ((sub4 & 0xc) === 0x0 || (sub4 & 0xc) === 0x8) { // SSAT / USAT
        const isUsat = (sub4 & 0x8) !== 0;
        const shiftType = sub4 & 0x3;
        const satN = hw1 & 0x1f;
        const [shifted] = this.shiftC(this.getReg(rn), shiftType, shiftAmt);
        let res: number;
        if (isUsat) {
          const max = satN >= 32 ? 0xffffffff : ((1 << satN) - 1); // field stores width for USAT per assembler ground truth
          const sv = shifted | 0;
          if (sv < 0) { res = 0; this.q = true; } else if ((sv >>> 0) > max) { res = max; this.q = true; } else res = sv >>> 0;
        } else {
          const width = satN + 1;
          const max = (1 << (width - 1)) - 1, min = -(1 << (width - 1));
          const sv = shifted | 0;
          if (sv > max) { res = max >>> 0; this.q = true; } else if (sv < min) { res = min >>> 0; this.q = true; } else res = sv >>> 0;
        }
        this.setReg(rd, res); this.cycles += 1; return;
      }
      const lsb = shiftAmt;
      if (sub4 === 0x4) { // SBFX
        const width = (hw1 & 0x1f) + 1;
        const field = (this.getReg(rn) >>> lsb) & ((1 << width) - 1);
        const res = ((field << (32 - width)) >> (32 - width)) >>> 0;
        this.setReg(rd, res); this.cycles += 1; return;
      }
      if (sub4 === 0xc) { // UBFX
        const width = (hw1 & 0x1f) + 1;
        const res = (this.getReg(rn) >>> lsb) & ((1 << width) - 1);
        this.setReg(rd, res >>> 0); this.cycles += 1; return;
      }
      if (sub4 !== 0x6) throw new UndefinedInstruction(pc0, hw0, hw1);
      // BFI / BFC
      const msb = hw1 & 0x1f;
      const width = msb - lsb + 1;
      const mask = ((1 << width) - 1) << lsb;
      let res = this.getReg(rd) & ~mask;
      if (rn !== 15) res |= (this.getReg(rn) << lsb) & mask;
      this.setReg(rd, res >>> 0); this.cycles += 1; return;
    }

    // Branches, MSR/MRS, barriers, DP-immediate (hw0 in 0xF000..0xF7FF)
    if ((hw0 & 0xf800) === 0xf000) {
      // MRS
      if (hw0 === 0xf3ef) {
        const sysm = hw1 & 0xff;
        this.setReg(rd, this.readSysReg(sysm));
        this.cycles += 1; return;
      }
      // MSR
      if ((hw0 & 0xfff0) === 0xf380) {
        const sysm = hw1 & 0xff;
        this.writeSysReg(sysm, this.getReg(rn), (hw1 >> 8) & 0xf);
        this.cycles += 1; return;
      }
      // Barriers / hints (DSB/DMB/ISB/NOP.W)
      if (hw0 === 0xf3bf || hw0 === 0xf3af) { this.cycles += 1; return; }
      if ((hw1 & 0x8000) !== 0) {
        // B.W / BL discrimination history: discriminating on hw0[9:6]
        // misdecodes every T4 whose imm10[9:6] < 0xE as a conditional T3 —
        // e.g. the memset tail-branch at 0x081DF5AA (F087 B809) landed in a
        // literal pool at 0x081E65C0 and called strlen(NULL), which was the
        // stock boot's "peripheral wall" (read of unmapped 0x00800000).
        // Discriminate on hw1[15:14] + hw1[12] (ARM ARM): BL = 11x1,
        // B.W T4 = 10x1, B.W T3 = 10x0, where x = the J1/J2 bits.
        // Discriminating on hw1[15:12] instead only recognises the
        // (J1,J2) = (1,1)/(0,0) encodings: a T3 with J1=J2=0
        // (hw1[15:12] = 0x8, e.g. F000 80E5 at flash 0x081CE0F2) threw
        // UndefinedInstruction, and a T4 with J1=J2=0 (hw1[15:12] =
        // 0xA) was misdecoded as a conditional T3 (Task AH3).
        const hw1Kind = ((hw1 >> 13) & 0x6) | ((hw1 >> 12) & 0x1); // [15:14]<<1 | [12]
        if (hw1Kind === 0x7 || hw1Kind === 0x5 || hw1Kind === 0x4) {
          const sBitSign = (hw0 >> 10) & 1;
          const j1 = (hw1 >> 13) & 1, j2 = (hw1 >> 11) & 1, imm11 = hw1 & 0x7ff;
          const i1 = (j1 ^ sBitSign ^ 1) & 1, i2 = (j2 ^ sBitSign ^ 1) & 1;
          if (hw1Kind === 0x7) {
            // BL: offset = S:I1:I2:imm10:imm11:0 (25-bit signed)
            const imm10 = hw0 & 0x3ff;
            let off = (sBitSign << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1);
            if (off & (1 << 24)) off -= (1 << 25);
            this.lr = (pc0 + 4) | 1;
            this.cycles += 3; setPc(pc0 + 4 + off); return;
          }
          if (hw1Kind === 0x4) {
            // B.W T3 (conditional): offset = S:J1:J2:imm6:imm11:0 (21-bit
            // signed) — in T3 the hw1[13]/hw1[11] bits enter the offset
            // DIRECTLY (they are not inverted through S as in BL/T4).
            // Verified empirically against GNU as/objdump (the reference
            // decoder for this toolchain family): F000 A8E5 encodes
            // +0xC01CA (J bits set), F000 80E5 encodes +0x1CA (J bits
            // clear), F43F 871A encodes -0xC01CC (S set, J bits clear).
            // Applying the BL/T4 NOT(J^S) rule here sent F000 80E5 at
            // flash 0x081CE0F2 to 0x0824E2C0 instead of 0x081CE2C0.
            const cond = (hw0 >> 6) & 0xf;
            if (cond >= 0xe) throw new UndefinedInstruction(pc0, hw0, hw1);
            const imm6 = hw0 & 0x3f;
            let off = (sBitSign << 20) | (j1 << 19) | (j2 << 18) | (imm6 << 12) | (imm11 << 1);
            if (off & (1 << 20)) off -= (1 << 21);
            if (this.condPassed(cond)) { this.cycles += 3; setPc(pc0 + 4 + off); }
            else this.cycles += 1;
            return;
          }
          // B.W T4 (unconditional): imm10 layout, same as BL but no link.
          const imm10 = hw0 & 0x3ff;
          let off = (sBitSign << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1);
          if (off & (1 << 24)) off -= (1 << 25);
          this.cycles += 3; setPc(pc0 + 4 + off); return;
        }
        // hw1[15]=1 with any other hw1[15:12] in this hw0 group is not a
        // branch encoding this core implements — fail faithfully rather
        // than falling into the DP-immediate decode below.
        throw new UndefinedInstruction(pc0, hw0, hw1);
      }
      // DP immediate
      const op = (hw0 >> 5) & 0xf;
      const imm12 = (((hw0 >> 10) & 1) << 11) | (((hw1 >> 12) & 7) << 8) | (hw1 & 0xff);
      const [immVal, immCarry] = this.thumbExpandImm(imm12);
      const a = rn === 15 ? 0 : this.getReg(rn);
      this.dpLogic(op, a, immVal, immCarry, rd, sBit === 1, setPc);
      return;
    }

    // DP register (hw0 in 0xEA00..0xEBFF)
    if ((hw0 & 0xfe00) === 0xea00) {
      const op = (hw0 >> 5) & 0xf;
      if (op === 6) { // PKHBT/PKHTB
        const isTb = (hw1 >> 5) & 1;
        const shiftAmt = (((hw1 >> 12) & 7) << 2) | ((hw1 >> 6) & 3);
        const a = this.getReg(rn), b = this.getReg(rm);
        let res: number;
        if (!isTb) { const [sh] = this.shiftC(b, 0, shiftAmt); res = ((a & 0xffff) | (sh & 0xffff0000)) >>> 0; }
        else { const [sh] = this.shiftC(b, 2, shiftAmt === 0 ? 32 : shiftAmt); res = ((sh & 0xffff) | (a & 0xffff0000)) >>> 0; }
        this.setReg(rd, res); this.cycles += 1; return;
      }
      const shiftType = (hw1 >> 4) & 0x3;
      const shiftAmt = (((hw1 >> 12) & 7) << 2) | ((hw1 >> 6) & 3);
      const bRaw = this.getReg(rm);
      let b: number, carry: boolean;
      if (shiftAmt === 0 && shiftType !== 3) { b = bRaw; carry = this.c; }
      else [b, carry] = this.shiftC(bRaw, shiftType, shiftType === 1 || shiftType === 2 ? (shiftAmt === 0 ? 32 : shiftAmt) : shiftAmt);
      const a = rn === 15 ? 0 : this.getReg(rn);
      this.dpLogic(op, a, b, carry, rd, sBit === 1, setPc);
      return;
    }

    // Shifts by register, SEL, extends, REV, saturating add/sub (hw0 in 0xFA00..0xFAFF)
    if ((hw0 & 0xff00) === 0xfa00) {
      const sub = (hw0 >> 4) & 0xf;
      if ((hw1 & 0xf000) === 0xf000) {
        // Shift-by-register requires a real Rn; the sign/zero extends
        // share sub values 0/4 (SXTH/ASR, SXTB/LSR-slot) but encode
        // Rn = 1111. Without the Rn discrimination, `sxth.w ip, r4`
        // (FA0F FC84) executed as `lsl.w ip, pc, r4` and left ip holding
        // the instruction's own address — the next table load through
        // [r5, ip, lsl #2] then read unmapped 0xC27FACA8 (Task AH3).
        if (rn !== 15 && (sub === 0x0 || sub === 0x2 || sub === 0x4 || sub === 0x6)) { // LSL/LSR/ASR/ROR by register
          const type = sub === 0 ? 0 : sub === 2 ? 1 : sub === 4 ? 2 : 3;
          const [res, carry] = this.shiftC(this.getReg(rn), type, this.getReg(rm) & 0xff);
          this.setReg(rd, res); if (sBit) this.logicFlags(res, carry);
          this.cycles += 1; return;
        }
        if ((hw1 & 0x80) === 0 && (sub === 0x8 || sub === 0x9 || sub === 0xa || sub === 0xc || sub === 0xd || sub === 0xe)) {
          // Parallel addition/subtraction (assembler ground
          // truth): row hw0[7:4] selects 8=ADD8, 9=ADD16, A=ASX,
          // C=SUB8, D=SUB16, E=SAX; hw1[6:4] selects 0=S, 1=SQ,
          // 2=SH, 4=U, 5=UQ, 6=UH. hw1[7]=0 is the discriminator
          // against this page's other occupants of the same rows
          // — QADD-32 (row 8), REV family (row 9), SEL (row A),
          // CLZ (row B) all carry hw1[7:4] in 8..B. Before this
          // branch existed, ADD8/SUB8 encodings fell into the
          // QADD branch's else (UADD8 FA85 F547 ran as QDSUB, so
          // memchr's word-at-a-time path "found" its byte four
          // lanes early — Task BP), ADD16 ran as REVSH, and ASX
          // ran as SEL. Plain and halving forms set APSR.GE per
          // lane (signed: unhalved result >= 0; unsigned add:
          // carry out; unsigned sub: no borrow); saturating
          // forms leave GE unchanged and set Q on any clamped
          // lane. ASX: low = Rn.lo - Rm.hi, high = Rn.hi + Rm.lo;
          // SAX swaps the two operations.
          const mod = (hw1 >> 4) & 0x7;
          if (mod === 3 || mod === 7) throw new UndefinedInstruction(pc0, hw0, hw1);
          const unsignedOp = (mod & 4) !== 0, variant = mod & 3; // 0 plain, 1 saturating, 2 halving
          const a = this.getReg(rn), b = this.getReg(rm);
          type Lane = { av: number; bv: number; width: number; subOp: boolean; gePos: number[] };
          const byteOf = (v: number, i: number) => (v >>> (i * 8)) & 0xff;
          const halfOf = (v: number, i: number) => (v >>> (i * 16)) & 0xffff;
          const lanes: Lane[] = [];
          if (sub === 0x8 || sub === 0xc) {
            for (let i = 0; i < 4; i++) lanes.push({ av: byteOf(a, i), bv: byteOf(b, i), width: 8, subOp: sub === 0xc, gePos: [i] });
          } else if (sub === 0x9 || sub === 0xd) {
            for (let i = 0; i < 2; i++) lanes.push({ av: halfOf(a, i), bv: halfOf(b, i), width: 16, subOp: sub === 0xd, gePos: [2 * i, 2 * i + 1] });
          } else if (sub === 0xa) { // ASX
            lanes.push({ av: halfOf(a, 0), bv: halfOf(b, 1), width: 16, subOp: true, gePos: [0, 1] });
            lanes.push({ av: halfOf(a, 1), bv: halfOf(b, 0), width: 16, subOp: false, gePos: [2, 3] });
          } else { // SAX
            lanes.push({ av: halfOf(a, 0), bv: halfOf(b, 1), width: 16, subOp: false, gePos: [0, 1] });
            lanes.push({ av: halfOf(a, 1), bv: halfOf(b, 0), width: 16, subOp: true, gePos: [2, 3] });
          }
          let res = 0, geMask = 0, anySat = false;
          for (const ln of lanes) {
            const mask = ln.width === 8 ? 0xff : 0xffff, signBit = ln.width === 8 ? 0x80 : 0x8000;
            const sext = (v: number) => ((v & signBit) !== 0 ? v - (mask + 1) : v);
            let laneRes: number, laneGe = 0;
            if (unsignedOp) {
              const full = ln.subOp ? ln.av - ln.bv : ln.av + ln.bv;
              laneGe = ln.subOp ? (ln.av >= ln.bv ? 1 : 0) : (full > mask ? 1 : 0);
              if (variant === 1) {
                let v = full;
                if (v < 0) { v = 0; anySat = true; } else if (v > mask) { v = mask; anySat = true; }
                laneRes = v;
              } else if (variant === 2) {
                laneRes = ln.subOp ? ((full & ((mask << 1) | 1)) >>> 1) : ((ln.av + ln.bv) >>> 1);
              } else laneRes = full & mask;
            } else {
              const full = ln.subOp ? sext(ln.av) - sext(ln.bv) : sext(ln.av) + sext(ln.bv);
              laneGe = full >= 0 ? 1 : 0;
              if (variant === 1) {
                const max = signBit - 1, min = -signBit;
                let v = full;
                if (v > max) { v = max; anySat = true; } else if (v < min) { v = min; anySat = true; }
                laneRes = v & mask;
              } else if (variant === 2) {
                laneRes = (full >> 1) & mask;
              } else laneRes = full & mask;
            }
            res |= (laneRes & mask) << (ln.gePos[0] * 8);
            if (variant !== 1 && laneGe) for (const p of ln.gePos) geMask |= 1 << p;
          }
          if (variant === 1) { if (anySat) this.q = true; }
          else this.ge = geMask;
          this.setReg(rd, res >>> 0); this.cycles += 1; return;
        }
        if (sub === 0x8) { // QADD/QDADD/QSUB/QDSUB by hw1[7:4] = 8/9/A/B (assembler ground truth;
          // the previous map had 9 and A swapped — QDADD ran as QSUB and vice versa).
          // Field order is the reverse of this page's other rows: the
          // syntax's first operand sits in hw1[3:0] and the second in
          // hw0[3:0] (assembler: qsub r0,r1,r2 = FA82 F0A1; Unicorn:
          // r1=10, r2=3 -> 7, and QDADD doubles the second operand:
          // r1=1, r2=2 -> 5). a = first operand, b = second.
          const qop = (hw1 >> 4) & 0xf, a = this.getReg(rm), b = this.getReg(rn);
          let res: number;
          if (qop === 8) res = satAdd(a, b, 32, this);
          else if (qop === 9) res = satAdd(a, satAdd(b, b, 32, this), 32, this);
          else if (qop === 0xa) res = satSub(a, b, 32, this);
          else if (qop === 0xb) res = satSub(a, satAdd(b, b, 32, this), 32, this);
          else throw new UndefinedInstruction(pc0, hw0, hw1);
          this.setReg(rd, res); this.cycles += 1; return;
        }
        if (sub === 0x9) { // REV/REV16/RBIT/REVSH by hw1[7:4] = 8/9/A/B
          const sop = (hw1 >> 4) & 0xf, b = this.getReg(rm);
          let res: number;
          if (sop === 8) res = byteReverse(b);
          else if (sop === 9) res = (((b & 0xff) << 8) | ((b & 0xff00) << 16) | ((b >> 8) & 0xff) | ((b >> 16) & 0xff00)) >>> 0;
          else if (sop === 0xa) { res = 0; for (let i = 0; i < 32; i++) if (b & (1 << i)) res |= 1 << (31 - i); res >>>= 0; }
          else if (sop === 0xb) { const lh = (((b & 0xff) << 8) | ((b >> 8) & 0xff)) >>> 0; res = ((lh << 16) >> 16) >>> 0; }
          else throw new UndefinedInstruction(pc0, hw0, hw1);
          this.setReg(rd, res); this.cycles += 1; return;
        }
        if (sub === 0xb && ((hw1 >> 4) & 0xf) === 0x8) { // CLZ (hw1[7:4]=1000; other row-B encodings are unallocated)
          this.setReg(rd, Math.clz32(this.getReg(rm))); this.cycles += 1; return;
        }
        if (sub === 0xa && ((hw1 >> 4) & 0xf) === 0x8) { // SEL (hw1[7:4]=1000; row A with hw1[7]=0 is ASX, handled above)
          let res = 0;
          const a = this.getReg(rn), b = this.getReg(rm);
          for (let i = 0; i < 4; i++) {
            const geBit = (this.ge >> i) & 1;
            res |= ((geBit ? (a >>> (i * 8)) : (b >>> (i * 8))) & 0xff) << (i * 8);
          }
          this.setReg(rd, res >>> 0); this.cycles += 1; return;
        }
        // extends with rotation, Rn = 1111 (assembler ground truth):
        // SXTH sub=0, UXTH sub=1, SXTB sub=4, UXTB sub=5.
        if (rn === 15 && (sub === 1 || sub === 4 || sub === 5 || sub === 0)) {
          const rot = (((hw1 >> 4) & 0x3) * 8);
          const [, ] = [0];
          const bRaw = this.getReg(rm);
          const b = rot ? ((bRaw >>> rot) | (bRaw << (32 - rot))) >>> 0 : bRaw;
          let res: number;
          if (sub === 5) res = b & 0xff;
          else if (sub === 4) res = ((b << 24) >> 24) >>> 0;
          else if (sub === 1) res = b & 0xffff;
          else res = ((b << 16) >> 16) >>> 0; // SXTH (sub==0 not probed; harmless default)
          this.setReg(rd, res); this.cycles += 1; return;
        }
        throw new UndefinedInstruction(pc0, hw0, hw1);
      }
      throw new UndefinedInstruction(pc0, hw0, hw1);
    }

    // Multiply / DSP group (hw0 in 0xFB00..0xFBFF)
    if ((hw0 & 0xff00) === 0xfb00) {
      const sub = (hw0 >> 4) & 0xf;
      const a = this.getReg(rn), b = this.getReg(rm);
      const ra = (hw1 >> 12) & 0xf;
      if (sub === 0x0) { // MUL / MLA / MLS
        const prod = Math.imul(a, b) >>> 0;
        if (ra === 15) { this.setReg(rd, prod); if (sBit) this.setNZ(prod); }
        else if ((hw1 & 0x10) === 0) this.setReg(rd, (this.getReg(ra) + prod) >>> 0);
        else this.setReg(rd, (this.getReg(ra) - prod) >>> 0);
        this.cycles += 1; return;
      }
      if (sub === 0x2 || sub === 0x4) { // SMLAD / SMLSD (+X by hw1 bit5)
        const swap = (hw1 >> 5) & 1;
        const bLo = (b << 16) >> 16, bHi = (b >> 16);
        const aLo = (a << 16) >> 16, aHi = (a >> 16);
        const p1 = Math.imul(aLo, swap ? bHi : bLo);
        const p2 = Math.imul(aHi, swap ? bLo : bHi);
        const sum = sub === 0x2 ? p1 + p2 : p1 - p2;
        const res = ra === 15 ? sum : (this.getReg(ra) | 0) + sum;
        if (res > 0x7fffffff || res < -0x80000000) this.q = true;
        this.setReg(rd, res >>> 0);
        this.cycles += 1; return;
      }
      if (sub === 0x1 || sub === 0x3) { // SMULxy / SMLAxy / SMULWy / SMLAWy
        const rmHalf = (hw1 >> 4) & 1; // fitted: bit4 = Rm half (B=0,T=1)
        const rnHalf = (hw1 >> 5) & 1;
        let prod: number;
        if (sub === 0x3) { // word x half
          const half = rmHalf ? (b >> 16) : ((b << 16) >> 16);
          prod = Math.imul(a | 0, half);
        } else {
          const av = rnHalf ? (a >> 16) : ((a << 16) >> 16);
          const bv = rmHalf ? (b >> 16) : ((b << 16) >> 16);
          prod = Math.imul(av, bv);
        }
        if (ra === 15) this.setReg(rd, prod >>> 0);
        else {
          const res = (this.getReg(ra) | 0) + prod;
          if (res > 0x7fffffff || res < -0x80000000) this.q = true;
          this.setReg(rd, res >>> 0);
        }
        this.cycles += 1; return;
      }
      if (sub === 0x8 || sub === 0xa || sub === 0xc || sub === 0xe) { // SMULL/UMULL/SMLAL/UMLAL
        const rdLo = (hw1 >> 12) & 0xf, rdHi = (hw1 >> 8) & 0xf;
        let prod: bigint;
        if (sub === 0x8 || sub === 0xc) prod = BigInt(a | 0) * BigInt(b | 0);
        else prod = BigInt(a >>> 0) * BigInt(b >>> 0);
        if (sub === 0xc || sub === 0xe) {
          const acc = (BigInt(this.getReg(rdHi)) << 32n) | BigInt(this.getReg(rdLo));
          prod = (acc + prod) & 0xffffffffffffffffn;
          if (sub === 0xc) prod = BigInt.asIntN(64, prod);
        }
        const pu = BigInt.asUintN(64, prod);
        this.setReg(rdLo, Number(pu & 0xffffffffn));
        this.setReg(rdHi, Number((pu >> 32n) & 0xffffffffn));
        this.cycles += 1; return;
      }
      if (sub === 0x9 || sub === 0xb) { // SDIV / UDIV
        if (b === 0 && this.div0Trp) throw new BusFault("usage", pc0, "Divide by zero (DIV_0_TRP set)");
        let res: number;
        if (sub === 0xb) res = b === 0 ? 0 : Math.floor((a >>> 0) / (b >>> 0));
        else res = b === 0 ? 0 : Math.trunc((a | 0) / (b | 0));
        this.setReg(rd, res >>> 0);
        this.cycles += this.divCycles(a, b); return;
      }
      throw new UndefinedInstruction(pc0, hw0, hw1);
    }

    // Load/store single (hw0 in 0xF800..0xFFFF, fitted op-byte decode)
    if ((hw0 & 0xf800) === 0xf800) {
      this.execLoadStoreSingle(pc0, hw0, hw1, setPc); return;
    }

    throw new UndefinedInstruction(pc0, hw0, hw1);
  }

  /** DP operation shared by immediate and register forms. op fitted table (bits[8:5]). */
  private dpLogic(op: number, a: number, b: number, carry: boolean, rd: number, setFlags: boolean, setPc: (t: number) => void): void {
    let res = 0, write = true;
    // The ADD/SUB helpers always write the flags. For non-S forms the
    // architecture leaves N/Z/C/V untouched, so snapshot and restore:
    // a non-S ADD.W between a flag-setting instruction and its branch
    // (e.g. `subs; ands.w; add.w r4, r4, #2; bne` in the log-buffer
    // walk at flash 0x081CE3A4) otherwise destroys the Z the branch
    // reads, and the loop it guards never terminates (Task AH3).
    const addFamily = op === 0x8 || op === 0xa || op === 0xb || op === 0xd || op === 0xe;
    const savedFlags = !setFlags && addFamily ? [this.n, this.z, this.c, this.v] as const : null;
    switch (op) {
      case 0x0: res = (a & b) >>> 0; if (setFlags) this.logicFlags(res, carry); break; // AND / TST
      case 0x1: res = (a & ~b) >>> 0; if (setFlags) this.logicFlags(res, carry); break; // BIC
      case 0x2: res = (a | b) >>> 0; if (setFlags) this.logicFlags(res, carry); break; // ORR / MOV
      case 0x3: res = (~b) >>> 0; if (setFlags) this.logicFlags(res, carry); break; // MVN
      case 0x4: res = (a ^ b) >>> 0; if (setFlags) this.logicFlags(res, carry); break; // EOR / TEQ
      case 0x8: res = this.addFlags(a, b, 0); break; // ADD / CMN
      case 0xa: res = this.addFlags(a, b, this.c ? 1 : 0); break; // ADC
      case 0xb: res = this.subFlags(a, b, this.c ? 1 : 0); break; // SBC
      case 0xd: res = this.subFlags(a, b, 1); break; // SUB / CMP
      case 0xe: res = this.subFlags(b, a, 1); break; // RSB
      default: throw new UndefinedInstruction(this.pc, 0, 0);
    }
    if (savedFlags) [this.n, this.z, this.c, this.v] = savedFlags;
    if (rd === 15 && write) {
      // CMP/TST/TEQ/CMN: Rd=1111 is the flag-test encoding — the
      // result is discarded, only the flags are written. CMN (op
      // 0x8, the test form of ADD) was missing from this set, so
      // `cmn.w r0, #81` (F110 0F51) in calloc's overflow check
      // (RAM2 0x142047BA) wrote r0+81 to the PC and branched to
      // 0x50, raising the UsageFault that parked host-init
      // (Task BI; docs/fault-model.md).
      if (op === 0xd || op === 0x0 || op === 0x4 || op === 0x8) { write = false; }
    }
    if (!write) { this.cycles += 1; return; }
    if (rd === 15) { this.cycles += 3; setPc(res & ~1); return; }
    this.setReg(rd, res);
    this.cycles += 1;
  }

  private readSysReg(sysm: number): number {
    switch (sysm) {
      case 0x00: case 0x01: case 0x02: case 0x03: return this.xpsr() & ~0x1ff; // APSR-ish (flags only)
      case 0x05: case 0x06: case 0x07: return this.xpsr(); // IPSR/EPSR/IEPSR
      case 0x08: return this.msp;
      case 0x09: return this.psp;
      case 0x10: return this.primask;
      case 0x11: case 0x12: return this.basepri;
      case 0x13: return this.faultmask;
      case 0x14: return this.control;
      default: return 0;
    }
  }
  private writeSysReg(sysm: number, val: number, _mask: number): void {
    void _mask;
    switch (sysm) {
      case 0x00: case 0x01: case 0x02: case 0x03: this.loadXpsr((val & ~0x1ff) | this.ipsr); break;
      case 0x08: this.msp = val >>> 0; break;
      case 0x09: this.psp = val >>> 0; break;
      case 0x10: this.primask = val & 1; break;
      case 0x11: this.basepri = val & 0xff; break;
      case 0x12: this.basepri = Math.max(this.basepri, val & 0xff); break;
      case 0x13: this.faultmask = val & 1; break;
      case 0x14: this.control = val & 0x7; break;
    }
  }

  private execLoadStoreSingle(pc0: number, hw0: number, hw1: number, setPc: (t: number) => void): void {
    const mid = (hw0 >> 4) & 0xf; // fitted classifier: hw0[7:4]
    const hi = (hw0 >> 8) & 0xf; // hw0[11:8]: 9 selects the sign-extending loads in the imm12 family
    const rn = hw0 & 0xf, rt = (hw1 >> 12) & 0xf;
    let kind = -1; // lsCommon kinds
    let immFamily = false;
    if (mid >= 8) {
      // imm12 / literal family
      immFamily = true;
      if (mid === 0x8) kind = 2; // STRB
      else if (mid === 0x9) kind = hi === 9 ? 3 : 6; // LDRSB / LDRB
      else if (mid === 0xa) kind = 1; // STRH
      else if (mid === 0xb) kind = hi === 9 ? 7 : 5; // LDRSH / LDRH
      else if (mid === 0xc) kind = 0; // STR
      else if (mid === 0xd) kind = 4; // LDR
    } else if (mid <= 5) {
      // imm8 (pre/post-indexed) / register-offset family
      kind = [2, 6, 1, 5, 0, 4][mid]; // STRB LDRB STRH LDRH STR LDR
    }
    if (kind < 0) throw new UndefinedInstruction(pc0, hw0, hw1);
    const isLoad = kind >= 3;
    // PLD/PLI: in the imm12/literal family only, LDR/LDRB with Rt=1111 is a
    // prefetch hint (no-op). In the imm8 pre/post-indexed family the same
    // Rt=1111 is a genuine load to PC — the standard function epilogue
    // `ldr pc, [sp], #4`. Treating the imm8 form as PLD silently dropped
    // both the load and the writeback: execution fell through the
    // epilogue into the following literal pool (e.g. the RAM2 registry
    // wrapper at 0x142059FC, whose fall-through reached a malloc body
    // and then the wrapper's own assert path — the spurious first
    // "fatal assert" of the stock boot, Task AH3).
    if (immFamily && isLoad && rt === 15 && (kind === 6 || kind === 4)) { this.cycles += 1; return; }

    let addr: number;
    if (rn === 15 && immFamily) {
      const u = (hw0 >> 7) & 1;
      const imm = hw1 & 0xfff;
      addr = (((pc0 + 4) & ~3) + (u ? imm : -imm)) >>> 0;
    } else if (immFamily) {
      addr = (this.getReg(rn) + (hw1 & 0xfff)) >>> 0;
    } else if ((hw1 & 0x800) !== 0) {
      // imm8 with P/U/W
      const P = (hw1 >> 10) & 1, U = (hw1 >> 9) & 1, W = (hw1 >> 8) & 1, imm = hw1 & 0xff;
      const base = this.getReg(rn);
      addr = P ? (base + (U ? imm : -imm)) >>> 0 : base;
      if (W || !P) this.setReg(rn, (base + (U ? imm : -imm)) >>> 0);
    } else if ((hw1 & 0xfc0) === 0) {
      const shift = (hw1 >> 4) & 0x3;
      const off = (this.getReg(hw1 & 0xf) << shift) >>> 0;
      addr = (this.getReg(rn) + off) >>> 0;
    } else {
      throw new UndefinedInstruction(pc0, hw0, hw1);
    }
    if (isLoad) {
      const val = kind === 4 ? this.rd32(addr) : kind === 5 ? this.rd16(addr) : kind === 7 ? this.rd16(addr) : kind === 3 ? this.rd8(addr) : this.rd8(addr);
      let out = val;
      if (kind === 3) out = ((val << 24) >> 24) >>> 0;
      if (kind === 7) out = ((val << 16) >> 16) >>> 0;
      if (rt === 15 && kind === 4) { this.cycles += 4; setPc(out & ~1); return; }
      this.setReg(rt, out);
      this.cycles += 2;
    } else {
      if (kind === 0) this.wr32(addr, this.getReg(rt));
      else if (kind === 1) this.wr16(addr, this.getReg(rt));
      else this.wr8(addr, this.getReg(rt));
      this.cycles += 2;
    }
  }

  private execVfp(pc0: number, hw0: number, hw1: number, setPc: (t: number) => void): void {
    void setPc;
    // Fitted register-field scheme (assembler ground truth):
    //   sz (double) = hw1 bit8. Vd: double -> hw1[15:12]; single -> hw1[15:12]<<1 | hw0 bit6.
    //   Vn: double -> hw0[3:0];  single -> hw0[3:0]<<1 | hw1 bit7.
    //   Vm: double -> hw1[3:0];  single -> hw1[3:0]<<1 | hw1 bit5.
    const isDouble = ((hw1 >> 8) & 1) === 1;
    const vdD = (hw1 >> 12) & 0xf;
    const vdS = ((hw1 >> 12) & 0xf) * 2 + ((hw0 >> 6) & 1);
    const vnD = hw0 & 0xf;
    const vnS = (hw0 & 0xf) * 2 + ((hw1 >> 7) & 1);
    const vmD = hw1 & 0xf;
    const vmS = (hw1 & 0xf) * 2 + ((hw1 >> 5) & 1);

    // VPUSH / VPOP must be matched BEFORE VLDR/VSTR below: VPUSH's hw0
    // (0xED2D) also satisfies the VLDR/VSTR mask, so it was decoded as a
    // load (no stack movement) while its VPOP (0xECBD) popped for real —
    // an 8-byte stack imbalance per call that overwrote the saved-LR slot
    // of the RAM float helper at 0x040009F0 and sent its epilogue
    // `ldr pc, [sp], #4` to address 0 (Task AH3).
    if (hw0 === 0xed2d || hw0 === 0xecbd) {
      const isPush = hw0 === 0xed2d;
      const imm8 = hw1 & 0xff;
      const count = isDouble ? imm8 / 2 : imm8;
      let sp = this.sp;
      if (isPush) {
        sp = (sp - imm8 * 4) >>> 0; this.sp = sp;
        for (let i = 0; i < count; i++) {
          if (isDouble) { const [lo, hi] = this.dBits(vdD + i); this.wr32(sp + i * 8, lo); this.wr32(sp + i * 8 + 4, hi); }
          else this.wr32(sp + i * 4, this.sBits(vdS + i));
        }
      } else {
        for (let i = 0; i < count; i++) {
          if (isDouble) { const lo = this.rd32(sp + i * 8), hi = this.rd32(sp + i * 8 + 4); const buf = new ArrayBuffer(8); const uu = new Uint32Array(buf); const ff = new Float64Array(buf); uu[0] = lo; uu[1] = hi; this.setD(vdD + i, ff[0]); }
          else this.setSbits(vdS + i, this.rd32(sp + i * 4));
        }
        this.sp = (sp + imm8 * 4) >>> 0;
      }
      this.cycles += 1 + imm8; return;
    }
    // VLDR / VSTR. The direction is the L bit, hw0 bit 4 — NOT
    // hw0 bit 8, which is the P bit and reads 1 in both directions
    // for the immediate-offset form, so reading it as the direction
    // executed every VSTR as a VLDR (nothing stored; the source
    // register loaded with the slot's stale contents). An
    // image-wide encoding census discriminates unanimously (259
    // VLDR with bit 4 = 1, 75 VSTR with bit 4 = 0, bit 8 = 1 in
    // all 334). The boot victim was the NVDM write engine's
    // `vstr s17, [sp]`, whose length slot kept the previous
    // write's 19 over the slice's 10 (Task BU).
    if ((hw0 & 0xff00) === 0xed00) {
      const isLoad = (hw0 >> 4) & 1;
      const rn = hw0 & 0xf;
      const u = (hw0 >> 7) & 1;
      const imm = (hw1 & 0xff) * 4;
      const base = rn === 15 ? ((pc0 + 4) & ~3) : this.getReg(rn);
      const addr = (base + (u ? imm : -imm)) >>> 0;
      if (isDouble) {
        if (isLoad) { const lo = this.rd32(addr), hi = this.rd32(addr + 4); const buf = new ArrayBuffer(8); const uu = new Uint32Array(buf); const ff = new Float64Array(buf); uu[0] = lo; uu[1] = hi; this.setD(vdD, ff[0]); }
        else { const [lo, hi] = this.dBits(vdD); this.wr32(addr, lo); this.wr32(addr + 4, hi); }
        this.cycles += 3;
      } else {
        if (isLoad) this.setSbits(vdS, this.rd32(addr));
        else this.wr32(addr, this.sBits(vdS));
        this.cycles += 2;
      }
      return;
    }
    // VMOV two core regs <-> double (EC4x = to FPU, EC5x = to core)
    if ((hw0 & 0xff00) === 0xec00) {
      const toCore = (hw0 >> 8) & 1;
      const rt = (hw1 >> 12) & 0xf, rt2 = (hw1 >> 16) & 0xf; // rt2 sits in hw0 low bits for this encoding
      const rt2b = hw0 & 0xf;
      void rt2;
      const dIdx = vmD;
      if (toCore) { const [lo, hi] = this.dBits(dIdx); this.setReg(rt, lo); this.setReg(rt2b, hi); }
      else { const buf = new ArrayBuffer(8); const uu = new Uint32Array(buf); const ff = new Float64Array(buf); uu[0] = this.getReg(rt); uu[1] = this.getReg(rt2b); this.setD(dIdx, ff[0]); }
      this.cycles += 1; return;
    }
    // VMOV single core<->FPU (EE0x = to FPU, EE1x = to core). The
    // direction is hw0 bit4 (the page bit itself); bit8 is 0 in both
    // encodings, so reading it as the direction made `vmov r0, s15`
    // (EE17) overwrite s15 with r0 instead of loading r0 (Task AH3).
    if ((hw0 & 0xfff0) === 0xee00 || (hw0 & 0xfff0) === 0xee10) {
      const toCore = (hw0 >> 4) & 1;
      const rt = (hw1 >> 12) & 0xf;
      if (toCore) this.setReg(rt, this.sBits(vnS));
      else this.setSbits(vnS, this.getReg(rt));
      this.cycles += 1; return;
    }
    // VFP arithmetic (assembler ground truth): VMUL 0xEE2_, VADD/VSUB
    // 0xEE3_ (add vs sub is hw1 bit6, NOT a separate 0xEEA_ page — the
    // earlier fitted VSUB pattern was wrong and unreachable), VDIV 0xEE8_.
    // The opcode match masks 0xFFB0: hw0 bits [3:0] are the Vn field
    // and hw0 bit 6 is the destination register's low bit (vdS bit 0,
    // see the extraction above). Task AH4: AH3's patterns were fitted
    // to instances — VDIV's base was recorded as 0xEEC0, an
    // odd-destination instance value, so even-destination VDIV and
    // odd-destination VMUL/VADD fell through to UndefinedInstruction
    // (assembler matrix: vdiv s14 = EE80, vdiv s15 = EEC6, vmul s15
    // = EE60, vadd s15 = EE70).
    const arith = hw0 & 0xffb0;
    if (arith === 0xee20 || arith === 0xee30 || arith === 0xee80) {
      const isSub = arith === 0xee30 && ((hw1 >> 6) & 1) === 1;
      if (isDouble) {
        const x = this.getD(vnD), y = this.getD(vmD);
        this.setD(vdD, arith === 0xee80 ? x / y : isSub ? x - y : arith === 0xee30 ? x + y : x * y);
      } else {
        const x = this.s[vnS], y = this.s[vmS];
        const res = arith === 0xee80 ? x / y : isSub ? x - y : arith === 0xee30 ? x + y : x * y;
        this.s[vdS] = Math.fround(res);
      }
      this.cycles += 1; return;
    }
    // VCVT integer <-> single float (assembler ground truth). hw0
    // bit 6 is again the destination's low bit, so the matches mask
    // it (0xFFBF): int->float base 0xEEB8 (EEF8 for odd vdS — the
    // boot's vcvt.f32.u32 s13, s15 at flash 0x081E19A8 faulted on
    // AH3's exact-value match); source signedness = hw1 bit7
    // (1 = signed). float->int bases 0xEEBC (unsigned) / 0xEEBD
    // (signed), round-toward-zero (EEFC/EEFD are their odd-vdS
    // forms; AH3's exact matches missed the even forms EEBC/EEBD).
    if ((hw0 & 0xffbf) === 0xeeb8 && !isDouble) {
      const bits = this.sBits(vmS);
      this.s[vdS] = Math.fround(((hw1 >> 7) & 1) === 1 ? (bits | 0) : (bits >>> 0));
      this.cycles += 1; return;
    }
    if (((hw0 & 0xffbf) === 0xeebc || (hw0 & 0xffbf) === 0xeebd) && !isDouble) {
      const x = this.s[vmS];
      let v = Number.isNaN(x) ? 0 : Math.trunc(x);
      if ((hw0 & 0xffbf) === 0xeebd) { v = Math.max(-2147483648, Math.min(2147483647, v)); this.setSbits(vdS, v >>> 0); }
      else { v = Math.max(0, Math.min(4294967295, v)); this.setSbits(vdS, v >>> 0); }
      this.cycles += 1; return;
    }
    // VCMP / VCMPE (base 0xEEB4, hw0 bit 6 masked as above; the E
    // bit is hw1 bit7 — vcmp hw1[7]=0, vcmpe hw1[7]=1; both set
    // flags the same here). AH4 tightened AH3's 0xFFF0/0xEEB0 match,
    // which also swallowed the unfitted VCVT float<->float forms
    // (0xEEB7/0xEEF7) as compares; those now fall through honestly.
    if ((hw0 & 0xffbf) === 0xeeb4) {
      const withReg = ((hw1 >> 4) & 0xf) !== 0 || (hw1 & 0xf) !== 0;
      let cmp: number;
      if (isDouble) { const x = this.getD(vdD), y = withReg ? this.getD(vmD) : 0; cmp = Number.isNaN(x) || Number.isNaN(y) ? 2 : x < y ? -1 : x > y ? 1 : 0; }
      else { const x = this.s[vdS], y = withReg ? this.s[vmS] : 0; cmp = Number.isNaN(x) || Number.isNaN(y) ? 2 : x < y ? -1 : x > y ? 1 : 0; }
      this.fpscrN = cmp === -1 || cmp === 2; this.fpscrZ = cmp === 0; this.fpscrC = cmp === 1 || cmp === 0; this.fpscrV = cmp === 2;
      this.cycles += 1; return;
    }
    // VMRS
    if (hw0 === 0xeef1) {
      const rt = (hw1 >> 12) & 0xf;
      if (rt === 15) { this.n = this.fpscrN; this.z = this.fpscrZ; this.c = this.fpscrC; this.v = this.fpscrV; }
      else this.setReg(rt, (this.fpscrN ? 0x80000000 : 0) | (this.fpscrZ ? 0x40000000 : 0) | (this.fpscrC ? 0x20000000 : 0) | (this.fpscrV ? 0x10000000 : 0));
      this.cycles += 1; return;
    }
    throw new UndefinedInstruction(pc0, hw0, hw1);
  }
}

export function popcount(x: number): number {
  let n = 0; while (x) { n += x & 1; x >>>= 1; } return n;
}

export function byteReverse(b: number): number {
  return (((b & 0xff) << 24) | ((b & 0xff00) << 8) | ((b >> 8) & 0xff00) | (b >>> 24)) >>> 0;
}

export function satAdd(a: number, b: number, bits: number, core: Cm4Core): number {
  const res = (a | 0) + (b | 0);
  // Bounds via 2** (doubles): (1 << 31) is -2^31 in JS, which once made
  // max = -2^31 - 1 and min = +2^31 here, so every 32-bit saturating op
  // "saturated" to 0x7FFFFFFF regardless of operands (Task BP).
  const max = 2 ** (bits - 1) - 1, min = -(2 ** (bits - 1));
  if (res > max) { core.q = true; return max >>> 0; }
  if (res < min) { core.q = true; return min >>> 0; }
  return res >>> 0;
}
export function satSub(a: number, b: number, bits: number, core: Cm4Core): number {
  const res = (a | 0) - (b | 0);
  const max = 2 ** (bits - 1) - 1, min = -(2 ** (bits - 1));
  if (res > max) { core.q = true; return max >>> 0; }
  if (res < min) { core.q = true; return min >>> 0; }
  return res >>> 0;
}
