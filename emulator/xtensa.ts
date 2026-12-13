/**
 * Route E Xtensa interpreter — DSP execution phase 1 (emulator/xtensa.ts).
 *
 * A hand-written interpreter for the Tensilica Xtensa base ISA as used by
 * the AB1571AM DSP0 firmware. The DSP census (dsp-emu/census/CENSUS.md)
 * proved the firmware contains ZERO HiFi AE instructions, so the whole
 * execution surface is the base ISA: 228 mnemonics in the census tranches
 * (dsp-emu/census/tables/tranches.tsv). Decode patterns and semantics
 * follow Ghidra 11.4.2's Xtensa Sleigh language definition (the semantics
 * reference for the differential harness), reconciled with Capstone 6
 * where Ghidra's language is silent (the FP Newton-step encodings
 * divn.s/maddn.s, which Ghidra does not model at all).
 *
 * Fail-faithful rules (docs/fault-model.md):
 *  - An instruction that decodes but is not implemented here FAULTS
 *    (XtensaFault, kind "unimplemented") — it never silently NOPs.
 *    This covers the tranche-8/10/11 residue that phase 1 deliberately
 *    leaves as stubs: TLB maintenance, RER/WER external registers,
 *    exception returns, WAITI/SYSCALL, FLIX, CUST0/CUST1, and the
 *    unidentified density encodings (decoded as `dens?`, length 2 —
 *    the length is architectural — and faulted on execution).
 *  - Cache-maintenance and synchronisation instructions (MEMW, ISYNC,
 *    the DHI/IPF family, …) have no architectural state in this model;
 *    they execute as documented no-ops, exactly as the Sleigh pcodeops
 *    (memw(), isync(), …) are no-ops in the reference.
 *  - Data accesses to unmapped memory fault; unaligned word/halfword
 *    accesses fault (the config has no unaligned-load/store option in
 *    use by the ANC path).
 *
 * Windowed ABI: a 64-entry physical address-register file with
 * WindowBase rotation, matching the Sleigh model (CALLn writes the
 * encoded return address into a[n] and sets PS.CALLINC; ENTRY rotates
 * by CALLINC*4 and derives the callee stack pointer from the caller's
 * a1; RETW rotates back by the amount encoded in the return address).
 * NUM_AREGS 32 vs 64 is not decidable from the census; 64 is modelled
 * and the difference only matters for call depths that overflow 32
 * registers, which the window-overflow exception path would spill —
 * window overflow/underflow exceptions are NOT modelled (documented).
 *
 * Cycle model: per-mnemonic-class MODELLED costs (see
 * XTENSA_CYCLE_MODEL below and docs/timing-model.md §5). These are
 * estimates in the DSP's own clock domain, not silicon measurements.
 */
import type { EmulatorCore, CoreStatus } from "./core";

// ---------------------------------------------------------------- faults

export type XtensaFaultKind = "bus" | "usage" | "illegal" | "unimplemented" | "break";

export class XtensaFault extends Error {
  kind: XtensaFaultKind;
  pc: number;
  addr: number | null;
  mnemonic: string | null;
  constructor(kind: XtensaFaultKind, pc: number, msg: string, addr: number | null = null, mnemonic: string | null = null) {
    super(msg);
    this.kind = kind;
    this.pc = pc;
    this.addr = addr;
    this.mnemonic = mnemonic;
  }
}

// ---------------------------------------------------------------- memory

export interface XtensaMemory {
  read(addr: number, size: 1 | 2 | 4): number;
  write(addr: number, size: 1 | 2 | 4, value: number): void;
}

const PAGE_BITS = 12;
const PAGE_SIZE = 1 << PAGE_BITS;

/**
 * Sparse paged memory for the standalone core / function harness.
 * Pages are allocated on write (or by loadBytes/mapZero); reads of
 * never-allocated pages fault, like unmapped space on hardware.
 * External ranges (e.g. the SoC's shared DSP SYSRAM window) can be
 * registered and take precedence over local pages.
 */
export class XtensaSparseMemory implements XtensaMemory {
  private pages = new Map<number, Uint8Array>();
  private external: { base: number; size: number; mem: XtensaMemory }[] = [];

  addExternal(base: number, size: number, mem: XtensaMemory): void {
    this.external.push({ base: base >>> 0, size, mem });
  }

  private ext(addr: number): { mem: XtensaMemory; addr: number } | null {
    for (const e of this.external) {
      if (addr >= e.base && addr < e.base + e.size) return { mem: e.mem, addr };
    }
    return null;
  }

  private page(addr: number, create: boolean): Uint8Array | null {
    const idx = Math.floor(addr / PAGE_SIZE);
    let p = this.pages.get(idx);
    if (!p && create) {
      p = new Uint8Array(PAGE_SIZE);
      this.pages.set(idx, p);
    }
    return p ?? null;
  }

  loadBytes(base: number, bytes: Uint8Array): void {
    for (let i = 0; i < bytes.length; i++) {
      const p = this.page(base + i, true)!;
      p[(base + i) % PAGE_SIZE] = bytes[i];
    }
  }

  mapZero(base: number, size: number): void {
    for (let a = base; a < base + size; a += PAGE_SIZE) this.page(a, true);
  }

  private byteRead(addr: number): number {
    const p = this.page(addr, false);
    if (!p) throw new XtensaFault("bus", 0, `Xtensa read from unmapped address 0x${addr.toString(16)}`, addr);
    return p[addr % PAGE_SIZE];
  }

  private byteWrite(addr: number, v: number): void {
    const p = this.page(addr, true)!;
    p[addr % PAGE_SIZE] = v & 0xff;
  }

  read(addr: number, size: 1 | 2 | 4): number {
    addr = addr >>> 0;
    const e = this.ext(addr);
    if (e) return e.mem.read(addr, size);
    let v = 0;
    for (let i = 0; i < size; i++) v |= this.byteRead(addr + i) << (8 * i);
    return v >>> 0;
  }

  write(addr: number, size: 1 | 2 | 4, value: number): void {
    addr = addr >>> 0;
    const e = this.ext(addr);
    if (e) { e.mem.write(addr, size, value); return; }
    for (let i = 0; i < size; i++) this.byteWrite(addr + i, (value >>> (8 * i)) & 0xff);
  }

  /** Raw byte dump for tests/harness diffs; faults on unmapped pages. */
  readBytes(addr: number, len: number): Uint8Array {
    const out = new Uint8Array(len);
    for (let i = 0; i < len; i++) out[i] = this.byteRead(addr + i);
    return out;
  }
}

/**
 * Load an Xtensa ELF module (the DSP0 DSOs) into memory at
 * `bias + p_vaddr` for each PT_LOAD segment. The census Ghidra space
 * for DSO n is 0x10000 + vaddr, so callers pass bias = 0x10000.
 */
export function loadXtensaElf(mem: XtensaSparseMemory, elf: Uint8Array, bias: number): void {
  const dv = new DataView(elf.buffer, elf.byteOffset, elf.byteLength);
  if (dv.getUint32(0, false) !== 0x7f454c46) throw new Error("not an ELF file");
  const phoff = dv.getUint32(28, true);
  const phentsize = dv.getUint16(42, true);
  const phnum = dv.getUint16(44, true);
  for (let i = 0; i < phnum; i++) {
    const o = phoff + i * phentsize;
    if (dv.getUint32(o, true) !== 1) continue; // PT_LOAD
    const off = dv.getUint32(o + 4, true);
    const vaddr = dv.getUint32(o + 8, true);
    const filesz = dv.getUint32(o + 16, true);
    const memsz = dv.getUint32(o + 20, true);
    mem.loadBytes((bias + vaddr) >>> 0, elf.subarray(off, off + filesz));
    if (memsz > filesz) mem.mapZero((bias + vaddr + filesz) >>> 0, memsz - filesz);
  }
}

// ---------------------------------------------------------------- cycles

/**
 * MODELLED per-class cycle costs (DSP clock domain). Everything not
 * listed costs 1. These are engineering estimates for a single-issue
 * in-order Xtensa with single-cycle SRAM: loads/stores pay one extra
 * cycle of address/result latency, the iterative divider is charged a
 * flat 14, FP ops pay the short FP pipeline latency. They are NOT
 * silicon measurements — see docs/timing-model.md §5 for grading.
 */
