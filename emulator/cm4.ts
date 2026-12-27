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
  /**
   * Canonical mnemonic of the most recently dispatched instruction
   * ("" before the first / when dispatch threw UndefinedInstruction).
   * Set at each dispatch leaf — the leaf that executes the encoding
   * names it — so the CM4 decoder differential
   * (emulator/tools/cm4_decode_check.py, Task CL) can compare this
   * core's decode against a reference decode (Capstone) the way the
   * Xtensa core's decodeAt() mnemonic is compared in
   * dsp-emu/tools/xtensa_decode_check.ts. Read-only bookkeeping: it
   * never influences execution, cycles or register state.
   */
  lastDecode = "";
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

  // Per-PC executed-instruction histogram (debug tooling, Task
  // ID). Null = off; when set, stepInner counts every executed
  // instruction by PC at the same point `instructions` is
  // incremented, so the map always sums to the instruction
  // counter. Read-only like the trace ring — pinned runs are
  // bit-identical with the facility present, on or off.
  pcHist: Map<number, number> | null = null;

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
    this.lastDecode = "";
    const inIt = (this.itState & 0xf) !== 0;
    const itCond = inIt ? (this.itState >> 4) & 0xf : -1;
    const hw0 = this.bus.fetch16(pc0);
    const is32 = (hw0 >> 13) === 0x7 && ((hw0 >> 11) & 0x3) !== 0;
    const len = is32 ? 4 : 2;
    const hw1 = is32 ? this.bus.fetch16(pc0 + 2) : 0;
    if (traceEntry) traceEntry.hw = (hw0 | (hw1 << 16)) >>> 0;
    this.instructions++;
    if (this.pcHist !== null) this.pcHist.set(pc0, (this.pcHist.get(pc0) ?? 0) + 1);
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
        this.lastDecode = (sub & 1) === 0 ? "adds" : "subs";
        if (sub === 0) { const res = this.addFlags(this.r[rn], this.r[rm], 0); this.r[rd] = res; }
        else if (sub === 1) { const res = this.subFlags(this.r[rn], this.r[rm], 1); this.r[rd] = res; }
        else if (sub === 2) { const imm = (hw >> 6) & 0x7; const res = this.addFlags(this.r[rn], imm, 0); this.r[rd] = res; }
        else { const imm = (hw >> 6) & 0x7; const res = this.subFlags(this.r[rn], imm, 1); this.r[rd] = res; }
      } else {
        // Shift form: Rm is bits [5:3] (the rm above is the add/sub-form field at [8:6]).
        const rmShift = (hw >> 3) & 0x7;
        let imm = (hw >> 6) & 0x1f;
        if (op !== 0 && imm === 0) imm = 32;
        this.lastDecode = ["lsls", "lsrs", "asrs"][op];
        const [res, carry] = this.shiftC(this.r[rmShift], op, imm);
        this.r[rd] = res; this.logicFlags(res, carry);
      }
      this.cycles += 1; return;
    }
    // DP immediate (0x20-0x3F)
    if (top < 0x40) {
      const op = (hw >> 11) & 0x3, rd = (hw >> 8) & 0x7, imm = hw & 0xff;
      this.lastDecode = ["movs", "cmp", "adds", "subs"][op];
      if (op === 0) { this.r[rd] = imm; this.setNZ(imm); }
      else if (op === 1) { this.subFlags(this.r[rd], imm, 1); }
      else if (op === 2) { this.r[rd] = this.addFlags(this.r[rd], imm, 0); }
      else { this.r[rd] = this.subFlags(this.r[rd], imm, 1); }
      this.cycles += 1; return;
    }
    // DP register ops (0x40-0x43)
    if (top < 0x44) {
      const op = (hw >> 6) & 0xf, rm = (hw >> 3) & 0x7, rd = hw & 0x7;
      this.lastDecode = ["ands","eors","lsls","lsrs","asrs","adcs","sbcs","rors","tst","rsbs","cmp","cmn","orrs","muls","bics","mvns"][op];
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
        this.lastDecode = (hw & 0x80) ? "blx" : "bx";
        const target = this.getReg(rm);
        if (hw & 0x80) this.lr = (pc0 + 2) | 1; // BLX
        this.cycles += 3;
        if ((target & 0xffffff00) === 0xffffff00 && (target & 1) === 0) { this.exceptionReturn(target); return; }
        if ((target & 1) === 0) { this.halted = "fault"; this.faultInfo = `BX/BLX to non-Thumb address 0x${target.toString(16)} at 0x${pc0.toString(16)}`; return; }
        setPc(target & ~1); return;
      }
      const b = this.getReg(rm);
      this.lastDecode = ["add", "cmp", "mov"][op];
      if (op === 0) { const res = (this.getReg(rd) + b) >>> 0; this.setRegBranch(rd, res, setPc); }
      else if (op === 1) { this.subFlags(this.getReg(rd), b, 1); }
      else { this.setRegBranch(rd, b, setPc); }
      this.cycles += 1; return;
    }
    // LDR literal (0x48-0x4F)
    if (top < 0x50) {
      this.lastDecode = "ldr";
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
      this.lastDecode = (hw & 0x800) ? "add" : "adr";
      this.r[rd] = ((hw & 0x800) ? this.sp + imm : ((pc0 + 4) & ~3) + imm) >>> 0;
      this.cycles += 1; return;
    }
    // Misc (0xB0-0xBF)
    if (top < 0xc0) {
      if ((hw & 0xff80) === 0xb000 || (hw & 0xff80) === 0xb080) {
        this.lastDecode = (hw & 0x80) ? "sub" : "add";
        const imm = (hw & 0x7f) * 4;
        this.sp = (this.sp + ((hw & 0x80) ? -imm : imm)) >>> 0;
        this.cycles += 1; return;
      }
      if ((hw & 0xff00) === 0xb200) { // extend (SXTH/SXTB/UXTH/UXTB by bits [7:6])
        const op = (hw >> 6) & 0x3, rm = (hw >> 3) & 0x7, rd = hw & 0x7, b = this.r[rm];
        this.lastDecode = ["sxth", "sxtb", "uxth", "uxtb"][op];
        const res = op === 0 ? ((b << 16) >> 16) >>> 0 : op === 1 ? ((b << 24) >> 24) >>> 0 : op === 2 ? b & 0xffff : b & 0xff;
        this.r[rd] = res; this.cycles += 1; return;
      }
      if ((hw & 0xff00) === 0xba00) { // REV family
        const op = (hw >> 6) & 0x3, rm = (hw >> 3) & 0x7, rd = hw & 0x7, b = this.r[rm];
        // op 2 (0xBA80 page) is reserved: Capstone rejects it and
        // no census stream contains it; it previously executed as
        // REVSH (Task CL exhaustive 16-bit differential).
        if (op === 2) throw new UndefinedInstruction(pc0, hw, 0);
        this.lastDecode = ["rev", "rev16", "", "revsh"][op];
        let res: number;
        if (op === 0) res = (((b & 0xff) << 24) | ((b & 0xff00) << 8) | ((b >> 8) & 0xff00) | (b >>> 24)) >>> 0;
        else if (op === 1) res = (((b & 0xff) << 8) | ((b & 0xff00) << 16) | ((b >> 8) & 0xff) | ((b >> 16) & 0xff00)) >>> 0;
        else res = (((b & 0xff) << 24) | (b & 0x8000 ? 0x00ffff00 : 0) | ((b >> 8) & 0xff)) >>> 0; // REVSH (approx: byte swap low half + sign extend)
        if (op === 2) res = (((((b & 0xff) << 8) | ((b >> 8) & 0xff)) << 16) >> 16) >>> 0;
        this.r[rd] = res; this.cycles += 1; return;
      }
      if ((hw & 0xfe00) === 0xb400) { // PUSH
        if ((hw & 0x1ff) === 0) throw new UndefinedInstruction(pc0, hw, 0); // empty list: reserved
        this.lastDecode = "push";
        const list = hw & 0xff, withLr = (hw >> 8) & 1;
        const count = popcount(list) + withLr;
        let sp = (this.sp - count * 4) >>> 0; const start = sp;
        for (let i = 0; i < 8; i++) if (list & (1 << i)) { this.wr32(sp, this.r[i]); sp += 4; }
        if (withLr) this.wr32(sp, this.lr);
        this.sp = start;
        this.cycles += 1 + count; return;
      }
      if ((hw & 0xfe00) === 0xbc00) { // POP
        if ((hw & 0x1ff) === 0) throw new UndefinedInstruction(pc0, hw, 0); // empty list: reserved
        this.lastDecode = "pop";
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
        this.lastDecode = "bkpt";
        this.halted = "breakpoint"; this.faultInfo = `BKPT #${hw & 0xff} at 0x${pc0.toString(16)}`;
        this.cycles += 1; return;
      }
      if ((hw & 0xf500) === 0xb100) { // CBZ/CBNZ
        const isNz = (hw >> 11) & 1, rn = hw & 0x7;
        this.lastDecode = isNz ? "cbnz" : "cbz";
        const imm = (((hw >> 9) & 1) << 6) | (((hw >> 3) & 0x1f) << 1);
        const isZero = this.r[rn] === 0;
        if (isZero !== (isNz === 1)) { this.cycles += 3; setPc(pc0 + 4 + imm); }
        else this.cycles += 1;
        return;
      }
      if ((hw & 0xfff8) === 0xb660 || (hw & 0xfff8) === 0xb670) { // CPS (bit3 reserved)
        const disable = (hw >> 4) & 1;
        this.lastDecode = disable ? "cpsid" : "cpsie";
        if (hw & 1) this.primask = disable;
        if (hw & 2) this.faultmask = disable;
        this.cycles += 1; return;
      }
      if (top === 0xbf) {
        const imm8 = hw & 0xff;
        if (imm8 === 0) { this.lastDecode = "nop"; this.cycles += 1; return; } // NOP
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
          this.lastDecode = imm8 === 0x10 ? "yield" : imm8 === 0x20 ? "wfe" : imm8 === 0x30 ? "wfi" : imm8 === 0x40 ? "sev" : "hint";
          this.cycles += 1;
          if (imm8 === 0x30) { // WFI
            this.halted = "wfi"; this.faultInfo = `WFI at 0x${pc0.toString(16)}`;
          }
          return;
        }
        // IT: imm8 = firstcond[3:0] : mask[3:0], mask != 0.
        this.lastDecode = "it";
        this.itState = imm8;
        this.cycles += 1; return;
      }
      throw new UndefinedInstruction(pc0, hw, 0);
    }
    // LDM/STM (0xC0-0xCF)
    if (top < 0xd0) {
      const isLoad = (hw >> 11) & 1, rn = (hw >> 8) & 0x7, list = hw & 0xff;
      if (list === 0) throw new UndefinedInstruction(pc0, hw, 0); // empty list: reserved
      this.lastDecode = isLoad ? "ldm" : "stm";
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
        this.lastDecode = "svc";
        this.cycles += 1;
        const imm = hw & 0xff;
        if (this.onSvc && this.onSvc(imm)) return;
        this.pc = pc0 + 2;
        this.enterException(11);
        return;
      }
      if (cond === 0xe) throw new UndefinedInstruction(pc0, hw, 0);
      this.lastDecode = "b";
      let imm = (hw & 0xff) << 1; if (imm & 0x100) imm -= 0x200;
      if (this.condPassed(cond)) { this.cycles += 3; setPc(pc0 + 4 + imm); }
      else this.cycles += 1;
      return;
    }
    // Unconditional branch (0xE0-0xE7)
    if (top < 0xe8) {
      this.lastDecode = "b";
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
    this.lastDecode = ["str", "strh", "strb", "ldrsb", "ldr", "ldrh", "ldrb", "ldrsh"][kind];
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
      this.lastDecode = (hw0 & 0xfbf0) === 0xf240 ? "movw" : "movt";
      if ((hw0 & 0xfbf0) === 0xf240) this.setReg(rd, imm16);
      else this.setReg(rd, ((this.getReg(rd) & 0xffff) | (imm16 << 16)) >>> 0);
      this.cycles += 1; return;
    }

    // ADDW / SUBW (plain imm12 group, same hw1[15]=0 template as
    // MOVW/MOVT; assembler ground truth: addw r1,r0,#0x1b3 =
    // F200 11B3, subw r5,r5,#0x3ff = F2A5 35FF, addw #0xfff =
    // F600 71FF). Task CL decoder differential: this group was not
    // dispatched at all, so ADDW fell into the DP modified-immediate
    // decode below and executed as AND with a ThumbExpandImm
    // constant (op field 0000), and SUBW threw UndefinedInstruction
    // (op field 0101 has no dpLogic row) — 334 ADDW and 84 SUBW
    // sites in the S865 census visited stream, all credible code.
    // No flag update; Rn=1111 is the ADR.W form (base Align(PC+4,4)).
    if (((hw0 & 0xfbf0) === 0xf200 || (hw0 & 0xfbf0) === 0xf2a0) && (hw1 & 0x8000) === 0) {
      const imm12 = (((hw0 >> 10) & 1) << 11) | (((hw1 >> 12) & 7) << 8) | (hw1 & 0xff);
      const base = rn === 15 ? ((pc0 + 4) & ~3) : this.getReg(rn);
      const isSub = (hw0 & 0xfbf0) === 0xf2a0;
      this.lastDecode = isSub ? "subw" : "addw";
      this.setReg(rd, (isSub ? base - imm12 : base + imm12) >>> 0);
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
        this.lastDecode = (L ? "ldm" : "stm") + (mode === 2 ? "db" : "");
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
        this.lastDecode = isHalf ? "tbh" : "tbb";
        const idx = this.getReg(rm);
        const tableBase = (rn === 15) ? (pc0 + 4) >>> 0 : this.getReg(rn);
        const off = isHalf ? this.rd16((tableBase + idx * 2) >>> 0) : this.rd8((tableBase + idx) >>> 0);
        this.cycles += 3;
        setPc((pc0 + 4 + off * 2) >>> 0);
        return;
      }
      if ((hw0 & 0xfff0) === 0xe850) { // LDREX (word)
        this.lastDecode = "ldrex";
        const rt = (hw1 >> 12) & 0xf, imm = (hw1 & 0xff) * 4;
        const addr = (this.getReg(rn) + imm) >>> 0;
        this.setReg(rt, this.rd32(addr));
        this.exclusiveAddr = addr;
        this.cycles += 2; return;
      }
      if ((hw0 & 0xfff0) === 0xe840) { // STREX (word)
        this.lastDecode = "strex";
        const rt = (hw1 >> 12) & 0xf, rdStatus = (hw1 >> 8) & 0xf, imm = (hw1 & 0xff) * 4;
        const addr = (this.getReg(rn) + imm) >>> 0;
        if (this.exclusiveAddr === addr) { this.wr32(addr, this.getReg(rt)); this.setReg(rdStatus, 0); }
        else this.setReg(rdStatus, 1);
        this.exclusiveAddr = -1;
        this.cycles += 2; return;
      }
      // LDRD / STRD
      this.lastDecode = L ? "ldrd" : "strd";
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
    if ((hw0 & 0xfb00) === 0xf300 && (hw1 & 0x8000) === 0 && hw0 !== 0xf3ef && hw0 !== 0xf3bf && hw0 !== 0xf3af) {
      // hw0[10] is SBZ in this space (Capstone decodes the F7 page
      // as the same bitfield ops; Task CL found one such site the
      // core ran as ADC). MSR (F380 page, hw1[15]=1) is excluded by
      // the hw1[15]=0 gate above: USAT shares the F380 page with
      // hw1[15]=0 (assembler: usat r0,#7,r0 = F380 0007, msr
      // primask,r0 = F380 8810) and was previously eaten by the MSR
      // decode in the branch block.
      // Discriminator is hw0[7:4] (assembler ground truth): SSAT =
      // 0x0|shiftType, USAT = 0x8|shiftType, SBFX = 0x4, BFI/BFC =
      // 0x6, UBFX = 0xC. The previous (hw0>>6)&3 grouping conflated
      // SBFX and BFI (both read as group 1), so BFI executed as SBFX.
      const sub4 = (hw0 >> 4) & 0xf;
      const shiftAmt = (((hw1 >> 12) & 7) << 2) | ((hw1 >> 6) & 3);
      if ((sub4 & 0xc) === 0x0 || (sub4 & 0xc) === 0x8) { // SSAT / USAT
        const isUsat = (sub4 & 0x8) !== 0;
        this.lastDecode = isUsat ? "usat" : "ssat";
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
        this.lastDecode = "sbfx";
        const width = (hw1 & 0x1f) + 1;
        const field = (this.getReg(rn) >>> lsb) & ((1 << width) - 1);
        const res = ((field << (32 - width)) >> (32 - width)) >>> 0;
        this.setReg(rd, res); this.cycles += 1; return;
      }
      if (sub4 === 0xc) { // UBFX
        this.lastDecode = "ubfx";
        const width = (hw1 & 0x1f) + 1;
        const res = (this.getReg(rn) >>> lsb) & ((1 << width) - 1);
        this.setReg(rd, res >>> 0); this.cycles += 1; return;
      }
      if (sub4 !== 0x6) throw new UndefinedInstruction(pc0, hw0, hw1);
      // BFI / BFC
      this.lastDecode = rn === 15 ? "bfc" : "bfi";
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
        this.lastDecode = "mrs";
        const sysm = hw1 & 0xff;
        this.setReg(rd, this.readSysReg(sysm));
        this.cycles += 1; return;
      }
      // MSR (hw1[15]=1; the F380 page with hw1[15]=0 is USAT,
      // handled by the bitfield block above)
      if ((hw0 & 0xfff0) === 0xf380 && (hw1 & 0x8000) !== 0) {
        this.lastDecode = "msr";
        const sysm = hw1 & 0xff;
        this.writeSysReg(sysm, this.getReg(rn), (hw1 >> 8) & 0xf);
        this.cycles += 1; return;
      }
      // Barriers / hints (DSB/DMB/ISB/NOP.W)
      if (hw0 === 0xf3bf || hw0 === 0xf3af) {
        // Barrier/hint selector is hw1[7:4] (assembler ground truth:
        // dsb = F3BF 8F4x, dmb = F3BF 8F5x, isb = F3BF 8F6x,
        // nop.w = F3AF 8000).
        const sel = (hw1 >> 4) & 0xf;
        this.lastDecode = hw0 === 0xf3af ? "nop" : sel === 4 ? "dsb" : sel === 5 ? "dmb" : sel === 6 ? "isb" : "hint";
        this.cycles += 1; return;
      }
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
            this.lastDecode = "bl";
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
            this.lastDecode = "b";
            const imm6 = hw0 & 0x3f;
            let off = (sBitSign << 20) | (j1 << 19) | (j2 << 18) | (imm6 << 12) | (imm11 << 1);
            if (off & (1 << 20)) off -= (1 << 21);
            if (this.condPassed(cond)) { this.cycles += 3; setPc(pc0 + 4 + off); }
            else this.cycles += 1;
            return;
          }
          // B.W T4 (unconditional): imm10 layout, same as BL but no link.
          this.lastDecode = "b";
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
      this.dpLogic(op, a, immVal, immCarry, rd, sBit === 1, setPc, rn);
      return;
    }

    // DP register (hw0 in 0xEA00..0xEBFF)
    if ((hw0 & 0xfe00) === 0xea00) {
      const op = (hw0 >> 5) & 0xf;
      if (op === 6) { // PKHBT/PKHTB
        const isTb = (hw1 >> 5) & 1;
        this.lastDecode = isTb ? "pkhtb" : "pkhbt";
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
      this.dpLogic(op, a, b, carry, rd, sBit === 1, setPc, rn);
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
        // Task CL decoder differential: the row's low bit is the S
        // bit (assembler ground truth: lsl.w = FA02 F103, lsls.w =
        // FA12 F103, asr.w = FA42 F103, asrs.w = FA52 F103), so the
        // S forms (sub odd) threw UndefinedInstruction; and the
        // discriminator against the extend-add occupants of rows
        // 0/1/4/5 is hw1[7:4] (0000 here, 1000|rot there), which
        // this branch did not check — `sxtah sl, fp, sb` executed
        // as `lsl.w sl, fp, sb`, and UXTAH/UXTAB (rows 1/5) threw.
        if (rn !== 15 && sub <= 0x7 && ((hw1 >> 4) & 0xf) === 0) { // LSL/LSR/ASR/ROR by register
          const type = sub >> 1;
          this.lastDecode = ["lsl", "lsr", "asr", "ror"][type] + ((sub & 1) ? "s" : "");
          const [res, carry] = this.shiftC(this.getReg(rn), type, this.getReg(rm) & 0xff);
          this.setReg(rd, res); if (sub & 1) this.logicFlags(res, carry);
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
          this.lastDecode = ["s", "sq", "sh", "", "u", "uq", "uh"][mod] +
            (sub === 0x8 ? "add8" : sub === 0x9 ? "add16" : sub === 0xa ? "asx" : sub === 0xc ? "sub8" : sub === 0xd ? "sub16" : "sax");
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
          this.lastDecode = ["qadd", "qdadd", "qsub", "qdsub"][qop - 8] ?? "";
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
          this.lastDecode = ["rev", "rev16", "rbit", "revsh"][sop - 8] ?? "";
          let res: number;
          if (sop === 8) res = byteReverse(b);
          else if (sop === 9) res = (((b & 0xff) << 8) | ((b & 0xff00) << 16) | ((b >> 8) & 0xff) | ((b >> 16) & 0xff00)) >>> 0;
          else if (sop === 0xa) { res = 0; for (let i = 0; i < 32; i++) if (b & (1 << i)) res |= 1 << (31 - i); res >>>= 0; }
          else if (sop === 0xb) { const lh = (((b & 0xff) << 8) | ((b >> 8) & 0xff)) >>> 0; res = ((lh << 16) >> 16) >>> 0; }
          else throw new UndefinedInstruction(pc0, hw0, hw1);
          this.setReg(rd, res); this.cycles += 1; return;
        }
        if (sub === 0xb && ((hw1 >> 4) & 0xf) === 0x8) { // CLZ (hw1[7:4]=1000; other row-B encodings are unallocated)
          this.lastDecode = "clz";
          this.setReg(rd, Math.clz32(this.getReg(rm))); this.cycles += 1; return;
        }
        if (sub === 0xa && ((hw1 >> 4) & 0xf) === 0x8) { // SEL (hw1[7:4]=1000; row A with hw1[7]=0 is ASX, handled above)
          this.lastDecode = "sel";
          let res = 0;
          const a = this.getReg(rn), b = this.getReg(rm);
          for (let i = 0; i < 4; i++) {
            const geBit = (this.ge >> i) & 1;
            res |= ((geBit ? (a >>> (i * 8)) : (b >>> (i * 8))) & 0xff) << (i * 8);
          }
          this.setReg(rd, res >>> 0); this.cycles += 1; return;
        }
        // Extends with rotation (assembler ground truth): SXTH
        // sub=0, UXTH sub=1, SXTB sub=4, UXTB sub=5, hw1[7:4] =
        // 1000|rot/8. Rn = 1111 is the plain extend; a real Rn is
        // the extend-and-add form (SXTAH = FA02 F183, UXTAH =
        // FA12 F183, SXTAB = FA42 F183, UXTAB = FA52 F183, ror
        // #8/#16/#24 in hw1[5:4]) — Task CL: UXTAH/UXTAB threw
        // UndefinedInstruction (43 + 16 sites in the S865 census
        // visited stream) and SXTAH/SXTAB were eaten by the
        // shift-by-register branch above.
        if ((sub === 0 || sub === 1 || sub === 4 || sub === 5) && ((hw1 >> 6) & 0x3) === 0x2) {
          const rot = (((hw1 >> 4) & 0x3) * 8);
          const bRaw = this.getReg(rm);
          const b = rot ? ((bRaw >>> rot) | (bRaw << (32 - rot))) >>> 0 : bRaw;
          let ext: number;
          if (sub === 5) ext = b & 0xff;
          else if (sub === 4) ext = ((b << 24) >> 24) >>> 0;
          else if (sub === 1) ext = b & 0xffff;
          else ext = ((b << 16) >> 16) >>> 0; // SXTH
          const plain = ["sxth", "uxth", "", "", "sxtb", "uxtb"][sub];
          const add = ["sxtah", "uxtah", "", "", "sxtab", "uxtab"][sub];
          this.lastDecode = rn === 15 ? plain : add;
          this.setReg(rd, (rn === 15 ? ext : (this.getReg(rn) + ext) >>> 0) >>> 0);
          this.cycles += 1; return;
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
        this.lastDecode = ra === 15 ? (sBit ? "muls" : "mul") : (hw1 & 0x10) === 0 ? "mla" : "mls";
        const prod = Math.imul(a, b) >>> 0;
        if (ra === 15) { this.setReg(rd, prod); if (sBit) this.setNZ(prod); }
        else if ((hw1 & 0x10) === 0) this.setReg(rd, (this.getReg(ra) + prod) >>> 0);
        else this.setReg(rd, (this.getReg(ra) - prod) >>> 0);
        this.cycles += 1; return;
      }
      if (sub === 0x2 || sub === 0x4) { // SMLAD / SMLSD (+X by hw1 bit5)
        const swap = (hw1 >> 5) & 1;
        this.lastDecode = (sub === 0x2 ? "smlad" : "smlsd") + (swap ? "x" : "");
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
        this.lastDecode = (ra === 15 ? "smul" : "smla") +
          (sub === 0x3 ? "w" + (rmHalf ? "t" : "b") : (rnHalf ? "t" : "b") + (rmHalf ? "t" : "b"));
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
      if ((sub === 0x8 || sub === 0xa || sub === 0xc || sub === 0xe) && ((hw1 >> 4) & 0xf) === 0) { // SMULL/UMULL/SMLAL/UMLAL
        // hw1[7:4] discriminates the dual/accumulate occupants of
        // these rows (assembler: smlal = FBC2 0103, smlald =
        // FBC2 01C3, umaal = FBE2 0163); nonzero falls through to
        // UndefinedInstruction — the unimplemented set below.
        this.lastDecode = sub === 0x8 ? "smull" : sub === 0xa ? "umull" : sub === 0xc ? "smlal" : "umlal";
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
        this.lastDecode = sub === 0x9 ? "sdiv" : "udiv";
        if (b === 0 && this.div0Trp) throw new BusFault("usage", pc0, "Divide by zero (DIV_0_TRP set)");
        let res: number;
        if (sub === 0xb) res = b === 0 ? 0 : Math.floor((a >>> 0) / (b >>> 0));
        else res = b === 0 ? 0 : Math.trunc((a | 0) / (b | 0));
        this.setReg(rd, res >>> 0);
        this.cycles += this.divCycles(a, b); return;
      }
      throw new UndefinedInstruction(pc0, hw0, hw1);
    }

    // Load/store single (hw0 in 0xF800..0xF9FF, fitted op-byte
    // decode). Task CL: the gate was 0xF800-mask, claiming the
    // FC..FF coprocessor/NEON space as load/store single (pool-data
    // sites executed as STR/LDR instead of failing loud).
    if ((hw0 & 0xfe00) === 0xf800) {
      this.execLoadStoreSingle(pc0, hw0, hw1, setPc); return;
    }

    throw new UndefinedInstruction(pc0, hw0, hw1);
  }

  /** DP operation shared by immediate and register forms. op fitted table (bits[8:5]). */
  private dpLogic(op: number, a: number, b: number, carry: boolean, rd: number, setFlags: boolean, setPc: (t: number) => void, rn = 15): void {
    // Canonical decode name for the differential (Task CL): the
    // Rd=1111 test forms name as tst/teq/cmn/cmp, the rest by op
    // with the S suffix the encoding carries.
    const dpNames: Record<number, string> = { 0x0: "and", 0x1: "bic", 0x2: "orr", 0x3: rn === 15 ? "mvn" : "orn", 0x4: "eor", 0x8: "add", 0xa: "adc", 0xb: "sbc", 0xd: "sub", 0xe: "rsb" };
    if (rd === 15 && (op === 0x0 || op === 0x4 || op === 0x8 || op === 0xd)) {
      this.lastDecode = op === 0x0 ? "tst" : op === 0x4 ? "teq" : op === 0x8 ? "cmn" : "cmp";
    } else if (dpNames[op] !== undefined) {
      this.lastDecode = dpNames[op] + (setFlags ? "s" : "");
    }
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
      case 0x3: res = (a | ~b) >>> 0; if (setFlags) this.logicFlags(res, carry); break; // ORN (MVN when Rn=1111, a=0)
      // Task CL: op 3 was MVN-only (~b), dropping the Rn operand of
      // ORN (89 sites in the S865 census visited stream).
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
      // imm8 (pre/post-indexed) / register-offset family. Task CL:
      // hw0[11:8]=9 selects the sign-extending loads in this family
      // too (assembler ground truth: ldrsb.w r0,[r3,r0,lsl#2] =
      // F913 0020 vs ldrb.w = F813 0020; ldrsh.w = F933 vs ldrh.w =
      // F833) — the hi==9 discrimination was only applied in the
      // imm12 family above, so register-offset LDRSB/LDRSH executed
      // as LDRB/LDRH (an executed site sits in RAM at 0x040019FE).
      kind = [2, hi === 9 ? 3 : 6, 1, hi === 9 ? 7 : 5, 0, 4][mid];
    }
    if (kind < 0) throw new UndefinedInstruction(pc0, hw0, hw1);
    // hw0[11:8]=9 is only the sign-extending loads (mid 1/3 in the
    // imm8/register family, mid 9/B in the imm12 family); the rest
    // of the F9 page is NEON load/store space (Task CL).
    if (hi === 9 && mid !== 1 && mid !== 3 && mid !== 9 && mid !== 0xb) {
      throw new UndefinedInstruction(pc0, hw0, hw1);
    }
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
    if (immFamily && isLoad && rt === 15 && (kind === 6 || kind === 4)) {
      this.lastDecode = kind === 4 ? "pld" : "pli";
      this.cycles += 1; return;
    }
    this.lastDecode = ["str", "strh", "strb", "ldrsb", "ldr", "ldrh", "ldrb", "ldrsh"][kind];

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
    // Every VFP encoding carries coprocessor 10/11 in hw1[11:9]
    // (101x); the rest of the EC..EF space is generic coprocessor
    // (CDP/MCR/MRC/STC/LDC for other coprocessors), which this core
    // does not implement. Task CL: without the gate, literal-pool
    // words (hw1 = 0x0830, an address high half) dispatched as VFP
    // arithmetic instead of failing loud.
    if (((hw1 >> 9) & 0x7) !== 0x5) throw new UndefinedInstruction(pc0, hw0, hw1);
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
      this.lastDecode = isPush ? "vpush" : "vpop";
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
    // VLDM / VSTM general form (Task CL). Encoding space
    // 1110 110P UDWL Rn / Vd 101x imm8 (assembler ground truth:
    // vstmia r0,{s16-s31} = EC80 8A10, vldmia r0! = ECB0,
    // vstmdb r0! = ED20, vldmdb r0! = ED30); VPUSH/VPOP above are
    // the Rn=SP instances. VLDR/VSTR is the P=1,W=0 subspace and
    // VMOV two-register is EC4x/EC5x; everything else in the
    // EC/ED pages is VLDM/VSTM. Previously the whole EC page fell
    // into the VMOV two-register decode below (an executed
    // `vstmia r0, {s16-s31}` at RAM 0x0400029E ran as a VMOV) and
    // the ED-page DB forms fell into VLDR/VSTR.
    if ((hw0 & 0xfe00) === 0xec00 && (hw0 & 0x0120) !== 0x0100 &&
        (hw0 & 0xfff0) !== 0xec40 && (hw0 & 0xfff0) !== 0xec50) {
      const P = (hw0 >> 8) & 1, U = (hw0 >> 7) & 1, W = (hw0 >> 5) & 1, L = (hw0 >> 4) & 1;
      const rn = hw0 & 0xf, imm8 = hw1 & 0xff;
      const count = isDouble ? imm8 / 2 : imm8;
      this.lastDecode = (L ? "vldm" : "vstm") + (U ? "ia" : "db");
      let addr = this.getReg(rn);
      if (!U) addr = (addr - imm8 * 4) >>> 0; // DB: block below Rn (P=1)
      void P;
      let a = addr;
      for (let i = 0; i < count; i++) {
        if (isDouble) {
          if (L) { const lo = this.rd32(a), hi = this.rd32(a + 4); const buf = new ArrayBuffer(8); const uu = new Uint32Array(buf); const ff = new Float64Array(buf); uu[0] = lo; uu[1] = hi; this.setD(vdD + i, ff[0]); }
          else { const [lo, hi] = this.dBits(vdD + i); this.wr32(a, lo); this.wr32(a + 4, hi); }
          a += 8;
        } else {
          if (L) this.setSbits(vdS + i, this.rd32(a));
          else this.wr32(a, this.sBits(vdS + i));
          a += 4;
        }
      }
      if (W) this.setReg(rn, (this.getReg(rn) + (U ? imm8 * 4 : -imm8 * 4)) >>> 0);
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
      this.lastDecode = isLoad ? "vldr" : "vstr";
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
      this.lastDecode = "vmov";
      const toCore = (hw0 >> 8) & 1;
      const rt = (hw1 >> 12) & 0xf, rt2 = (hw1 >> 16) & 0xf; // rt2 sits in hw0 low bits for this encoding
      const rt2b = hw0 & 0xf;
      void rt2;
      const dIdx = vmD;
      if (toCore) { const [lo, hi] = this.dBits(dIdx); this.setReg(rt, lo); this.setReg(rt2b, hi); }
      else { const buf = new ArrayBuffer(8); const uu = new Uint32Array(buf); const ff = new Float64Array(buf); uu[0] = this.getReg(rt); uu[1] = this.getReg(rt2b); this.setD(dIdx, ff[0]); }
      this.cycles += 1; return;
    }
    // VMLA / VMLS / VNMLA / VNMLS (Task CL; assembler ground truth:
    // vmla.f32 s0,s1,s2 = EE00 0A81, vmls = EE00 0AC1, vnmla =
    // EE10 0AC1, vnmls = EE10 0A81). Same EE0x/EE1x pages as VMOV
    // core<->FPU below; hw1 bit4 discriminates (0 here; VMOV
    // core<->FPU carries hw1[6:0] = x0010000).
    // Semantics: VMLA vd += vn*vm, VMLS vd -= vn*vm,
    // VNMLA vd = -(vd + vn*vm), VNMLS vd = vn*vm - vd.
    if (((hw0 & 0xffb0) === 0xee00 || (hw0 & 0xffb0) === 0xee10) && ((hw1 >> 4) & 1) === 0) {
      const neg = (hw0 & 0xffb0) === 0xee10;
      const sub = ((hw1 >> 6) & 1) === 1;
      const name = neg ? (sub ? "vnmla" : "vnmls") : (sub ? "vmls" : "vmla");
      this.lastDecode = name + (isDouble ? ".f64" : ".f32");
      const f = (d: number, n: number, m: number) =>
        name === "vmla" ? d + n * m : name === "vmls" ? d - n * m : name === "vnmla" ? -(d + n * m) : n * m - d;
      if (isDouble) this.setD(vdD, f(this.getD(vdD), this.getD(vnD), this.getD(vmD)));
      else this.s[vdS] = Math.fround(f(this.s[vdS], this.s[vnS], this.s[vmS]));
      this.cycles += 1; return;
    }
    // VMOV single core<->FPU (EE0x = to FPU, EE1x = to core). The
    // direction is hw0 bit4 (the page bit itself); bit8 is 0 in both
    // encodings, so reading it as the direction made `vmov r0, s15`
    // (EE17) overwrite s15 with r0 instead of loading r0 (Task AH3).
    if ((hw0 & 0xfff0) === 0xee00 || (hw0 & 0xfff0) === 0xee10) {
      this.lastDecode = "vmov";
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
      // VNMUL is the VMUL page with hw1 bit6 set (assembler:
      // vmul.f32 s0,s19,s19 = EE29 0AA9, vnmul = EE29 0AE9);
      // Task CL: it executed as VMUL (11 sites in S865).
      const isNmul = arith === 0xee20 && ((hw1 >> 6) & 1) === 1;
      this.lastDecode = (arith === 0xee80 ? "vdiv" : arith === 0xee30 ? (isSub ? "vsub" : "vadd") : isNmul ? "vnmul" : "vmul") + (isDouble ? ".f64" : ".f32");
      if (isDouble) {
        const x = this.getD(vnD), y = this.getD(vmD);
        this.setD(vdD, arith === 0xee80 ? x / y : isSub ? x - y : arith === 0xee30 ? x + y : isNmul ? -(x * y) : x * y);
      } else {
        const x = this.s[vnS], y = this.s[vmS];
        const res = arith === 0xee80 ? x / y : isSub ? x - y : arith === 0xee30 ? x + y : isNmul ? -(x * y) : x * y;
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
      this.lastDecode = ((hw1 >> 7) & 1) === 1 ? "vcvt.f32.s32" : "vcvt.f32.u32";
      const bits = this.sBits(vmS);
      this.s[vdS] = Math.fround(((hw1 >> 7) & 1) === 1 ? (bits | 0) : (bits >>> 0));
      this.cycles += 1; return;
    }
    if (((hw0 & 0xffbf) === 0xeebc || (hw0 & 0xffbf) === 0xeebd) && !isDouble) {
      this.lastDecode = (hw0 & 0xffbf) === 0xeebd ? "vcvt.s32.f32" : "vcvt.u32.f32";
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
    // Task CL: hw0 bit0 selects the compare-with-zero form
    // (assembler ground truth: vcmp.f32 s0,s1 = EEB4 0A60,
    // vcmp.f32 s0,#0 = EEB5 0A40, vcmpe.f32 s0,#0 = EEB5 0AC0);
    // only the register form was matched, so every #0 compare
    // threw UndefinedInstruction (17 sites in the S865 census
    // visited stream).
    if ((hw0 & 0xffbe) === 0xeeb4) {
      this.lastDecode = (((hw1 >> 7) & 1) === 1 ? "vcmpe" : "vcmp") + (isDouble ? ".f64" : ".f32");
      const withReg = (hw0 & 1) === 0;
      let cmp: number;
      if (isDouble) { const x = this.getD(vdD), y = withReg ? this.getD(vmD) : 0; cmp = Number.isNaN(x) || Number.isNaN(y) ? 2 : x < y ? -1 : x > y ? 1 : 0; }
      else { const x = this.s[vdS], y = withReg ? this.s[vmS] : 0; cmp = Number.isNaN(x) || Number.isNaN(y) ? 2 : x < y ? -1 : x > y ? 1 : 0; }
      this.fpscrN = cmp === -1 || cmp === 2; this.fpscrZ = cmp === 0; this.fpscrC = cmp === 1 || cmp === 0; this.fpscrV = cmp === 2;
      this.cycles += 1; return;
    }
    // VMRS / VMSR (assembler: vmrs r0,fpscr = EEF1 0A10, vmsr
    // fpscr,r0 = EEE1 0A10). Task CL: the VMRS match was hw0 alone,
    // so VNEG with an odd destination (EEF1 5A65) executed as VMRS;
    // the hw1[11:0]=0xA10 template discriminates. VMSR was not
    // implemented (it fell into the VFMA page).
    if (hw0 === 0xeee1 && (hw1 & 0xfff) === 0xa10) {
      this.lastDecode = "vmsr";
      const rt = (hw1 >> 12) & 0xf;
      const v = this.getReg(rt);
      this.fpscrN = !!(v & 0x80000000); this.fpscrZ = !!(v & 0x40000000);
      this.fpscrC = !!(v & 0x20000000); this.fpscrV = !!(v & 0x10000000);
      this.cycles += 1; return;
    }
    if (hw0 === 0xeef1 && (hw1 & 0xfff) === 0xa10) {
      this.lastDecode = "vmrs";
      const rt = (hw1 >> 12) & 0xf;
      if (rt === 15) { this.n = this.fpscrN; this.z = this.fpscrZ; this.c = this.fpscrC; this.v = this.fpscrV; }
      else this.setReg(rt, (this.fpscrN ? 0x80000000 : 0) | (this.fpscrZ ? 0x40000000 : 0) | (this.fpscrC ? 0x20000000 : 0) | (this.fpscrV ? 0x10000000 : 0));
      this.cycles += 1; return;
    }
    // VMOV immediate / VCVT float<->float (Task CL; assembler
    // ground truth: vmov.f32 s16,#1.0 = EEB7 8A00, vmov.f32
    // s15,#0.5 = EEF6 7A00, vmov.f64 d8,#1.0 = EEB7 8B00,
    // vcvt.f32.f64 s0,d0 = EEB7 0BC0, vcvt.f64.f32 d0,s0 =
    // EEB7 0AC0). Page hw0&0xFFB0 = 0xEEB0 with hw1[11:8] = 101x;
    // hw1[7:6] = 11 is the VCVT form (sz selects direction), else
    // VMOV with imm8 = hw0[3:0]:hw1[3:0] expanded by the VFP
    // immediate rule (verified against Capstone for all 256 imm8
    // values). 34 VMOV-immediate sites in the S865 census visited
    // stream threw UndefinedInstruction.
    if ((hw0 & 0xffbf) === 0xeeb7 && ((hw1 >> 6) & 0x3) === 0x3) {
      if (isDouble) { // vcvt.f32.f64: Vd single, source Vm double
        this.lastDecode = "vcvt.f32.f64";
        this.s[vdS] = Math.fround(this.getD(vmD));
      } else { // vcvt.f64.f32: Vd double, source Vm single
        this.lastDecode = "vcvt.f64.f32";
        this.setD(vdD, this.s[vmS]);
      }
      this.cycles += 1; return;
    }
    if ((hw0 & 0xffb0) === 0xeeb0 && ((hw1 >> 9) & 0x7) === 0x5 && ((hw1 >> 4) & 0xf) === 0) {
      // hw1[7:4]=0000 discriminates from the VMOV-register group
      // below, whose hw1 bit6 is always 1.
      const imm8 = ((hw0 & 0xf) << 4) | (hw1 & 0xf);
      const sign = (imm8 >> 7) & 1;
      this.lastDecode = "vmov" + (isDouble ? ".f64" : ".f32");
      if (isDouble) {
        const exp = (((imm8 >> 6) & 1) ? 0x3fc : 0x400) | ((imm8 >> 4) & 0x3);
        const buf = new ArrayBuffer(8); const uu = new Uint32Array(buf); const ff = new Float64Array(buf);
        uu[1] = ((sign << 31) | (exp << 20) | ((imm8 & 0xf) << 16)) >>> 0; uu[0] = 0;
        this.setD(vdD, ff[0]);
      } else {
        const exp = (((imm8 >> 6) & 1) ? 0x7c : 0x80) | ((imm8 >> 4) & 0x3);
        this.setSbits(vdS, ((sign << 31) | (exp << 23) | ((imm8 & 0xf) << 19)) >>> 0);
      }
      this.cycles += 1; return;
    }
    // VMOV register / VABS / VNEG / VSQRT (Task CL; assembler
    // ground truth: vmov.f32 s16,s14 = EEB0 8A47, vmov.f64 d8,d7 =
    // EEB0 8B47, vabs.f32 s12,s12 = EEB0 6AC6, vneg.f32 s12,s12 =
    // EEB1 6A46, vsqrt.f32 s0,s0 = EEB1 0AC0). Page hw0&0xFFBE =
    // 0xEEB0 with hw1[11:8] = 101x (sz in bit8); the operation is
    // hw0 bit0 : hw1 bit7 (00 VMOV, 01 VABS, 10 VNEG, 11 VSQRT)
    // and the source is the Vm field. None was implemented: 119
    // VMOV.F32 sites alone in the S865 census visited stream, in
    // coherent float code.
    if ((hw0 & 0xffbe) === 0xeeb0 && ((hw1 >> 9) & 0x7) === 0x5 && ((hw1 >> 6) & 0x1) === 1 && ((hw1 >> 4) & 0x1) === 0) {
      const op = ((hw0 & 1) << 1) | ((hw1 >> 7) & 1);
      this.lastDecode = ["vmov", "vabs", "vneg", "vsqrt"][op] + (isDouble ? ".f64" : ".f32");
      if (isDouble) {
        const x = this.getD(vmD);
        this.setD(vdD, op === 0 ? x : op === 1 ? Math.abs(x) : op === 2 ? -x : Math.sqrt(x));
      } else {
        const x = this.s[vmS];
        this.s[vdS] = op === 0 ? x : Math.fround(op === 1 ? Math.abs(x) : op === 2 ? -x : Math.sqrt(x));
      }
      this.cycles += 1; return;
    }
    // VFMA / VFMS / VFNMA / VFNMS (Task CL; assembler ground truth:
    // vfma.f32 s0,s22,s15 = EEAB 0A27, vfms.f32 s1,s15,s22 =
    // EEE7 0ACB, vfnma.f32 s0,s1,s2 = EE90 0AC1, vfnms.f32
    // s14,s0,s11 = EE90 7A25; double forms on the same pages with
    // sz set). Page hw0&0xFFB0 = 0xEEA0 is VFMA (hw1 bit6=0) /
    // VFMS (bit6=1); 0xEE90 is VFNMS (bit6=0) / VFNMA (bit6=1).
    // Semantics oracle-checked against Unicorn (vd=10, vn*vm=6:
    // VFMA 16, VFMS 4, VFNMA -16, VFNMS -4). The single-precision
    // product is exact in binary64, so fround(vd +/- vn*vm) in
    // binary64 is the fused result except for a possible double
    // rounding when the exact sum sits within one binary64 ulp of
    // a binary32 rounding boundary — the same class of FP
    // approximation the rest of this file carries.
    if (arith === 0xeea0 || arith === 0xee90) {
      const sub = ((hw1 >> 6) & 1) === 1;
      const name = arith === 0xeea0 ? (sub ? "vfms" : "vfma") : (sub ? "vfnma" : "vfnms");
      this.lastDecode = name + (isDouble ? ".f64" : ".f32");
      const fma = (d: number, n: number, m: number) =>
        name === "vfma" ? d + n * m : name === "vfms" ? d - n * m : name === "vfnma" ? -(d + n * m) : n * m - d;
      if (isDouble) this.setD(vdD, fma(this.getD(vdD), this.getD(vnD), this.getD(vmD)));
      else this.s[vdS] = Math.fround(fma(this.s[vdS], this.s[vnS], this.s[vmS]));
      this.cycles += 1; return;
    }
    // VCVT fixed-point (Task CL; assembler ground truth:
    // vcvt.s32.f32 s15,s15,#9 = EEFE 7AEB, vcvt.f32.s32 = EEFA,
    // vcvt.u32.f32 = EEFF, vcvt.f32.u32 = EEFB, hw0 bit6 = vdS
    // low bit as above). In-place only (the assembler rejects
    // distinct source/destination): imm5 = hw1[3:0]<<1 | hw1[5],
    // fbits = 32 - imm5, hw1[7:6] = 11 template. One site in the
    // S865 census visited stream; implemented because the encoding
    // is fully fitted, not because a trajectory needs it yet.
    if (((hw0 & 0xffbf) === 0xeeba || (hw0 & 0xffbf) === 0xeebb ||
         (hw0 & 0xffbf) === 0xeebe || (hw0 & 0xffbf) === 0xeebf) && !isDouble) {
      const page = hw0 & 0xffbf;
      const toInt = page === 0xeebe || page === 0xeebf;
      const signed = page === 0xeeba || page === 0xeebe;
      this.lastDecode = toInt ? (signed ? "vcvt.s32.f32" : "vcvt.u32.f32")
                              : (signed ? "vcvt.f32.s32" : "vcvt.f32.u32");
      const fbits = 32 - (((hw1 & 0xf) << 1) | ((hw1 >> 5) & 1));
      const scale = 2 ** fbits;
      if (toInt) {
        const x = this.s[vdS] * scale;
        let v = Number.isNaN(x) ? 0 : Math.trunc(x);
        v = signed ? Math.max(-2147483648, Math.min(2147483647, v))
                   : Math.max(0, Math.min(4294967295, v));
        this.setSbits(vdS, v >>> 0);
      } else {
        const bits = this.sBits(vdS);
        this.s[vdS] = Math.fround((signed ? (bits | 0) : (bits >>> 0)) / scale);
      }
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