export const XTENSA_CYCLE_MODEL: Record<string, number> = {
  // loads / stores / literal loads: 2
  l32r: 2, l8ui: 2, l16ui: 2, l16si: 2, l32i: 2, "l32i.n": 2, l32ai: 2, l32e: 2,
  s8i: 2, s16i: 2, s32i: 2, "s32i.n": 2, s32e: 2, s32c1i: 2, s32ri: 2,
  lsi: 2, lsiu: 2, ssi: 2, ssiu: 2, lsx: 2, lsxu: 2, ssx: 2, ssxu: 2,
  ldinc: 2, lddec: 2,
  // multiply / MAC16: 2
  mull: 2, muluh: 2, mulsh: 2, mul16s: 2, mul16u: 2,
  // divide / remainder (iterative, data-dependent on hardware): 14
  quou: 14, quos: 14, remu: 14, rems: 14,
  // window rotate on entry/return: 2
  entry: 2, retw: 2, "retw.n": 2,
  // FP arithmetic / conversion / comparison: 3 (loads/stores stay 2)
  "add.s": 3, "sub.s": 3, "mul.s": 3, "madd.s": 3, "msub.s": 3,
  "mov.s": 3, "abs.s": 3, "neg.s": 3, "float.s": 3, "ufloat.s": 3,
  "round.s": 3, "trunc.s": 3, "floor.s": 3, "ceil.s": 3, "utrunc.s": 3,
  "oeq.s": 3, "ole.s": 3, "olt.s": 3, "ueq.s": 3, "ule.s": 3, "ult.s": 3, "un.s": 3,
  "moveqz.s": 3, "movnez.s": 3, "movltz.s": 3, "movgez.s": 3, "movf.s": 3, "movt.s": 3,
};

export function xtensaCycleCost(mnemonic: string): number {
  const c = XTENSA_CYCLE_MODEL[mnemonic];
  if (c !== undefined) return c;
  if (mnemonic.startsWith("mul.") || mnemonic.startsWith("mula.") || mnemonic.startsWith("umul.")) return 2;
  return 1;
}

// ---------------------------------------------------------------- decode

export interface XtensaInstruction {
  addr: number;
  size: number;
  raw: number;
  mnemonic: string;
  /** Destination / ar field (bits 12-15); MAC: load-destination M register. */
  r: number;
  /** Source / as field (bits 8-11). */
  s: number;
  /** Third operand / at field (bits 4-7). */
  t: number;
  /** Immediate (already sign/width adjusted per the Sleigh operand rules). */
  imm: number;
  /** Absolute branch/call target for control instructions, else 0. */
  target: number;
  /** L32R: absolute literal-pool address. MAC: load post-adjust (-4/0/+4). */
  literalAddress: number;
  /** SR number for rsr/wsr/xsr; MAC: operand-family code (0 aa, 1 ad, 2 da, 3 dd). */
  sr: number;
}

function sext(v: number, bits: number): number {
  const shift = 32 - bits;
  return (v << shift) >> shift;
}

const B4CONST = [-1, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 16, 32, 64, 128, 256];
const B4CONSTU = [0x8000, 0x1000, 2, 3, 4, 5, 6, 7, 8, 10, 12, 16, 32, 64, 128, 256];

const CACHE_OPS = new Set([
  "dpfr", "dpfw", "dpfro", "dpfwo", "dpfl", "dhwb", "dhwbi", "dhi", "dii",
  "dhu", "diu", "diwb", "diwbi", "ipf", "ipfl", "ihi", "ihu", "iiu", "iii",
]);
const SYNC_OPS = new Set(["isync", "rsync", "esync", "dsync", "memw", "extw", "excw"]);

// SR numbers (Ghidra xtensaMain.sinc attach table).
export const SR = {
  LBEG: 0, LEND: 1, LCOUNT: 2, SAR: 3, BR: 4, LITBASE: 5, SCOMPARE1: 12,
  ACCLO: 16, ACCHI: 17, M0: 32, WINDOWBASE: 72, WINDOWSTART: 73,
  PS: 230, CCOUNT: 234,
} as const;

// ---------------------------------------------------------------- core

export interface XtensaCallRecord {
  target: number;
  args: number[];
  returnValue: number | null;
  stubbed: boolean;
}

export type XtensaCallStub = (core: XtensaCore, args: number[]) => number | void;

export interface XtensaRunResult {
  status: string;
  returnValue: number | null;
  cycles: number;
  instructions: number;
  faultInfo: string | null;
  calls: XtensaCallRecord[];
}

export interface XtensaRunOptions {
  maxInstructions?: number;
  stackTop?: number;
  returnTrap?: number;
  callMode?: "call8" | "call0";
}

const FAULT_STUB_MNEMONICS = new Set([
  "dens?", "flix", "cust0", "cust1", "unknown", "ill", "ill.n",
  "divn.s", "maddn.s", "rer", "wer", "waiti", "syscall", "simcall",
  "rfe", "rfi", "rfde", "rfme", "rfue", "rfwo", "rfwu",
  "pdtlb", "pitlb", "rdtlb0", "rdtlb1", "ritlb0", "ritlb1",
  "idtlb", "iitlb", "wdtlb", "witlb",
]);

export class XtensaCore implements EmulatorCore {
  readonly id = "dsp0-xtensa";
  readonly clockHz: number;
  readonly memory: XtensaSparseMemory;
  /** Physical address registers (64 entries; logical aN = AR[(WB+N) mod 64]). */
  arPhys = new Uint32Array(64);
  fr = new Uint32Array(16);
  br = new Uint8Array(16);
  sr = new Uint32Array(256);
  ur = new Uint32Array(256);
  pc = 0;
  cycles = 0;
  instructions = 0;
  halted: string | null = null;
  faultInfo: string | null = null;
  lastFault: XtensaFault | null = null;
  returnTrap = 0x0f000000;
  lastReturnValue: number | null = null;
  callStubs = new Map<number, XtensaCallStub>();
  callLog: XtensaCallRecord[] = [];
  loopArmed = false;
  private fview = new DataView(new ArrayBuffer(4));

  constructor(clockHz = 416_000_000, memory?: XtensaSparseMemory) {
    this.clockHz = clockHz;
    this.memory = memory ?? new XtensaSparseMemory();
    // Default standalone RAM: covers the DSP SYSRAM window, the ANC
    // state structs and a stack at the top of the modelled 2 MiB window.
    this.memory.mapZero(0x04000000, 0x800000);
    this.memory.mapZero(0x06000000, 0x200000);
    this.reset();
  }

  // ---- image loading -------------------------------------------------

  /** Load the DSP0 segment at file-offset base 0 plus its runtime views. */
  loadSegment(bytes: Uint8Array): void {
    this.memory.loadBytes(0, bytes);
    // Runtime address views proven by L32R string-xref counting
    // (dsp-emu/docs/anc-control-path.md). Order matters: the +0x08014000
    // view is checked first for fetches/data in the alias ranges.
    this.memory.loadBytes(0x08014000, bytes);
    this.memory.loadBytes(0x08010000, bytes);
    this.memory.loadBytes(0x841f0000, bytes);
  }

  registerCallStub(target: number, stub: XtensaCallStub): void {
    this.callStubs.set(target >>> 0, stub);
  }

  // ---- register access ----------------------------------------------

  private phys(i: number): number {
    return (this.sr[SR.WINDOWBASE] + i) & 63;
  }

  A(i: number): number {
    return this.arPhys[this.phys(i)];
  }

  setA(i: number, v: number): void {
    this.arPhys[this.phys(i)] = v >>> 0;
  }

  /** Logical a0..a15 snapshot in the current window (harness/diff use). */
  logicalRegisters(): number[] {
    const out: number[] = [];
    for (let i = 0; i < 16; i++) out.push(this.A(i));
    return out;
  }

  F(i: number): number {
    this.fview.setUint32(0, this.fr[i & 15], true);
    return this.fview.getFloat32(0, true);
  }

  setF(i: number, v: number): void {
    this.fview.setFloat32(0, v, true);
    this.fr[i & 15] = this.fview.getUint32(0, true);
  }

  setFBits(i: number, bits: number): void {
    this.fr[i & 15] = bits >>> 0;
  }

  B(i: number): boolean {
    return this.br[i & 15] !== 0;
  }

  setB(i: number, v: boolean): void {
    this.br[i & 15] = v ? 1 : 0;
  }

  getSR(n: number): number {
    n &= 0xff;
    if (n === SR.CCOUNT) return this.cycles >>> 0;
    if (n === SR.BR) {
      let v = 0;
      for (let i = 0; i < 16; i++) if (this.br[i]) v |= 1 << i;
      return v >>> 0;
    }
    return this.sr[n];
  }

  setSR(n: number, v: number): void {
    n &= 0xff;
    v = v >>> 0;
    if (n === SR.BR) {
      for (let i = 0; i < 16; i++) this.br[i] = (v >>> i) & 1;
      return;
    }
    if (n === SR.WINDOWBASE) { this.sr[n] = v & 63; return; }
    this.sr[n] = v;
  }

  private getAcc(): bigint {
    return (BigInt(this.sr[SR.ACCHI]) << 32n) | BigInt(this.sr[SR.ACCLO]);
  }

  private setAcc(v: bigint): void {
    const m = (1n << 64n) - 1n;
    const u = v & m;
    this.sr[SR.ACCLO] = Number(u & 0xffffffffn);
    this.sr[SR.ACCHI] = Number((u >> 32n) & 0xffffffffn);
  }

  private psCallInc(): number {
    return (this.sr[SR.PS] >>> 12) & 3;
  }

  private setPsCallInc(ci: number): void {
    this.sr[SR.PS] = ((this.sr[SR.PS] & ~(3 << 12)) | ((ci & 3) << 12)) >>> 0;
  }

  // ---- memory --------------------------------------------------------

  private load(addr: number, size: 1 | 2 | 4): number {
    addr = addr >>> 0;
    if (size > 1 && addr % size !== 0) {
      throw new XtensaFault("usage", this.pc, `Unaligned ${size}-byte load at 0x${addr.toString(16)}`, addr);
    }
    return this.memory.read(addr, size);
  }

  private store(addr: number, size: 1 | 2 | 4, v: number): void {
    addr = addr >>> 0;
    if (size > 1 && addr % size !== 0) {
      throw new XtensaFault("usage", this.pc, `Unaligned ${size}-byte store at 0x${addr.toString(16)}`, addr);
    }
    this.memory.write(addr, size, v);
  }

  // ---- lifecycle -----------------------------------------------------

  reset(): void {
    this.arPhys.fill(0);
    this.fr.fill(0);
    this.br.fill(0);
    this.sr.fill(0);
    this.ur.fill(0);
    this.sr[SR.PS] = 0x4000; // WOE (window overflow enabled) bit
    this.sr[SR.WINDOWSTART] = 1;
    this.pc = 0;
    this.cycles = 0;
    this.instructions = 0;
    this.halted = null;
    this.faultInfo = null;
    this.lastFault = null;
    this.lastReturnValue = null;
    this.callLog = [];
    this.loopArmed = false;
  }

  status(): CoreStatus {
    return {
      pc: this.pc,
      cycles: this.cycles,
      instructions: this.instructions,
      halted: this.halted,
      faultInfo: this.faultInfo,
    };
  }

  // ---- decode ----------------------------------------------------------

  decodeAt(addr: number): XtensaInstruction {
    const pc = addr >>> 0;
    const w16 = this.memory.read(pc, 2);
    const op0 = w16 & 0xf;
    const ins: XtensaInstruction = {
      addr: pc, size: 3, raw: w16, mnemonic: "unknown",
      r: (w16 >> 12) & 15, s: (w16 >> 8) & 15, t: (w16 >> 4) & 15,
      imm: 0, target: 0, literalAddress: 0, sr: 0,
    };

    // Narrow (density) instructions: op0 in 8..D, always 16-bit.
    if (op0 >= 0x8 && op0 <= 0xd) {
      ins.size = 2;
      const nr = ins.r, ns = ins.s, nt = ins.t;
      switch (op0) {
        case 0x8: ins.mnemonic = "l32i.n"; ins.imm = nr << 2; break;
        case 0x9: ins.mnemonic = "s32i.n"; ins.imm = nr << 2; break;
        case 0xa: ins.mnemonic = "add.n"; break;
        case 0xb: ins.mnemonic = "addi.n"; ins.imm = nt === 0 ? -1 : nt; break;
        case 0xc: {
          const u2 = (w16 >> 6) & 3;
          if (((w16 >> 7) & 1) === 0) {
            ins.mnemonic = "movi.n";
            const s3 = (w16 >> 4) & 7;
            let raw = ((s3 & 7) << 4) | (nr & 15);
            if (((s3 >> 2) & 1) === 1 && ((s3 >> 1) & 1) === 1) raw |= 0x80;
            ins.imm = sext(raw, 8);
          } else if (u2 === 2 || u2 === 3) {
            ins.mnemonic = u2 === 2 ? "beqz.n" : "bnez.n";
            ins.target = (pc + (((nt & 3) << 4) | nr) + 4) >>> 0;
          } else {
            ins.mnemonic = "dens?";
          }
          break;
        }
        case 0xd: {
          if (nr === 0) { ins.mnemonic = "mov.n"; break; }
          if (nr === 15 && nt === 2) { ins.mnemonic = "break.n"; ins.imm = ns; break; }
          if (nr === 15 && ns === 0) {
            if (nt === 0) ins.mnemonic = "ret.n";
            else if (nt === 1) ins.mnemonic = "retw.n";
            else if (nt === 3) ins.mnemonic = "nop.n";
            else if (nt === 6) ins.mnemonic = "ill.n";
            else ins.mnemonic = "dens?";
          } else {
            ins.mnemonic = "dens?";
          }
          break;
        }
      }
      return ins;
    }

    if (op0 === 0xe) { ins.mnemonic = "flix"; return ins; }
    if (op0 === 0xf) { ins.mnemonic = "ill"; return ins; }

    const w = w16 | (this.memory.read(pc + 2, 1) << 16);
    ins.raw = w;
    const r = (w >> 12) & 15, s = (w >> 8) & 15, t = (w >> 4) & 15;
    const op1 = (w >> 16) & 15, op2 = (w >> 20) & 15;
    const imm8u = (w >> 16) & 0xff;
    const imm8s = sext(imm8u, 8);
    const imm12s = sext((w >> 12) & 0xfff, 12);
    const imm18s = sext((w >> 6) & 0x3ffff, 18);
    ins.r = r; ins.s = s; ins.t = t;

    switch (op0) {
      case 0x1: { // L32R
        ins.mnemonic = "l32r";
        const off = (((w >> 8) & 0xffff) | 0xffff0000) << 2;
        ins.literalAddress = (((pc + 3) & ~3) + (off | 0)) >>> 0;
        break;
      }
      case 0x5: { // CALLn direct
        const ci = (w >> 4) & 3;
        ins.mnemonic = ["call0", "call4", "call8", "call12"][ci];
        ins.imm = ci * 4;
        ins.target = (((pc & ~3) + (imm18s << 2) + 4)) >>> 0;
        break;
      }
      case 0x6: { // control / entry / branches with 12-18 bit offsets
        const b45 = (w >> 4) & 3, b67 = (w >> 6) & 3;
        if (b45 === 3 && b67 === 0) {
          ins.mnemonic = "entry"; ins.imm = ((w >> 12) & 0xfff) << 3;
        } else if (b45 === 0) {
          ins.mnemonic = "j"; ins.target = (pc + imm18s + 4) >>> 0;
        } else if (b45 === 1) {
          ins.mnemonic = ["beqz", "bnez", "bltz", "bgez"][b67];
          ins.target = (pc + imm12s + 4) >>> 0;
        } else if (b45 === 2) {
          ins.mnemonic = ["beqi", "bnei", "blti", "bgei"][b67];
          ins.imm = B4CONST[r];
          ins.target = (pc + imm8s + 4) >>> 0;
        } else {
          // b45 === 3, b67 !== 0: loops / boolean branches / unsigned imm branches
          if (t === 7 && (r === 8 || r === 9 || r === 10)) {
            ins.mnemonic = r === 8 ? "loop" : r === 9 ? "loopnez" : "loopgtz";
            ins.target = (pc + imm8u + 4) >>> 0;
          } else if (t === 7 && r === 0) {
            ins.mnemonic = "bf"; ins.target = (pc + imm8s + 4) >>> 0;
          } else if (t === 7 && r === 1) {
            ins.mnemonic = "bt"; ins.target = (pc + imm8s + 4) >>> 0;
          } else if (b67 === 2) {
            ins.mnemonic = "bltui"; ins.imm = B4CONSTU[r]; ins.target = (pc + imm8s + 4) >>> 0;
          } else if (b67 === 3) {
            ins.mnemonic = "bgeui"; ins.imm = B4CONSTU[r]; ins.target = (pc + imm8s + 4) >>> 0;
          }
        }
        break;
      }
      case 0x7: { // register branches, 8-bit offset
        ins.target = (pc + imm8s + 4) >>> 0;
        const hi3 = (w >> 13) & 7;
        if (hi3 === 3) { ins.mnemonic = "bbci"; ins.imm = (((w >> 12) & 1) << 4) | t; }
        else if (hi3 === 7) { ins.mnemonic = "bbsi"; ins.imm = (((w >> 12) & 1) << 4) | t; }
        else {
          const names: Record<number, string> = {
            0: "bnone", 1: "beq", 2: "blt", 3: "bltu", 4: "ball", 5: "bbc",
            8: "bany", 9: "bne", 10: "bge", 11: "bgeu", 12: "bnall", 13: "bbs",
          };
          ins.mnemonic = names[r] ?? "unknown";
        }
        break;
      }
      case 0x2: { // RRI8 loads/stores/movi/addi
        switch (r) {
          case 0: ins.mnemonic = "l8ui"; ins.imm = imm8u; break;
          case 1: ins.mnemonic = "l16ui"; ins.imm = imm8u << 1; break;
          case 2: ins.mnemonic = "l32i"; ins.imm = imm8u << 2; break;
          case 4: ins.mnemonic = "s8i"; ins.imm = imm8u; break;
          case 5: ins.mnemonic = "s16i"; ins.imm = imm8u << 1; break;
          case 6: ins.mnemonic = "s32i"; ins.imm = imm8u << 2; break;
          case 7: {
            const o1 = (w >> 16) & 15;
            const byT: Record<number, string> = {
              0: "dpfr", 1: "dpfw", 2: "dpfro", 3: "dpfwo", 4: "dhwb", 5: "dhwbi",
              6: "dhi", 7: "dii", 12: "ipf", 14: "ihi", 15: "iii",
            };
            if (t === 8) ins.mnemonic = ({ 0: "dpfl", 2: "dhu", 3: "diu", 4: "diwb", 5: "diwbi" } as Record<number, string>)[o1] ?? "unknown";
            else if (t === 13) ins.mnemonic = ({ 0: "ipfl", 2: "ihu", 3: "iiu" } as Record<number, string>)[o1] ?? "unknown";
            else ins.mnemonic = byT[t] ?? "unknown";
            ins.imm = imm8u << 2;
            break;
          }
          case 9: ins.mnemonic = "l16si"; ins.imm = imm8u << 1; break;
          case 10: ins.mnemonic = "movi"; ins.imm = sext((((w >> 8) & 15) << 8) | imm8u, 12); break;
          case 11: ins.mnemonic = "l32ai"; ins.imm = imm8u << 2; break;
          case 12: ins.mnemonic = "addi"; ins.imm = imm8s; break;
          case 13: ins.mnemonic = "addmi"; ins.imm = imm8s << 8; break;
          case 14: ins.mnemonic = "s32c1i"; ins.imm = imm8u << 2; break;
          case 15: ins.mnemonic = "s32ri"; ins.imm = imm8u << 2; break;
          default: break;
        }
        break;
      }
      case 0x3: { // FP immediate load/store (dest/src FR is the at field)
        ins.imm = imm8u << 2;
        if (r === 0) ins.mnemonic = "lsi";
        else if (r === 8) ins.mnemonic = "lsiu";
        else if (r === 4) ins.mnemonic = "ssi";
        else if (r === 12) ins.mnemonic = "ssiu";
        break;
      }
      case 0x4: { // MAC16
        if (op1 === 0 && ((w >> 14) & 3) === 0 && t === 0 && (op2 === 8 || op2 === 9)) {
          ins.mnemonic = op2 === 8 ? "ldinc" : "lddec";
          break;
        }
        const famByOp2: Record<number, number> = { 7: 0, 3: 1, 6: 2, 2: 3, 4: 2, 5: 2, 0: 3, 1: 3 };
        const fam = famByOp2[op2];
        if (fam === undefined || op1 > 11) break;
        const famName = ["aa", "ad", "da", "dd"][fam];
        const kind = op1 <= 3 ? (fam === 0 ? "umul" : "unknown") : op1 <= 7 ? "mul" : "mula";
        if (kind === "unknown") break;
        const suffix = ["ll", "hl", "lh", "hh"][op1 & 3];
        const ld = op2 === 4 || op2 === 0 ? ".ldinc" : op2 === 5 || op2 === 1 ? ".lddec" : "";
        ins.mnemonic = `${kind}.${famName}.${suffix}${ld}`;
        ins.sr = fam;
        ins.imm = (kind === "mula" ? 1 : 0) | (kind === "umul" ? 2 : 0) | ((op1 & 1) << 4) | (((op1 >> 1) & 1) << 5);
        ins.literalAddress = ld === ".ldinc" ? 4 : ld === ".lddec" ? -4 : 0;
        ins.r = (w >> 12) & 3; // mw load-destination M register (ld variants)
        break;
      }
      case 0x0: { // RRR / system
        if (((w >> 17) & 7) === 2) {
          // EXTUI: bits 17-19 = 0b010 overlaps the op1 field (op1 = 4/5).
          ins.mnemonic = "extui";
          const shift = (((w >> 16) & 1) << 4) | ((w >> 8) & 15);
          const width = ((w >> 20) & 15) + 1;
          ins.imm = shift | (width << 16);
          break;
        }
        if (op1 === 6) { ins.mnemonic = "cust0"; break; }
        if (op1 === 7) { ins.mnemonic = "cust1"; break; }
        if (op1 === 3 && (op2 === 0 || op2 === 1 || op2 === 14 || op2 === 15)) {
          ins.sr = (w >> 8) & 0xff;
          if (op2 === 0) ins.mnemonic = "rsr";
          else if (op2 === 1) ins.mnemonic = "wsr";
          else if (op2 === 14) { ins.mnemonic = "rur"; ins.imm = (w >> 4) & 0xff; }
          else if (op2 === 15) { ins.mnemonic = "wur"; ins.imm = (w >> 4) & 0xff; }
          break;
        }
        if (op1 === 1) {
          if (op2 === 6) { ins.mnemonic = "xsr"; ins.sr = (w >> 8) & 0xff; break; }
          if (op2 === 12) { ins.mnemonic = "mul16u"; break; }
          if (op2 === 13) { ins.mnemonic = "mul16s"; break; }
          const hi = (w >> 21) & 7;
          if (hi === 0) {
            ins.mnemonic = "slli";
            ins.imm = (32 - ((((w >> 20) & 1) << 4) | ((w >> 4) & 15))) & 31;
          } else if (hi === 1) {
            ins.mnemonic = "srai";
            ins.imm = (((w >> 20) & 1) << 4) | ((w >> 8) & 15);
          } else if (op2 === 4) { ins.mnemonic = "srli"; ins.imm = (w >> 8) & 15; }
          else if (op2 === 8) ins.mnemonic = "src";
          else if (op2 === 9) ins.mnemonic = "srl";
          else if (op2 === 10) ins.mnemonic = "sll";
          else if (op2 === 11) ins.mnemonic = "sra";
          break;
        }
        if (op1 === 0) {
          switch (op2) {
            case 0: {
              const b67 = (w >> 6) & 3;
              if (r === 0 && s === 0 && t === 0) ins.mnemonic = "ill";
              else if (r === 0 && b67 === 3) ins.mnemonic = ["callx0", "callx4", "callx8", "callx12"][t & 3];
              else if (r === 0 && b67 === 2 && (t & 3) === 2) ins.mnemonic = s === 0 ? "ret" : "jx";
              else if (r === 0 && s === 0 && b67 === 2 && (t & 3) === 0) ins.mnemonic = "ret";
              else if (r === 1) ins.mnemonic = "movsp";
              else if (r === 6) { ins.mnemonic = "rsil"; ins.imm = s; }
              else if (r === 2 && s === 0) {
                ins.mnemonic = ({ 0: "isync", 1: "rsync", 2: "esync", 3: "dsync", 8: "excw", 12: "memw", 13: "extw", 15: "nop" } as Record<number, string>)[t] ?? "unknown";
              }
              else if (r === 3) {
                if (t === 1) { ins.mnemonic = "rfi"; ins.imm = s; }
                else if (s === 0 && t === 0) ins.mnemonic = "rfe";
                else if (s === 2 && t === 0) ins.mnemonic = "rfde";
                else if (s === 1 && t === 0) ins.mnemonic = "rfue";
                else if (s === 4 && t === 0) ins.mnemonic = "rfwo";
                else if (s === 5 && t === 0) ins.mnemonic = "rfwu";
                else if (s === 0 && t === 2) ins.mnemonic = "rfme";
              }
              else if (r === 4) { ins.mnemonic = "break"; ins.imm = ((w >> 8) & 15) << 4 | t; }
              else if (r === 5 && s === 1 && t === 0) ins.mnemonic = "simcall";
              else if (r === 5 && s === 0 && t === 0) ins.mnemonic = "syscall";
              else if (r === 7 && t === 0) { ins.mnemonic = "waiti"; ins.imm = (w >> 8) & 15; }
              else if (r === 8) ins.mnemonic = "any4";
              else if (r === 9) ins.mnemonic = "all4";
              else if (r === 10) ins.mnemonic = "any8";
              else if (r === 11) ins.mnemonic = "all8";
              break;
            }
            case 1: ins.mnemonic = "and"; break;
            case 2: ins.mnemonic = s === t ? "mov" : "or"; break;
            case 3: ins.mnemonic = "xor"; break;
            case 4: {
              const byR: Record<number, string> = {
                0: "ssr", 1: "ssl", 2: "ssa8l", 3: "ssa8b", 4: "ssai",
                6: "rer", 7: "wer", 8: "rotw", 14: "nsa", 15: "nsau",
              };
              ins.mnemonic = byR[r] ?? "unknown";
              if (ins.mnemonic === "ssai") ins.imm = (((w >> 4) & 1) << 4) | ((w >> 8) & 15);
              if (ins.mnemonic === "rotw") ins.imm = sext(t, 4);
              break;
            }
            case 5: {
              const byR: Record<number, string> = {
                3: "ritlb0", 4: "iitlb", 5: "pitlb", 6: "witlb", 7: "ritlb1",
                11: "rdtlb0", 12: "idtlb", 13: "pdtlb", 14: "wdtlb", 15: "rdtlb1",
              };
              ins.mnemonic = byR[r] ?? "unknown";
              break;
            }
            case 6: ins.mnemonic = s === 1 ? "abs" : s === 0 ? "neg" : "unknown"; break;
            case 8: ins.mnemonic = "add"; break;
            case 9: ins.mnemonic = "addx2"; break;
            case 10: ins.mnemonic = "addx4"; break;
            case 11: ins.mnemonic = "addx8"; break;
            case 12: ins.mnemonic = "sub"; break;
            case 13: ins.mnemonic = "subx2"; break;
            case 14: ins.mnemonic = "subx4"; break;
            case 15: ins.mnemonic = "subx8"; break;
            default: break;
          }
          break;
        }
        if (op1 === 2) {
          if (op2 <= 4) ins.mnemonic = ["andb", "andbc", "orb", "orbc", "xorb"][op2];
          else {
            const byOp2: Record<number, string> = {
              8: "mull", 10: "muluh", 11: "mulsh", 12: "quou", 13: "quos", 14: "remu", 15: "rems",
            };
            ins.mnemonic = byOp2[op2] ?? "unknown";
          }
          break;
        }
        if (op1 === 3) {
          const byOp2: Record<number, string> = {
            2: "sext", 3: "clamps", 4: "min", 5: "max", 6: "minu", 7: "maxu",
            8: "moveqz", 9: "movnez", 10: "movltz", 11: "movgez", 12: "movf", 13: "movt",
          };
          ins.mnemonic = byOp2[op2] ?? "unknown";
          if (ins.mnemonic === "sext" || ins.mnemonic === "clamps") ins.imm = t + 7;
          break;
        }
        if (op1 === 8) {
          ins.mnemonic = ({ 0: "lsx", 1: "lsxu", 4: "ssx", 5: "ssxu" } as Record<number, string>)[op2] ?? "unknown";
          break;
        }
        if (op1 === 9) {
          ins.mnemonic = op2 === 0 ? "l32e" : op2 === 4 ? "s32e" : "unknown";
          ins.imm = (r << 2) - 64;
          break;
        }
        if (op1 === 10) {
          const byOp2: Record<number, string> = {
            0: "add.s", 1: "sub.s", 2: "mul.s", 4: "madd.s", 5: "msub.s",
            6: "maddn.s", 7: "divn.s", 8: "round.s", 9: "trunc.s", 10: "floor.s",
            11: "ceil.s", 12: "float.s", 13: "ufloat.s", 14: "utrunc.s",
          };
          if (op2 === 15) {
            ins.mnemonic = ({ 0: "mov.s", 1: "abs.s", 4: "rfr", 5: "wfr", 6: "neg.s" } as Record<number, string>)[t] ?? "unknown";
          } else {
            ins.mnemonic = byOp2[op2] ?? "unknown";
          }
          break;
        }
        if (op1 === 11) {
          const byOp2: Record<number, string> = {
            1: "un.s", 2: "oeq.s", 3: "ueq.s", 4: "olt.s", 5: "ult.s", 6: "ole.s", 7: "ule.s",
            8: "moveqz.s", 9: "movnez.s", 10: "movltz.s", 11: "movgez.s", 12: "movf.s", 13: "movt.s",
          };
          ins.mnemonic = byOp2[op2] ?? "unknown";
          break;
        }
        break;
      }
      default:
        break;
    }
    return ins;
  }

  // ---- execution -------------------------------------------------------

  private setFault(e: unknown): void {
    if (e instanceof XtensaFault) {
      this.lastFault = e;
      this.halted = e.kind === "break" ? "breakpoint" : "fault";
      this.faultInfo = e.message;
    } else {
      this.halted = "fault";
      this.faultInfo = e instanceof Error ? e.message : String(e);
    }
  }

  private doCall(target: number, callinc: number, insAddr: number): void {
    target = target >>> 0;
    const retNext = (insAddr + 3) >>> 0;
    const stub = this.callStubs.get(target);
    if (stub) {
      const args: number[] = [];
      for (let i = 0; i < 10; i++) {
        const idx = callinc + 2 + i;
        if (idx > 15) break;
        args.push(this.A(idx));
      }
      const rv = (stub(this, args) ?? 0) >>> 0;
      this.setA(callinc === 0 ? 2 : callinc + 2, rv);
      this.callLog.push({ target, args, returnValue: rv, stubbed: true });
      this.pc = retNext;
      return;
    }
    const args: number[] = [];
    for (let i = 0; i < 6; i++) {
      const idx = callinc + 2 + i;
      if (idx > 15) break;
      args.push(this.A(idx));
    }
    this.callLog.push({ target, args, returnValue: null, stubbed: false });
    if (callinc === 0) {
      this.setA(0, retNext);
    } else {
      this.setPsCallInc(callinc / 4);
      this.setA(callinc, (((insAddr + 3) & 0x0fffffff) | ((callinc / 4) << 30)) >>> 0);
    }
    this.pc = target;
  }

  private exec(ins: XtensaInstruction): void {
    const m = ins.mnemonic;
    const next = (ins.addr + ins.size) >>> 0;
    this.pc = next;
    const A = (i: number) => this.A(i);
    const sA = (i: number, v: number) => this.setA(i, v);
    const s32 = (v: number) => v | 0;

    if (FAULT_STUB_MNEMONICS.has(m) || m === "break" || m === "break.n") {
      throw new XtensaFault(
        m === "break" || m === "break.n" ? "break" : m === "ill" || m === "ill.n" ? "illegal" : "unimplemented",
        ins.addr,
        `Xtensa ${m} at 0x${ins.addr.toString(16)}: ${m === "dens?" ? "unidentified density encoding (length 2, semantics unknown)" : m === "divn.s" || m === "maddn.s" ? "FP Newton-step instruction decoded (Capstone pattern) but Ghidra's language defines no semantics; refusing to guess" : "instruction is a documented faulting stub in phase 1"}`,
        null, m,
      );
    }
    if (SYNC_OPS.has(m) || CACHE_OPS.has(m) || m === "nop" || m === "nop.n") return;

    // MAC16 family (mnemonics mul./mula./umul. with .ldinc/.lddec forms)
    if (m.startsWith("mul.") || m.startsWith("mula.") || m.startsWith("umul.")) {
      const fam = ins.sr;
      const accumulate = (ins.imm & 1) !== 0;
      const unsigned = (ins.imm & 2) !== 0;
      const aHigh = (ins.imm & 16) !== 0;
      const bHigh = (ins.imm & 32) !== 0;
      const bit14 = (ins.raw >> 14) & 1;
      const bit6 = (ins.raw >> 6) & 1;
      let aFull = 0, bFull = 0;
      if (fam === 0) { aFull = A(ins.s); bFull = A(ins.t); }
      else if (fam === 1) { aFull = A(ins.s); bFull = this.sr[SR.M0 + 2 + bit6]; }
      else if (fam === 2) { aFull = this.sr[SR.M0 + bit14]; bFull = A(ins.t); }
      else { aFull = this.sr[SR.M0 + bit14]; bFull = this.sr[SR.M0 + 2 + bit6]; }
      const aHalf = aHigh ? (aFull >>> 16) & 0xffff : aFull & 0xffff;
      const bHalf = bHigh ? (bFull >>> 16) & 0xffff : bFull & 0xffff;
      const prod = unsigned
        ? BigInt(aHalf) * BigInt(bHalf)
        : BigInt(sext(aHalf, 16)) * BigInt(sext(bHalf, 16));
      this.setAcc(accumulate ? this.getAcc() + prod : prod);
      this.sr[SR.M0 + 1] = aHalf;
      this.sr[SR.M0 + 2] = bHalf;
      if (ins.literalAddress !== 0) {
        const newAddr = (A(ins.s) + ins.literalAddress) >>> 0;
        sA(ins.s, newAddr);
        this.sr[SR.M0 + (ins.r & 3)] = this.load(newAddr, 4);
      }
      return;
    }

    switch (m) {
      // -- windowed ABI / control flow
      case "entry": {
        const callSP = A(1);
        const rot = this.psCallInc() * 4;
        this.sr[SR.WINDOWBASE] = (this.sr[SR.WINDOWBASE] + rot) & 63;
        sA(ins.s, (callSP - ins.imm) >>> 0);
        return;
      }
      case "retw": case "retw.n": {
        const enc = A(0);
        this.lastReturnValue = A(2);
        const back = (enc >>> 30) * 4;
        this.sr[SR.WINDOWBASE] = (this.sr[SR.WINDOWBASE] - back) & 63;
        this.pc = ((enc & 0x3fffffff) | (ins.addr & 0xc0000000)) >>> 0;
        return;
      }
      case "ret": case "ret.n":
        this.lastReturnValue = A(2);
        this.pc = A(0);
        return;
      case "jx": this.pc = A(ins.s); return;
      case "j": this.pc = ins.target; return;
      case "call0": case "call4": case "call8": case "call12":
        this.doCall(ins.target, ins.imm, ins.addr);
        return;
      case "callx0": case "callx4": case "callx8": case "callx12": {
        const ci = Number(m.slice(5)); // the digit IS the register number
        this.doCall(A(ins.s), ci, ins.addr);
        return;
      }
      case "movsp":
        if (this.sr[SR.WINDOWSTART] !== 0) sA(ins.t, A(ins.s));
        return;
      case "rotw":
        this.sr[SR.WINDOWBASE] = (this.sr[SR.WINDOWBASE] + ins.imm) & 63;
        return;

      // -- zero-overhead loops
      case "loop": case "loopnez": case "loopgtz": {
        const cnt = A(ins.s);
        const skip = (m === "loopnez" && cnt === 0) || (m === "loopgtz" && s32(cnt) <= 0);
        this.sr[SR.LBEG] = next;
        this.sr[SR.LEND] = ins.target;
        if (skip) {
          // Ghidra's pcode sets LCOUNT = cnt-1 even when skipping; the
          // wrap constructor would then mis-fire, so the skip path here
          // disarms the loop explicitly (documented divergence risk,
          // only reachable when the loop would execute zero times).
          this.sr[SR.LCOUNT] = 0;
          this.loopArmed = false;
          this.pc = ins.target;
        } else {
          this.sr[SR.LCOUNT] = (cnt - 1) >>> 0;
          this.loopArmed = true;
        }
        return;
      }

      // -- branches
      case "beqz": case "beqz.n": if (A(ins.s) === 0) this.pc = ins.target; return;
      case "bnez": case "bnez.n": if (A(ins.s) !== 0) this.pc = ins.target; return;
      case "bltz": if (s32(A(ins.s)) < 0) this.pc = ins.target; return;
      case "bgez": if (s32(A(ins.s)) >= 0) this.pc = ins.target; return;
      case "beqi": if (s32(A(ins.s)) === ins.imm) this.pc = ins.target; return;
      case "bnei": if (s32(A(ins.s)) !== ins.imm) this.pc = ins.target; return;
      case "blti": if (s32(A(ins.s)) < ins.imm) this.pc = ins.target; return;
      case "bgei": if (s32(A(ins.s)) >= ins.imm) this.pc = ins.target; return;
      case "bltui": if (A(ins.s) < (ins.imm >>> 0)) this.pc = ins.target; return;
      case "bgeui": if (A(ins.s) >= (ins.imm >>> 0)) this.pc = ins.target; return;
      case "beq": if (A(ins.s) === A(ins.t)) this.pc = ins.target; return;
      case "bne": if (A(ins.s) !== A(ins.t)) this.pc = ins.target; return;
      case "blt": if (s32(A(ins.s)) < s32(A(ins.t))) this.pc = ins.target; return;
      case "bge": if (s32(A(ins.s)) >= s32(A(ins.t))) this.pc = ins.target; return;
      case "bltu": if (A(ins.s) < A(ins.t)) this.pc = ins.target; return;
      case "bgeu": if (A(ins.s) >= A(ins.t)) this.pc = ins.target; return;
      case "bbc": if (((A(ins.s) >>> (A(ins.t) & 31)) & 1) === 0) this.pc = ins.target; return;
      case "bbs": if (((A(ins.s) >>> (A(ins.t) & 31)) & 1) === 1) this.pc = ins.target; return;
      case "bbci": if (((A(ins.s) >>> ins.imm) & 1) === 0) this.pc = ins.target; return;
      case "bbsi": if (((A(ins.s) >>> ins.imm) & 1) === 1) this.pc = ins.target; return;
      case "ball": if ((~A(ins.s) & A(ins.t)) === 0) this.pc = ins.target; return;
      case "bnall": if ((~A(ins.s) & A(ins.t)) !== 0) this.pc = ins.target; return;
      case "bany": if ((A(ins.s) & A(ins.t)) !== 0) this.pc = ins.target; return;
      case "bnone": if ((A(ins.s) & A(ins.t)) === 0) this.pc = ins.target; return;
      case "bf": if (!this.B(ins.s)) this.pc = ins.target; return;
      case "bt": if (this.B(ins.s)) this.pc = ins.target; return;

      // -- loads / stores
      case "l32r": sA(ins.t, this.load(ins.literalAddress, 4)); return;
      case "l8ui": sA(ins.t, this.load((A(ins.s) + ins.imm) >>> 0, 1)); return;
      case "l16ui": sA(ins.t, this.load((A(ins.s) + ins.imm) >>> 0, 2)); return;
      case "l16si": sA(ins.t, sext(this.load((A(ins.s) + ins.imm) >>> 0, 2), 16)); return;
      case "l32i": case "l32i.n": case "l32ai": case "l32e":
        sA(ins.t, this.load((A(ins.s) + ins.imm) >>> 0, 4)); return;
      case "s8i": this.store((A(ins.s) + ins.imm) >>> 0, 1, A(ins.t)); return;
      case "s16i": this.store((A(ins.s) + ins.imm) >>> 0, 2, A(ins.t)); return;
      case "s32i": case "s32i.n": case "s32ri": case "s32e":
        this.store((A(ins.s) + ins.imm) >>> 0, 4, A(ins.t)); return;
      case "s32c1i": {
        const addr = (A(ins.s) + ins.imm) >>> 0;
        const old = this.load(addr, 4);
        if (old === this.sr[SR.SCOMPARE1]) this.store(addr, 4, A(ins.t));
        sA(ins.t, old);
        return;
      }
      case "ldinc": case "lddec": {
        const delta = m === "ldinc" ? 4 : -4;
        const ptr = (A(ins.s) + delta) >>> 0;
        this.sr[SR.M0 + (ins.r & 3)] = this.load(ptr, 4);
        sA(ins.s, ptr);
        return;
      }

      // -- integer ALU
      case "movi": sA(ins.t, ins.imm); return;
      case "movi.n": sA(ins.s, ins.imm); return;
      case "mov": case "mov.n": sA(ins.t, A(ins.s)); return;
      case "add": sA(ins.r, (A(ins.s) + A(ins.t)) >>> 0); return;
      case "add.n": sA(ins.r, (A(ins.s) + A(ins.t)) >>> 0); return;
      case "sub": sA(ins.r, (A(ins.s) - A(ins.t)) >>> 0); return;
      case "addx2": sA(ins.r, ((A(ins.s) << 1) + A(ins.t)) >>> 0); return;
      case "addx4": sA(ins.r, ((A(ins.s) << 2) + A(ins.t)) >>> 0); return;
      case "addx8": sA(ins.r, ((A(ins.s) << 3) + A(ins.t)) >>> 0); return;
      case "subx2": sA(ins.r, ((A(ins.s) << 1) - A(ins.t)) >>> 0); return;
      case "subx4": sA(ins.r, ((A(ins.s) << 2) - A(ins.t)) >>> 0); return;
      case "subx8": sA(ins.r, ((A(ins.s) << 3) - A(ins.t)) >>> 0); return;
      case "and": sA(ins.r, A(ins.s) & A(ins.t)); return;
      case "or": sA(ins.r, A(ins.s) | A(ins.t)); return;
      case "xor": sA(ins.r, A(ins.s) ^ A(ins.t)); return;
      case "addi": sA(ins.t, (A(ins.s) + ins.imm) >>> 0); return;
      case "addi.n": sA(ins.r, (A(ins.s) + ins.imm) >>> 0); return;
      case "addmi": sA(ins.t, (A(ins.s) + ins.imm) >>> 0); return;
      case "neg": sA(ins.r, (-A(ins.t)) >>> 0); return;
      case "abs": { const v = s32(A(ins.t)); sA(ins.r, v === -2147483648 ? 0x80000000 : Math.abs(v)); return; }
      case "min": sA(ins.r, Math.min(s32(A(ins.s)), s32(A(ins.t)))); return;
      case "max": sA(ins.r, Math.max(s32(A(ins.s)), s32(A(ins.t)))); return;
      case "minu": sA(ins.r, Math.min(A(ins.s), A(ins.t))); return;
      case "maxu": sA(ins.r, Math.max(A(ins.s), A(ins.t))); return;
      case "moveqz": if (A(ins.t) === 0) sA(ins.r, A(ins.s)); return;
      case "movnez": if (A(ins.t) !== 0) sA(ins.r, A(ins.s)); return;
      case "movltz": if (s32(A(ins.t)) < 0) sA(ins.r, A(ins.s)); return;
      case "movgez": if (s32(A(ins.t)) >= 0) sA(ins.r, A(ins.s)); return;
      case "movf": if (!this.B(ins.t)) sA(ins.r, A(ins.s)); return;
      case "movt": if (this.B(ins.t)) sA(ins.r, A(ins.s)); return;
      case "sext": {
        const bits = ins.imm;
        sA(ins.r, sext(A(ins.s) & ((1 << bits) - 1), bits));
        return;
      }
      case "clamps": {
        const lim = 1 << ins.imm;
        const v = s32(A(ins.s));
        sA(ins.r, Math.max(-lim, Math.min(lim - 1, v)));
        return;
      }
      case "extui": {
        const shift = ins.imm & 0xffff;
        const width = (ins.imm >>> 16) & 0xffff;
        sA(ins.r, (A(ins.t) >>> shift) & ((1 << width) - 1));
        return;
      }

      // -- shifts
      case "slli": sA(ins.r, (A(ins.s) << ins.imm) >>> 0); return;
      case "srli": sA(ins.r, A(ins.t) >>> ins.imm); return;
      case "srai": sA(ins.r, s32(A(ins.t)) >> ins.imm); return;
      case "ssr": this.sr[SR.SAR] = A(ins.s) & 31; return;
      case "ssl": this.sr[SR.SAR] = 32 - (A(ins.s) & 31); return;
      case "ssa8l": this.sr[SR.SAR] = (A(ins.s) & 3) * 8; return;
      case "ssa8b": this.sr[SR.SAR] = 32 - (A(ins.s) & 3) * 8; return;
      case "ssai": this.sr[SR.SAR] = ins.imm & 31; return;
      case "sll": {
        const sa = 32 - this.sr[SR.SAR];
        sA(ins.r, sa >= 32 ? 0 : (A(ins.s) << sa) >>> 0);
        return;
      }
      case "srl": sA(ins.r, A(ins.t) >>> (this.sr[SR.SAR] & 31)); return;
      case "sra": sA(ins.r, s32(A(ins.t)) >> (this.sr[SR.SAR] & 31)); return;
      case "src": {
        const comb = (BigInt(A(ins.s)) << 32n) | BigInt(A(ins.t));
        sA(ins.r, Number((comb >> BigInt(this.sr[SR.SAR] & 31)) & 0xffffffffn));
        return;
      }
      case "nsa": case "nsau": {
        let v = m === "nsa" ? ~A(ins.s) >>> 0 : A(ins.s);
        let n = 0;
        while (n < 32 && ((v >>> (31 - n)) & 1) === 0) n++;
        sA(ins.t, n);
        return;
      }

      // -- multiply / divide (32-bit)
      case "mull": sA(ins.r, Math.imul(A(ins.s), A(ins.t))); return;
      case "muluh": sA(ins.r, Number((BigInt(A(ins.s)) * BigInt(A(ins.t))) >> 32n)); return;
      case "mulsh": sA(ins.r, Number((BigInt(s32(A(ins.s))) * BigInt(s32(A(ins.t)))) >> 32n)); return;
      case "mul16s": sA(ins.r, sext(A(ins.s), 16) * sext(A(ins.t), 16)); return;
      case "mul16u": sA(ins.r, (A(ins.s) & 0xffff) * (A(ins.t) & 0xffff)); return;
      case "quou": sA(ins.r, A(ins.t) === 0 ? 0 : Math.floor(A(ins.s) / A(ins.t))); return;
      case "quos": sA(ins.r, A(ins.t) === 0 ? 0 : Math.trunc(s32(A(ins.s)) / s32(A(ins.t)))); return;
      case "remu": sA(ins.r, A(ins.t) === 0 ? A(ins.s) : A(ins.s) % A(ins.t)); return;
      case "rems": sA(ins.r, A(ins.t) === 0 ? A(ins.s) : s32(A(ins.s)) % s32(A(ins.t))); return;

      // -- boolean registers
      case "andb": this.setB(ins.r, this.B(ins.s) && this.B(ins.t)); return;
      case "andbc": this.setB(ins.r, this.B(ins.s) && !this.B(ins.t)); return;
      case "orb": this.setB(ins.r, this.B(ins.s) || this.B(ins.t)); return;
      case "orbc": this.setB(ins.r, this.B(ins.s) || !this.B(ins.t)); return;
      case "xorb": this.setB(ins.r, this.B(ins.s) !== this.B(ins.t)); return;
      case "any4": case "all4": case "any8": case "all8": {
        const n = m.endsWith("4") ? 4 : 8;
        let acc = m.startsWith("all");
        for (let i = 0; i < n; i++) {
          const b = this.B((ins.s + i) & 15);
          acc = m.startsWith("all") ? acc && b : acc || b;
        }
        this.setB(ins.t, acc);
        return;
      }

      // -- special / user registers
      case "rsr": sA(ins.t, this.getSR(ins.sr)); return;
      case "wsr": this.setSR(ins.sr, A(ins.t)); return;
      case "xsr": {
        const old = this.getSR(ins.sr);
        this.setSR(ins.sr, A(ins.t));
        sA(ins.t, old);
        return;
      }
      case "rsil": {
        const old = this.sr[SR.PS];
        this.sr[SR.PS] = ((old & ~0xf) | (ins.imm & 0xf)) >>> 0;
        sA(ins.t, old);
        return;
      }
      case "rur": sA(ins.r, this.ur[ins.imm & 0xff]); return;
      case "wur": this.ur[ins.imm & 0xff] = A(ins.t); return;

      // -- FP load/store
      case "lsi": this.setFBits(ins.t, this.load((A(ins.s) + ins.imm) >>> 0, 4)); return;
      case "lsiu": {
        const addr = (A(ins.s) + ins.imm) >>> 0;
        this.setFBits(ins.t, this.load(addr, 4));
        sA(ins.s, addr);
        return;
      }
      case "ssi": this.store((A(ins.s) + ins.imm) >>> 0, 4, this.fr[ins.t]); return;
      case "ssiu": {
        const addr = (A(ins.s) + ins.imm) >>> 0;
        this.store(addr, 4, this.fr[ins.t]);
        sA(ins.s, addr);
        return;
      }
      case "lsx": this.setFBits(ins.r, this.load((A(ins.s) + A(ins.t)) >>> 0, 4)); return;
      case "lsxu": {
        const addr = (A(ins.s) + A(ins.t)) >>> 0;
        this.setFBits(ins.r, this.load(addr, 4));
        sA(ins.s, addr);
        return;
      }
      case "ssx": this.store((A(ins.s) + A(ins.t)) >>> 0, 4, this.fr[ins.r]); return;
      case "ssxu": {
        const addr = (A(ins.s) + A(ins.t)) >>> 0;
        this.store(addr, 4, this.fr[ins.r]);
        sA(ins.s, addr);
        return;
      }

      // -- FP arithmetic / conversion / comparison
      case "add.s": this.setF(ins.r, this.F(ins.s) + this.F(ins.t)); return;
      case "sub.s": this.setF(ins.r, this.F(ins.s) - this.F(ins.t)); return;
      case "mul.s": this.setF(ins.r, this.F(ins.s) * this.F(ins.t)); return;
      case "madd.s": this.setF(ins.r, this.F(ins.r) + this.F(ins.s) * this.F(ins.t)); return;
      case "msub.s": this.setF(ins.r, this.F(ins.r) - this.F(ins.s) * this.F(ins.t)); return;
      case "mov.s": this.setFBits(ins.r, this.fr[ins.s]); return;
      case "abs.s": this.setF(ins.r, Math.abs(this.F(ins.s))); return;
      case "neg.s": this.setF(ins.r, -this.F(ins.s)); return;
      case "rfr": sA(ins.r, this.fr[ins.s]); return;
      case "wfr": this.setFBits(ins.r, A(ins.s)); return;
      case "moveqz.s": if (A(ins.t) === 0) this.setFBits(ins.r, this.fr[ins.s]); return;
      case "movnez.s": if (A(ins.t) !== 0) this.setFBits(ins.r, this.fr[ins.s]); return;
      case "movltz.s": if (s32(A(ins.t)) < 0) this.setFBits(ins.r, this.fr[ins.s]); return;
      case "movgez.s": if (s32(A(ins.t)) >= 0) this.setFBits(ins.r, this.fr[ins.s]); return;
      case "movf.s": if (!this.B(ins.t)) this.setFBits(ins.r, this.fr[ins.s]); return;
      case "movt.s": if (this.B(ins.t)) this.setFBits(ins.r, this.fr[ins.s]); return;
      case "un.s": this.setB(ins.r, Number.isNaN(this.F(ins.s)) || Number.isNaN(this.F(ins.t))); return;
      case "oeq.s": this.setB(ins.r, !Number.isNaN(this.F(ins.s)) && !Number.isNaN(this.F(ins.t)) && this.F(ins.s) === this.F(ins.t)); return;
      case "ueq.s": this.setB(ins.r, Number.isNaN(this.F(ins.s)) || Number.isNaN(this.F(ins.t)) || this.F(ins.s) === this.F(ins.t)); return;
      case "olt.s": this.setB(ins.r, !Number.isNaN(this.F(ins.s)) && !Number.isNaN(this.F(ins.t)) && this.F(ins.s) < this.F(ins.t)); return;
      case "ult.s": this.setB(ins.r, Number.isNaN(this.F(ins.s)) || Number.isNaN(this.F(ins.t)) || this.F(ins.s) < this.F(ins.t)); return;
      case "ole.s": this.setB(ins.r, !Number.isNaN(this.F(ins.s)) && !Number.isNaN(this.F(ins.t)) && this.F(ins.s) <= this.F(ins.t)); return;
      case "ule.s": this.setB(ins.r, Number.isNaN(this.F(ins.s)) || Number.isNaN(this.F(ins.t)) || this.F(ins.s) <= this.F(ins.t)); return;
      case "float.s": this.setF(ins.r, s32(A(ins.s)) / (1 << ins.t)); return;
      case "ufloat.s": this.setF(ins.r, A(ins.s) / (1 << ins.t)); return;
      case "round.s": case "trunc.s": case "floor.s": case "ceil.s": {
        const x = this.F(ins.s) * (1 << ins.t);
        let v: number;
        if (Number.isNaN(x)) v = this.F(ins.s) < 0 ? -2147483648 : 2147483647;
        else {
          const f = m === "round.s" ? Math.round(x) : m === "trunc.s" ? Math.trunc(x) : m === "floor.s" ? Math.floor(x) : Math.ceil(x);
          v = Math.max(-2147483648, Math.min(2147483647, f));
        }
        sA(ins.r, v);
        return;
      }
      case "utrunc.s": {
        const x = this.F(ins.s) * (1 << ins.t);
        let v: number;
        if (Number.isNaN(x)) v = 0xffffffff;
        else {
          const tr = Math.trunc(x);
          v = tr < 0 ? 0x80000000 : tr > 0xffffffff ? 0xffffffff : tr;
        }
        sA(ins.r, v);
        return;
      }
      default:
        throw new XtensaFault("unimplemented", ins.addr, `Xtensa instruction '${m}' decoded but not implemented at 0x${ins.addr.toString(16)}`, null, m);
    }
  }

  /** Execute one instruction; returns cycles consumed (0 when halted/faulted). */
  stepOne(): number {
    if (this.halted) return 0;
    if (this.pc === this.returnTrap) {
      this.halted = "returned";
      return 0;
    }
    // Zero-overhead loop wrap: checked at the LEND boundary.
    if (this.loopArmed && this.pc === this.sr[SR.LEND]) {
      if (this.sr[SR.LCOUNT] > 0) {
        this.sr[SR.LCOUNT]--;
        this.pc = this.sr[SR.LBEG];
      } else {
        this.loopArmed = false;
      }
    }
    let ins: XtensaInstruction;
    try {
      ins = this.decodeAt(this.pc);
    } catch (e) {
      this.setFault(e);
      return 0;
    }
    try {
      this.exec(ins);
    } catch (e) {
      this.setFault(e);
      return 0;
    }
    const cost = xtensaCycleCost(ins.mnemonic);
    this.cycles += cost;
    this.instructions++;
    if (this.pc === this.returnTrap) this.halted = "returned";
    return cost;
  }

  step(budgetCycles: number): number {
    const start = this.cycles;
    while (!this.halted && this.cycles - start < budgetCycles) {
      if (this.stepOne() === 0) break;
    }
    return this.cycles - start;
  }

  /**
   * Run a firmware function under the windowed ABI: simulates a CALL8
   * from a synthetic caller (a1 = stack top, a8 = encoded return-trap
   * address, args in a10..a15) or a CALL0 (args in a2..a7, a0 = trap).
   * External callees are intercepted only when a stub is registered for
   * their exact target value; unstubbed calls into unmapped space fault.
   */
  runFunction(entry: number, args: number[] = [], opts: XtensaRunOptions = {}): XtensaRunResult {
    const max = opts.maxInstructions ?? 1_000_000;
    const stackTop = (opts.stackTop ?? 0x045ff000) >>> 0;
    this.reset();
    this.returnTrap = (opts.returnTrap ?? 0x0f000000) >>> 0;
    if ((opts.callMode ?? "call8") === "call8") {
      this.setPsCallInc(2);
      this.setA(1, stackTop);
      this.setA(8, ((this.returnTrap & 0x0fffffff) | 0x80000000) >>> 0);
      args.forEach((v, i) => { if (i < 6) this.setA(10 + i, v); });
    } else {
      this.setA(0, this.returnTrap);
      this.setA(1, stackTop);
      args.forEach((v, i) => { if (i < 6) this.setA(2 + i, v); });
    }
    this.pc = entry >>> 0;
    let n = 0;
    while (!this.halted && n < max) {
      if (this.stepOne() === 0 && !this.halted) break;
      n++;
    }
    if (!this.halted && n >= max) {
      this.halted = "instruction-limit";
    }
    return {
      status: this.halted ?? "running",
      returnValue: this.lastReturnValue,
      cycles: this.cycles,
      instructions: this.instructions,
      faultInfo: this.faultInfo,
      calls: this.callLog,
    };
  }
}
