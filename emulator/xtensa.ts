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
 *    This covers the remaining tranche-8/11 residue: SYSCALL/SIMCALL,
 *    FLIX, CUST0/CUST1, and the still-unidentified density encodings
 *    of the Airoha TIE group in the op0=0xD space (decoded as `dens?`,
 *    length 2 — the length is architectural — and faulted on
 *    execution). Five sub-opcodes of that group are identified and
 *    implemented so far (r=4 `l16ui.n` [+0], r=2 `l16si.n` [+0],
 *    r=3 `l16si.n` [+2], r=6 `s16i.n` [+0], r=7 `s16i.n` [+2]);
 *    see the decode site and dsp-emu/docs/xtensa-execution.md.
 *  - Phase 2 (fuller boot) implements, with the grading stated at each
 *    site: the region TLB the reset code programs (8 x 512 MiB
 *    regions, identity except the 0x80000000 cached alias onto
 *    physical 0 — FIRMWARE-PROVEN from the reset code's own WITLB/
 *    WDTLB operand values), WindowStart maintenance with window
 *    overflow/underflow exceptions into the firmware's own handlers
 *    (vector layout FIRMWARE-PROVEN from the scatter-copy trampoline:
 *    overflow4/underflow4/overflow8/underflow8/overflow12/underflow12
 *    at VECBASE+0x00/0x40/0x80/0xC0/0x100/0x140 — interleaved, NOT the
 *    generic Xtensa layout), RFWO/RFWU/RFE/RFI/RFUE returns, WAITI as
 *    an idle stop, and RER/WER as a modelled external-register file.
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
 * NUM_AREGS 32 vs 64 is not decidable from the census; 64 is modelled.
 * Window overflow/underflow exceptions ARE modelled (phase 2): ENTRY
 * that would rotate the 16-register window over a live window takes
 * the overflow exception into the firmware's spill handler, RETW back
 * into a spilled window takes the underflow exception into its fill
 * handler. With NUM_AREGS wrong the spill/fill traffic would differ
 * from hardware but stay self-consistent; the count is reported in
 * the boot trace so the assumption stays visible.
 *
 * Cycle model: per-mnemonic-class MODELLED costs (see
 * XTENSA_CYCLE_MODEL below and docs/timing-model.md §5). These are
 * estimates in the DSP's own clock domain, not silicon measurements.
 *
 * ASSUMPTION TRACK (Task DH; extended by Task DJ): the
 * evidence-walled items above (density r=8/r=9, maddn.s/divn.s,
 * the MAC16-space TIE family, the FE82/FE86 vendor family, the
 * trace-hook word) can execute labelled ASSUMED semantics from
 * emulator/xtensaAssumptions.ts when the core is constructed with
 * the optional assumptions argument. Default OFF — with it off,
 * every behaviour described above is unchanged. Register:
 * dsp-emu/docs/assumption-track.md. Assumption-track runs are
 * never audit/D-claim evidence.
 */
import type { EmulatorCore, CoreStatus } from "./core";
import {
  resolveXtensaAssumptions,
  xtensaDensExtend,
  xtensaMaddnValue,
  type XtensaAssumptions,
} from "./xtensaAssumptions";

export type { XtensaAssumptions } from "./xtensaAssumptions";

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
/**
 * Canonicalise a DSP virtual address to the physical address the
 * sparse store is keyed by. The reset code programs the region TLB
 * (see XtensaCore.writeTlb) as identity for every 512 MiB region
 * except region 4 (0x80000000-0x9FFFFFFF), which maps onto physical
 * 0x00000000-0x1FFFFFFF — the cached alias of the low address space
 * (e.g. the HAL descriptor table at 0x8428F220 is the same sysram as
 * 0x0428F220). The store applies exactly that one alias, for host
 * accesses and core accesses alike, so the two can never diverge;
 * programming any other non-identity region mapping faults in
 * writeTlb rather than silently mistranslating here.
 */
export function xtensaCanonicalAddress(addr: number): number {
  addr = addr >>> 0;
  if (addr >= 0x80000000 && addr < 0xa0000000) return (addr - 0x80000000) >>> 0;
  return addr;
}

export class XtensaSparseMemory implements XtensaMemory {
  private pages = new Map<number, Uint8Array>();
  private external: { base: number; size: number; mem: XtensaMemory }[] = [];
  // Last-page cache (Task BE): accesses cluster on one page (fetch,
  // stack, data), so remembering the most recent page turns most
  // Map lookups into a field compare. Pages are never evicted or
  // replaced once created, so the cached entry cannot go stale.
  private lastPageIdx = -1;
  private lastPage: Uint8Array | null = null;

  addExternal(base: number, size: number, mem: XtensaMemory): void {
    this.external.push({ base: xtensaCanonicalAddress(base), size, mem });
  }

  private ext(addr: number): { mem: XtensaMemory; addr: number } | null {
    for (const e of this.external) {
      if (addr >= e.base && addr < e.base + e.size) return { mem: e.mem, addr };
    }
    return null;
  }

  private page(addr: number, create: boolean): Uint8Array | null {
    const idx = Math.floor(addr / PAGE_SIZE);
    if (idx === this.lastPageIdx) {
      if (this.lastPage !== null || !create) return this.lastPage;
      // Cached miss with creation requested: fall through and create.
    }
    let p = this.pages.get(idx);
    if (!p && create) {
      p = new Uint8Array(PAGE_SIZE);
      this.pages.set(idx, p);
    }
    this.lastPageIdx = idx;
    this.lastPage = p ?? null;
    return p ?? null;
  }

  loadBytes(base: number, bytes: Uint8Array): void {
    base = xtensaCanonicalAddress(base);
    // Page-chunked copy (Task BE): same bytes land in the same pages
    // as the previous per-byte loop, without a Map lookup per byte.
    let i = 0;
    while (i < bytes.length) {
      const addr = base + i;
      const p = this.page(addr, true)!;
      const o = addr % PAGE_SIZE;
      const n = Math.min(PAGE_SIZE - o, bytes.length - i);
      p.set(bytes.subarray(i, i + n), o);
      i += n;
    }
  }

  mapZero(base: number, size: number): void {
    base = xtensaCanonicalAddress(base);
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
    addr = xtensaCanonicalAddress(addr);
    const e = this.ext(addr);
    if (e) return e.mem.read(addr, size);
    // Same-page fast path (Task BE): identical bytes and identical
    // fault behaviour — a missing page, or a range crossing into one,
    // takes the per-byte path, which faults at the same address.
    const o = addr % PAGE_SIZE;
    if (o + size <= PAGE_SIZE) {
      const p = this.page(addr, false);
      if (p) {
        let v = 0;
        for (let i = 0; i < size; i++) v |= p[o + i] << (8 * i);
        return v >>> 0;
      }
    }
    let v = 0;
    for (let i = 0; i < size; i++) v |= this.byteRead(addr + i) << (8 * i);
    return v >>> 0;
  }

  write(addr: number, size: 1 | 2 | 4, value: number): void {
    addr = xtensaCanonicalAddress(addr);
    const e = this.ext(addr);
    if (e) { e.mem.write(addr, size, value); return; }
    const o = addr % PAGE_SIZE;
    if (o + size <= PAGE_SIZE) {
      const p = this.page(addr, true)!;
      for (let i = 0; i < size; i++) p[o + i] = (value >>> (8 * i)) & 0xff;
      return;
    }
    for (let i = 0; i < size; i++) this.byteWrite(addr + i, (value >>> (8 * i)) & 0xff);
  }

  /** Raw byte dump for tests/harness diffs; faults on unmapped pages. */
  readBytes(addr: number, len: number): Uint8Array {
    addr = xtensaCanonicalAddress(addr);
    const out = new Uint8Array(len);
    // Page-chunked (Task BE): a missing page faults at the first byte
    // of its chunk, exactly where the per-byte loop faulted.
    let i = 0;
    while (i < len) {
      const a = addr + i;
      const p = this.page(a, false);
      if (!p) throw new XtensaFault("bus", 0, `Xtensa read from unmapped address 0x${a.toString(16)}`, a);
      const o = a % PAGE_SIZE;
      const n = Math.min(PAGE_SIZE - o, len - i);
      out.set(p.subarray(o, o + n), i);
      i += n;
    }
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
  l32r: 2, l8ui: 2, l16ui: 2, "l16ui.n": 2, l16si: 2, "l16si.n": 2, l32i: 2, "l32i.n": 2, l32ai: 2, l32e: 2,
  s8i: 2, s16i: 2, "s16i.n": 2, s32i: 2, "s32i.n": 2, s32e: 2, s32c1i: 2, s32ri: 2,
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
  // ASSUMPTION TRACK only (emulator/xtensaAssumptions.ts): these
  // mnemonics are produced solely when the default-off assumptions
  // switch is enabled, so these entries are unreachable on the
  // verified track. maddn.s/divn.s fault before cycle accounting
  // when the switch is off, so their entries change nothing there.
  "maddn.s": 3, "divn.s": 3, "dens.r8": 1, "dens.r9": 1, "mactie.ldinc": 2,
  "tiefe.nop": 2, "tiehook.nop": 3,
};

const cycleCostCache = new Map<string, number>();

export function xtensaCycleCost(mnemonic: string): number {
  // Memoised (Task BE): stepOne asks for the cost of every executed
  // instruction, and the mnemonic set is small and closed. The first
  // lookup per mnemonic runs the exact original computation.
  const hit = cycleCostCache.get(mnemonic);
  if (hit !== undefined) return hit;
  const c = XTENSA_CYCLE_MODEL[mnemonic];
  const cost = c !== undefined ? c
    : (mnemonic.startsWith("mul.") || mnemonic.startsWith("mula.") || mnemonic.startsWith("muls.") || mnemonic.startsWith("umul.")) ? 2
    : 1;
  cycleCostCache.set(mnemonic, cost);
  return cost;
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
  PTEVADDR: 83, RASID: 90, ITLBCFG: 91, DTLBCFG: 92,
  MEMCTL: 97, CACHEATTR: 98, ATOMCTL: 99,
  EPC1: 177, EPC2: 178, EPC3: 179, EPC4: 180, EPC5: 181, EPC6: 182, EPC7: 183,
  DEPC: 192, EPS2: 194, EPS3: 195, EPS4: 196, EPS5: 197, EPS6: 198, EPS7: 199,
  EXCSAVE1: 209, EXCSAVE2: 210, EXCSAVE3: 211, EXCSAVE4: 212,
  EXCSAVE5: 213, EXCSAVE6: 214, EXCSAVE7: 215,
  CPENABLE: 224, INTERRUPT: 225, INTSET: 226, INTCLEAR: 227, INTENABLE: 228,
  PS: 230, VECBASE: 231, EXCCAUSE: 232, DEBUGCAUSE: 233, CCOUNT: 234,
  PRID: 235, EXCVADDR: 238,
} as const;

// PS fields used by the exception/window model.
export const PS_INTLEVEL = 0x000f;
export const PS_EXCM = 0x0010;
export const PS_UM = 0x0020;
export const PS_OWB_SHIFT = 8;
export const PS_CALLINC_SHIFT = 12;
// PS.WOE is bit 18 (Xtensa ISA), like every other field above matches
// its ISA position. The firmware's running PS is 0x00042024 — WOE set
// at bit 18, bit 14 clear (observed at the callLive hijack point and
// passed around by the firmware as its canonical PS value, Task BB).
// This constant was 0x4000 (bit 14) until Task BF; with that value the
// window-exception gate never passed in real firmware execution, so
// no window was ever spilled or refilled (see
// dsp-emu/docs/xtensa-execution.md, Task BB/BF sections).
export const PS_WOE = 0x40000;

/**
 * Exception vector offsets from VECBASE for THIS core configuration,
 * read off the firmware itself: the scatter-copy trampoline copies
 * image file 0x1A8..0x420 verbatim to VECBASE (0x04680000), and the
 * handler bodies in that section are, in order, window-overflow4
 * (spill a0-a3, RFWO), window-underflow4 (fill a0-a3, RFWU),
 * overflow8, underflow8, overflow12, underflow12 at 0x40 spacing,
 * then eight 0x20-spaced stubs saving a0 to EXCSAVE2/3/4/6/6/1/1/6
 * (interrupt levels 2-6, kernel, user, double — identities INFERRED
 * from the EXCSAVE numbers; the window offsets are FIRMWARE-PROVEN).
 * This interleaved layout is a core-configuration choice and differs
 * from the generic Xtensa vector table; do not "correct" it.
 */
export const XTENSA_VECTORS = {
  windowOverflow: { 4: 0x00, 8: 0x80, 12: 0x100 } as Record<number, number>,
  windowUnderflow: { 4: 0x40, 8: 0xc0, 12: 0x140 } as Record<number, number>,
  level2Interrupt: 0x17c,
  level3Interrupt: 0x19c,
  level4Interrupt: 0x1bc,
  level5Interrupt: 0x1dc,
  level6Interrupt: 0x1fc,
  kernelException: 0x21c,
  userException: 0x23c,
  doubleException: 0x25c,
} as const;

// EXCCAUSE values for the window exceptions (Xtensa ISA).
export const EXCCAUSE_WINDOW_OVERFLOW4 = 0x10;
export const EXCCAUSE_WINDOW_UNDERFLOW4 = 0x13;

// ---------------------------------------------------------------- core

export interface XtensaCallRecord {
  target: number;
  /** Address of the call instruction itself. */
  from: number;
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
  "divn.s", "maddn.s", "syscall", "simcall",
  "rfde", "rfme",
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
  /**
   * The address the previously executed instruction would have
   * fallen through to (its addr + size). The zero-overhead loop
   * wrap in stepOne fires only when LEND is reached through this
   * fall-through — never when a control transfer targets LEND.
   */
  loopFallNext: number | null = null;
  /**
   * Region TLB state: 8 entries per side, indexed by vaddr[31:29],
   * holding the raw PTE value the firmware wrote (null = never
   * written). Translation itself is the canonicalisation in
   * XtensaSparseMemory; writeTlb faults on any mapping that model
   * cannot represent.
   */
  itlb: (number | null)[] = new Array(8).fill(null);
  dtlb: (number | null)[] = new Array(8).fill(null);
  /** Every TLB write the firmware performed, in order (boot evidence). */
  tlbWriteLog: { side: "i" | "d"; region: number; pte: number; pc: number }[] = [];
  /** RER/WER external-register file (MODELLED: stored and read back). */
  externalRegs = new Map<number, number>();
  externalRegLog: { write: boolean; addr: number; value: number; pc: number }[] = [];
  /** Window exception traffic (visible NUM_AREGS assumption). */
  windowOverflows = 0;
  windowUnderflows = 0;
  /** WAITI level when halted idle, else null. */
  waitiLevel: number | null = null;
  private fview = new DataView(new ArrayBuffer(4));

  /**
   * ASSUMPTION TRACK switch (Task DH; emulator/xtensaAssumptions.ts,
   * dsp-emu/docs/assumption-track.md). null = OFF (the default):
   * the core is the verified core, bit-identical, fail-loud at the
   * four evidence-walled sites. Non-null = the labelled assumptions
   * in the resolved config execute at those sites instead of
   * faulting. Assumption-mode state is visible here and in
   * `assumptionExecCounts` so a run can never silently be one.
   */
  readonly assumptions: XtensaAssumptions | null;
  /** Per-item execution counts, assumption track only (all zero when off). */
  assumptionExecCounts = { densR8: 0, densR9: 0, maddnS: 0, divnS: 0, macTieLdinc: 0, feVendor: 0, traceHook: 0 };

  constructor(clockHz = 416_000_000, memory?: XtensaSparseMemory, assumptions?: Partial<XtensaAssumptions> | boolean | null) {
    this.clockHz = clockHz;
    this.assumptions = resolveXtensaAssumptions(assumptions);
    this.memory = memory ?? new XtensaSparseMemory();
    // Default standalone RAM: covers the DSP SYSRAM window, the ANC
    // state structs and a stack at the top of the modelled 2 MiB window.
    this.memory.mapZero(0x04000000, 0x800000);
    this.memory.mapZero(0x06000000, 0x200000);
    this.installTimerMmio();
    this.installAudioMmio();
    this.installCMmio();
    this.reset();
  }

  /**
   * Peripheral MMIO window 0xA0000000-0xB0000000 (MODELLED, mirroring
   * the CM4 machine's store-and-return MMIO with an access log).
   * Boot evidence: clock/power init reads the 0xA211xxxx block, and a
   * delay loop polls the word at 0xA2130218 through a getter
   * (entry; memw; l32i.n a2,[a2,24]; retw with a2 = 0xA2130200),
   * looping while (now - start) <= duration — so that word is a
   * free-running timer counter. Its rate is FIRMWARE-PROVEN to be
   * 32.768 kHz: it is the same GPT block whose CM4-side wait
   * services convert millisecond arguments with arg × 32768/1000
   * (peripherals.ts model 1, Task CH), so this endpoint models
   * ticks = cycles × 32768 / clockHz against the DSP's own cycle
   * base (it previously ran microseconds at the core clock,
   * ≈12.7× fast at 416 MHz). Every other
   * address stores and reads back; accesses are logged in mmioLog
   * (capped) so unmodelled side effects stay visible rather than
   * silently succeeding. A poll on a status bit this model never
   * sets will spin and show up as a hot PC in the boot trace.
   */
  mmioLog: { write: boolean; addr: number; value: number }[] = [];
  /**
   * First-touch MMIO summary (Task CM): one entry per aligned
   * register ever touched, in first-touch order, with access
   * count — the CM4 machine's shape. The chronological mmioLog
   * above caps at 4096 and the boot's GPT delay polls saturate
   * it, after which first touches of new families were silently
   * dropped; this summary never saturates, so unmodelled
   * dependence stays visible for the whole trajectory.
   */
  mmioFirstTouch = new Map<number, { addr: number; count: number; write: boolean; firstInstruction: number }>();
  mmioFirstTouchOrder: number[] = [];
  private timerMmioStore = new Map<number, number>();

  /** Record one MMIO access in both logs (Task CM). */
  private logMmioAccess(write: boolean, addr: number, value: number): void {
    if (this.mmioLog.length < 4096) this.mmioLog.push({ write, addr, value });
    const key = (addr & ~3) >>> 0;
    const e = this.mmioFirstTouch.get(key);
    if (e) e.count++;
    else {
      this.mmioFirstTouch.set(key, { addr: key, count: 1, write, firstInstruction: this.instructions });
      this.mmioFirstTouchOrder.push(key);
    }
  }

  /** First-touch MMIO summary in first-touch order (Task CM). */
  mmioSummary(): { addr: number; count: number; write: boolean }[] {
    return this.mmioFirstTouchOrder.map((a) => {
      const e = this.mmioFirstTouch.get(a)!;
      return { addr: a, count: e.count, write: e.write };
    });
  }

  /**
   * Audio hardware register window 0xC9010000-0xC9012000 (MODELLED,
   * store-and-return with an access log — the same class as the
   * 0xA0000000 window above). Census (Task CB; full account in
   * dsp-emu/docs/peripheral-model.md): 239 L32R references to
   * 0xC901xxxx literals in the DSP main image at Ghidra scope
   * (367 refs / 177 registers at the audit's class-1 extent
   * scope, Task CM; 81 Ghidra-attributed
   * functions plus unattributed gaps), spanning offsets
   * 0x0000-0x1638 in clusters (two mirrored interface banks at
   * +0x000/+0x400, global controls at +0x900, a coefficient/table
   * upload area at +0x1000, a second control group at +0x1600);
   * zero references in all eleven corpus DSOs. Every write in the
   * image goes through the framework's masked-field setter (RAM
   * 0x0428084C: *addr = (cur & ~mask) | (value & mask), a
   * read-modify-write), so reads must return the last written
   * value; uninitialised registers read 0. The census proves NO
   * completion contract on this block: no function polls any of
   * its registers (the one backward-branch loop containing block
   * accesses is a bounded coefficient-upload loop in the OMIX
   * applier at XIP 0x0803C44C), and the configuration getter on
   * stream_init's path (XIP 0x0805D92C) performs four plain reads
   * and no writes. No status behaviour or latency is therefore
   * modelled: accesses complete immediately, and any future user
   * that does poll will spin visibly in the access log / hot-PC
   * trace rather than being handed invented hardware state.
   */
  private audioMmioStore = new Map<number, number>();

  private installAudioMmio(): void {
    const core = this;
    this.memory.addExternal(0xc9010000, 0x2000, {
      read(addr: number, size: 1 | 2 | 4): number {
        let v = core.audioMmioStore.get(addr & ~3) ?? 0;
        if (size < 4) v = (v >>> (8 * (addr & 3))) & ((1 << (8 * size)) - 1);
        core.logMmioAccess(false, addr, v);
        return v;
      },
      write(addr: number, size: 1 | 2 | 4, value: number): void {
        core.logMmioAccess(true, addr, value);
        const base = addr & ~3;
        if (size === 4) core.audioMmioStore.set(base, value >>> 0);
        else {
          const old = core.audioMmioStore.get(base) ?? 0;
          const shift = 8 * (addr & 3);
          const mask = ((1 << (8 * size)) - 1) << shift;
          core.audioMmioStore.set(base, ((old & ~mask) | ((value << shift) & mask)) >>> 0);
        }
      },
    });
  }

  /**
   * C-space register windows (Task CM triage): the census
   * proved 0xC0000000 is a genuine, heavily used register
   * block (491 L32R refs, 210 registers, offsets 0x0-0x1590;
   * reset programs region 6 identity, so these are physical
   * addresses — not pool artefacts or an alias), and
   * 0xC9000000 / 0xC9020000-0xC9050000 are sibling instances
   * of the C901 audio-interface block type (selector fn file
   * 0x271A4 returns the C902/C903/C904 bases by argument;
   * C900 carries the same +0x74 channel-enable shape as
   * 0xA0010000). All were previously unmapped, so any
   * trajectory reaching one bus-faulted. They are now
   * store-and-return over bounded spans (0x2000, mirroring
   * C901; C000's referenced offsets end at 0x1590), which is
   * the proven class for their setter-programmed control
   * fields. Named contract gaps inside C000 stay visible, not
   * invented: the bounded status poll at +0x11F8 (low field
   * == 241, 1000 tries then assert, fn file 0x24F34) will
   * spin its full bound and take the assert path on the
   * stored 0, and the counter cluster +0x1130-0x1170 /
   * +0x1230-0x1270 reads 0 (rate computations see no elapsed
   * time). The unsettled C000 >= 0x2000 population (stride-
   * 0x900 coefficient-table-shaped values) and the rest of
   * C-space remain fail-loud: guard ranges fault on read AND
   * write, closing the sparse store's write-first silent
   * allocation for this space.
   */
  private cMmioStore = new Map<number, number>();

  private installCMmio(): void {
    const core = this;
    const storeWindow = (base: number, size: number): void => {
      this.memory.addExternal(base, size, {
        read(addr: number, sz: 1 | 2 | 4): number {
          let v = core.cMmioStore.get(addr & ~3) ?? 0;
          if (sz < 4) v = (v >>> (8 * (addr & 3))) & ((1 << (8 * sz)) - 1);
          core.logMmioAccess(false, addr, v);
          return v;
        },
        write(addr: number, sz: 1 | 2 | 4, value: number): void {
          core.logMmioAccess(true, addr, value);
          const b = addr & ~3;
          if (sz === 4) core.cMmioStore.set(b, value >>> 0);
          else {
            const old = core.cMmioStore.get(b) ?? 0;
            const shift = 8 * (addr & 3);
            const mask = ((1 << (8 * sz)) - 1) << shift;
            core.cMmioStore.set(b, ((old & ~mask) | ((value << shift) & mask)) >>> 0);
          }
        },
      });
    };
    storeWindow(0xc0000000, 0x2000);
    for (const base of [0xc9000000, 0xc9020000, 0xc9030000, 0xc9040000, 0xc9050000]) {
      storeWindow(base, 0x2000);
    }
    // Fail-loud guards for the rest of the two C regions: the
    // mapped windows above are registered first and win the
    // external-range search; everything else in 0xC0000000-
    // 0xC0010000 / 0xC9000000-0xC9100000 faults on write too,
    // instead of the sparse store silently allocating a page.
    const guard = (base: number, size: number): void => {
      this.memory.addExternal(base, size, {
        read(addr: number): number {
          throw new XtensaFault("bus", 0, `Xtensa read from unmapped C-space address 0x${addr.toString(16)}`, addr);
        },
        write(addr: number): void {
          throw new XtensaFault("bus", 0, `Xtensa write to unmapped C-space address 0x${addr.toString(16)}`, addr);
        },
      });
    };
    guard(0xc0000000, 0x10000);
    guard(0xc9000000, 0x100000);
  }

  private installTimerMmio(): void {
    const core = this;
    this.memory.addExternal(0xa0000000, 0x10000000, {
      read(addr: number, size: 1 | 2 | 4): number {
        let v: number;
        if (
          addr >= 0xa2130000 && addr < 0xa2130500 && ((addr & ~3) & 0xff) === 0x18
        ) {
          // Every GPT channel counter (Task CM generalised the
          // single modelled word 0xA2130218: the DSP image also
          // reads 0xA2130418, which previously read a frozen 0,
          // and the CM4 setup helper addresses channels by
          // 0xA2130000 + ch*0x100). Same proven 32.768 kHz rate.
          v = Math.floor((core.cycles * 32_768) / Math.max(1, core.clockHz)) >>> 0;
          if (size < 4) v = (v >>> (8 * (addr & 3))) & ((1 << (8 * size)) - 1);
        } else if (addr === 0xa2130c20 || addr === 0xa2130c24) {
          v = 0; // GPT common status: hardware-owned, no expiry source yet
        } else {
          v = core.timerMmioStore.get(addr & ~3) ?? 0;
          if (size < 4) v = (v >>> (8 * (addr & 3))) & ((1 << (8 * size)) - 1);
        }
        core.logMmioAccess(false, addr, v);
        return v;
      },
      write(addr: number, size: 1 | 2 | 4, value: number): void {
        core.logMmioAccess(true, addr, value);
        const base = addr & ~3;
        if (
          (addr >= 0xa2130000 && addr < 0xa2130500 && ((addr & ~3) & 0xff) === 0x18) ||
          addr === 0xa2130c20 || addr === 0xa2130c24
        ) return; // hardware-owned counter/status: writes cannot latch
        if (size === 4) core.timerMmioStore.set(base, value >>> 0);
        else {
          const old = core.timerMmioStore.get(base) ?? 0;
          const shift = 8 * (addr & 3);
          const mask = ((1 << (8 * size)) - 1) << shift;
          core.timerMmioStore.set(base, ((old & ~mask) | ((value << shift) & mask)) >>> 0);
        }
      },
    });
  }

  // ---- image loading -------------------------------------------------

  /** Load the DSP0 segment at file-offset base 0 plus its XIP view. */
  loadSegment(bytes: Uint8Array): void {
    this.memory.loadBytes(0, bytes);
    // Flash XIP view: the segment's mover destination is flash
    // 0x14000 and the DSP executes it at 0x08014000 (the reset code's
    // scatter copies read their sources from 0x08014xxx, and literal
    // pools throughout the image carry 0x080xxxxx code addresses at
    // file_offset + 0x08014000). The +0x08010000 string view noted in
    // dsp-emu/docs/anc-control-path.md is NOT loaded as a copy: it
    // would overwrite the XIP view with shifted bytes, and no executed
    // code path has needed it; if one does, its reads fault loudly
    // instead of silently fetching the wrong bytes. The 0x84xxxxxx
    // cached alias needs no copy either — the memory store
    // canonicalises it onto the low physical space.
    this.memory.loadBytes(0x08014000, bytes);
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
    this.sr[SR.PS] = PS_WOE; // WOE (window overflow enabled), ISA bit 18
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
    this.loopFallNext = null;
    this.itlb = new Array(8).fill(null);
    this.dtlb = new Array(8).fill(null);
    this.tlbWriteLog = [];
    this.externalRegs = new Map();
    this.externalRegLog = [];
    this.windowOverflows = 0;
    this.windowUnderflows = 0;
    this.assumptionExecCounts = { densR8: 0, densR9: 0, maddnS: 0, divnS: 0, macTieLdinc: 0, feVendor: 0, traceHook: 0 };
    this.waitiLevel = null;
    this.mmioLog = [];
    this.mmioFirstTouch = new Map();
    this.mmioFirstTouchOrder = [];
    this.timerMmioStore = new Map();
    this.audioMmioStore = new Map();
    this.cMmioStore = new Map();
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
          // Airoha TIE density group, sub-opcode r=4: narrow halfword
          // load, zero-extended, no offset — a_t = *(u16 *)(a_s).
          // Identified by cross-site constraint analysis (Task AA):
          // the ctx-accessor family at RAM 0x04684B30 is the structural
          // twin of the l32i.n/l8ui variants beside it (offsets 118/114
          // exclude a word load by alignment), and the strtol-class
          // loop at RAM 0x0468CE50 requires a 16-bit load from the
          // exact addx2-computed table address (mask 0x144 has bit 8,
          // so a byte load is excluded too). Operand roles are pinned
          // by s!=t sites (file 0x468C, file 0x4558): s = base, t =
          // destination. Remaining sub-opcodes of this group stay
          // `dens?` and keep faulting — see
          // dsp-emu/docs/xtensa-execution.md.
          if (nr === 4) { ins.mnemonic = "l16ui.n"; break; }
          // Sub-opcode r=2: the sign-extending twin of r=4 —
          // `l16si.n`: a_t = *(i16 *)(a_s), no offset. Proof (Task AC):
          // it is a halfword load (paired with the r=6 store in the
          // 16-bit copy loops, pointers advancing by 2; the strtol
          // digit-table sites compute the entry address with addx2),
          // and it is not the zero-extending form — in the field-copy
          // function at file 0x36A68 an r=2 load and an r=4 load feed
          // adjacent 32-bit stack slots in the same idiom, so the two
          // encodings must differ in the only dimension a halfword
          // load has left: extension. See
          // dsp-emu/docs/xtensa-execution.md.
          if (nr === 2) { ins.mnemonic = "l16si.n"; break; }
          // Sub-opcode r=6: narrow halfword store, no offset —
          // `s16i.n`: *(u16 *)(a_s) = a_t. Proof (Task AC): the
          // setter sibling of the proven r=4 getter (file 0x4CF0)
          // computes ctx+offset in a_s, holds the value in a_t, sets
          // the boolean return BEFORE the site, and nothing else in
          // the function can write the field; the 16-bit copy loops
          // pair it with the r=2 load (loaded value flows into its
          // t operand, s is the destination pointer). Dynamic
          // confirmation on the booted core: xtensa.test.ts (the
          // setter writes exactly the addressed halfword, guard
          // semantics intact).
          if (nr === 6) { ins.mnemonic = "s16i.n"; break; }
          // Sub-opcodes r=3 / r=7: the [+2] partners of r=2 / r=6 —
          // `l16si.n` / `s16i.n` with a fixed +2 byte offset carried
          // in the immediate field (the sub-opcode encodes it; there
          // is no immediate in the encoding). Proof (Task AC): in the
          // packed-pair deinterleave at file 0x4AD6-0x4ADC an r=2 load
          // and an r=3 load feed the two output streams of one loop
          // whose source pointer advances 4 bytes per iteration with
          // no other adjustment, so r=3 must read [a_s + 2]; the
          // interleave at file 0x59FE8 stores its second source
          // stream through r=7 into a destination advancing 4 bytes
          // per iteration, so r=7 must write [a_s + 2]. Both are
          // confirmed dynamically on a fresh core in xtensa.test.ts
          // (the two firmware functions executed end-to-end on
          // constructed buffers produce exactly the interleaved /
          // deinterleaved halfword streams). r=3's extension follows
          // r=2 (its pair); no observed site discriminates it
          // independently — see dsp-emu/docs/xtensa-execution.md.
          if (nr === 3) { ins.mnemonic = "l16si.n"; ins.imm = 2; break; }
          if (nr === 7) { ins.mnemonic = "s16i.n"; ins.imm = 2; break; }
          // Sub-opcodes r=8 / r=9: narrowed by Task BG to a unary
          // halfword-domain register operation `a_t := f(a_s)`, exact
          // f NOT settled — they stay `dens?` (fail-loud) on the
          // verified track. ASSUMPTION TRACK only: when the
          // default-off switch is enabled, decode to the distinct
          // mnemonics dens.r8 / dens.r9, which execute the labelled
          // assumed semantics from emulator/xtensaAssumptions.ts
          // (defaults: r=8 sext16, r=9 zext16 — the recorded tilts).
          // With the switch off this branch is unreachable and the
          // decode below is exactly the verified one.
          if ((nr === 8 || nr === 9) && this.assumptions) {
            ins.mnemonic = nr === 8 ? "dens.r8" : "dens.r9";
            break;
          }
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
    if (op0 === 0xf) {
      // ASSUMPTION TRACK only (A5, Task DJ): the FE82/FE86 vendor
      // unary-op family — words 0xFE8s0F (r=8, t=0 constant, s =
      // the single register operand; kernel 0xFE860F, vivid module
      // 0xFE820F). On the verified track every op0=0xF word is
      // `ill`, exactly as before. With the default-off switch
      // enabled, family words decode to tiefe.nop and execute the
      // labelled least-committal assumption (no architectural
      // state change) from emulator/xtensaAssumptions.ts.
      if (
        this.assumptions?.feVendor &&
        ins.r === 8 && ins.t === 0 &&
        this.memory.read(pc + 2, 1) === 0xfe
      ) {
        ins.mnemonic = "tiefe.nop";
        ins.raw = (0xfe << 16) | w16;
        return ins;
      }
      ins.mnemonic = "ill"; return ins;
    }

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
        // ASSUMPTION TRACK only: the vendor TIE family in MAC16
        // space (op2=6, op1∈{0,2}; sibling op2=4, op1=0) — unallocated
        // in the complete stock MAC16 map (Task AV), an LDINC-role
        // streaming-pointer op in MAC kernels (first site: word
        // 0x601514 in the ANC process kernel). On the verified track
        // it falls through to mnemonic "unknown" and faults. When
        // the default-off switch is enabled it decodes to
        // mactie.ldinc and executes the labelled assumption from
        // emulator/xtensaAssumptions.ts (M[bits13:12] :=
        // *(u32 *)(a_s+4); a_s += 4 — selector position per the
        // stock LDINC layout, Task DI/DJ).
        if (
          this.assumptions?.macTieLdinc &&
          ((op2 === 6 && (op1 === 0 || op1 === 2)) || (op2 === 4 && op1 === 0))
        ) {
          ins.mnemonic = "mactie.ldinc";
          ins.literalAddress = 4;
          break;
        }
        const famByOp2: Record<number, number> = { 7: 0, 3: 1, 6: 2, 2: 3, 4: 2, 5: 2, 0: 3, 1: 3 };
        const fam = famByOp2[op2];
        if (fam === undefined) break;
        // Op groups by op1 = 4*opn + half (xspe mac16.lisp
        // *mac16-ops*: umul opn 0, mul opn 1, mula opn 2, muls
        // opn 3; the same layout is in binutils' xtensa opcode
        // tables). The muls group (op1 12..15) is stock MAC16 —
        // mac16-op :muls: ACC := ACC - sext16(a)*sext16(b) — and
        // was simply never implemented here; the vivid module's
        // word 0x4FFC24 (muls.da.hh.ldinc) surfaced the gap
        // (Task DJ). The combined .ldinc/.lddec forms follow the
        // same family treatment as mul/mula above.
        const kind = op1 <= 3 ? (fam === 0 ? "umul" : "unknown") : op1 <= 7 ? "mul" : op1 <= 11 ? "mula" : "muls";
        if (kind === "unknown") break;
        const famName = ["aa", "ad", "da", "dd"][fam];
        const suffix = ["ll", "hl", "lh", "hh"][op1 & 3];
        const ld = op2 === 4 || op2 === 0 ? ".ldinc" : op2 === 5 || op2 === 1 ? ".lddec" : "";
        ins.mnemonic = `${kind}.${famName}.${suffix}${ld}`;
        ins.sr = fam;
        ins.imm = (kind === "mula" ? 1 : 0) | (kind === "umul" ? 2 : 0) | (kind === "muls" ? 4 : 0) | ((op1 & 1) << 4) | (((op1 >> 1) & 1) << 5);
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
            // OR ar,as,at; the s==t form is the assembler's MOV ar,as.
            // Keep the mnemonic "or" so execution writes ar (the
            // narrow mov.n encoding writes its t field instead).
            case 2: ins.mnemonic = "or"; break;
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
          else if (op2 === 6 || op2 === 7) {
            // Custom set-less-than encodings (not in Ghidra's Sleigh
            // language; 331 + 33 death sites in the main image).
            // Semantics INFERRED from use sites: ar = (as < at) ? 1:0,
            // consumed by movnez/moveqz selects, boolean or/xor
            // combines, shift-amount (ssr) and direct return. The
            // signed/unsigned assignment follows the ISA's
            // even=unsigned/odd=signed pairing in this encoding group
            // (quou/quos, muluh/mulsh) and the unsigned-branch
            // contexts around op2=6 sites; a swap would only show on
            // operands straddling the sign bit, which no observed
            // site exercises — flagged here rather than hidden.
            ins.mnemonic = op2 === 6 ? "sltu" : "slt";
          }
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
          // Vendor TIE in the one unallocated slot of the FP-compare row:
          // op2 = 0xE with bits[15:12] = 1 is the Airoha DSP's
          // return-address rotation insert (see exec case "movra" and
          // dsp-emu/docs/xtensa-execution.md). Every in-image site pairs
          // it with EXTUI a_s, a_x, 30, 2 and an a0-style value in a_t.
          // Variants with bits[15:12] != 1 are unobserved and stay
          // unidentified (fail-loud).
          if (op2 === 14 && ins.r === 1) {
            ins.mnemonic = "movra";
            break;
          }
          // ASSUMPTION TRACK only (A6, Task DJ): the trace-hook
          // word (0x0B74A0 at RAM 0x046829E8) occupies this row's
          // op2=0 slot — unallocated in every stock map (Task DI).
          // On the verified track it falls through to "unknown"
          // and faults, exactly as before. With the default-off
          // switch enabled it decodes to tiehook.nop and executes
          // the labelled least-committal assumption (no-op; the
          // word's destination results are dead at the only
          // reached site) from emulator/xtensaAssumptions.ts.
          if (op2 === 0 && this.assumptions?.traceHook) {
            ins.mnemonic = "tiehook.nop";
            break;
          }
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
      this.callLog.push({ target, from: insAddr, args, returnValue: rv, stubbed: true });
      this.pc = retNext;
      return;
    }
    const args: number[] = [];
    for (let i = 0; i < 6; i++) {
      const idx = callinc + 2 + i;
      if (idx > 15) break;
      args.push(this.A(idx));
    }
    this.callLog.push({ target, from: insAddr, args, returnValue: null, stubbed: false });
    if (callinc === 0) {
      this.setA(0, retNext);
    } else {
      this.setPsCallInc(callinc / 4);
      this.setA(callinc, (((insAddr + 3) & 0x3fffffff) | ((callinc / 4) << 30)) >>> 0);
    }
    this.pc = target;
  }

  // ---- window exceptions / TLB --------------------------------------

  private windowLive(wb: number): boolean {
    return ((this.sr[SR.WINDOWSTART] >>> ((wb & 63) / 4)) & 1) !== 0;
  }

  private setWindowLive(wb: number, live: boolean): void {
    const bit = 1 << ((wb & 63) / 4);
    this.sr[SR.WINDOWSTART] = (live
      ? this.sr[SR.WINDOWSTART] | bit
      : this.sr[SR.WINDOWSTART] & ~bit) >>> 0;
  }

  /**
   * Enter a window overflow/underflow exception: EPC1 = the ENTRY/RETW
   * that could not complete (it re-executes after RFWO/RFWU), PS.OWB =
   * WindowBase before the exception, PS.EXCM = 1, WindowBase = the
   * window the handler spills/fills, PC = the firmware's handler.
   */
  private enterWindowException(kind: "overflow" | "underflow", size: number, handlerWb: number, insAddr: number): void {
    const ps = this.sr[SR.PS];
    this.sr[SR.EPC1] = insAddr >>> 0;
    this.sr[SR.EXCCAUSE] = (kind === "overflow" ? EXCCAUSE_WINDOW_OVERFLOW4 : EXCCAUSE_WINDOW_UNDERFLOW4) + (size / 4 - 1);
    this.sr[SR.PS] = ((ps & ~(0xf << PS_OWB_SHIFT)) | (((this.sr[SR.WINDOWBASE] & 63) / 4) << PS_OWB_SHIFT) | PS_EXCM) >>> 0;
    this.sr[SR.WINDOWBASE] = handlerWb & 63;
    const offset = kind === "overflow"
      ? XTENSA_VECTORS.windowOverflow[size]
      : XTENSA_VECTORS.windowUnderflow[size];
    this.pc = (this.sr[SR.VECBASE] + offset) >>> 0;
    if (kind === "overflow") this.windowOverflows++; else this.windowUnderflows++;
  }

  /**
   * ENTRY window check. Rotating to newWb claims the 16-register
   * window [newWb, newWb+16); if a live frame window starts inside
   * [newWb, newWb+12] the oldest such frame must spill first. The
   * spill size is the distance from that frame to the next live
   * frame (the call size it used: 4, 8 or 12), which is exactly the
   * register count the firmware's overflow handlers store, using
   * a(size+1) — the next frame's stack pointer — as the spill base.
   * Returns true when the exception was entered (ENTRY not done).
   */
  private entryWindowOverflow(newWb: number, insAddr: number): boolean {
    if ((this.sr[SR.PS] & (PS_WOE | PS_EXCM)) !== PS_WOE) return false;
    for (const off of [0, 4, 8, 12]) {
      const f = (newWb + off) & 63;
      if (!this.windowLive(f)) continue;
      // Distance to the next live frame determines the spill size.
      let size = 4;
      for (const d of [4, 8, 12]) {
        if (this.windowLive((f + d) & 63)) { size = d; break; }
        size = d;
      }
      this.enterWindowException("overflow", size, f, insAddr);
      return true;
    }
    return false;
  }

  /**
   * Write a region-TLB entry. The firmware programs 8 regions of
   * 512 MiB (index = as[31:29]); the PTE in at carries the physical
   * region base in [31:29] and attribute bits below (observed values
   * 2 and 4 — cacheability encoding UNKNOWN, recorded, no behavioural
   * effect in a model with no caches). Only mappings the memory
   * store can represent are accepted: identity, plus region 4 onto
   * physical 0 (the cached alias). Anything else faults loudly
   * instead of silently mistranslating. Ghidra's Sleigh defines these
   * as bodiless pcodeops, so no P-code differential oracle exists;
   * the semantics here are the ISA region model reconciled with the
   * reset code's operand values (FIRMWARE-PROVEN mapping).
   */
  private writeTlb(side: "i" | "d", pte: number, as: number, insAddr: number): void {
    const region = (as >>> 29) & 7;
    const physBase = pte & 0xe0000000;
    const identity = physBase === (region << 29);
    const cachedAlias = region === 4 && physBase === 0;
    if (!identity && !cachedAlias) {
      throw new XtensaFault(
        "unimplemented", insAddr,
        `Xtensa w${side}tlb at 0x${insAddr.toString(16)}: region ${region} -> physical 0x${physBase.toString(16)} is not a mapping the memory model can represent (identity / cached alias only)`,
        null, `w${side}tlb`,
      );
    }
    (side === "i" ? this.itlb : this.dtlb)[region] = pte >>> 0;
    this.tlbWriteLog.push({ side, region, pte: pte >>> 0, pc: insAddr });
  }

  private exec(ins: XtensaInstruction): void {
    const m = ins.mnemonic;
    const next = (ins.addr + ins.size) >>> 0;
    this.pc = next;
    const A = (i: number) => this.A(i);
    const sA = (i: number, v: number) => this.setA(i, v);
    const s32 = (v: number) => v | 0;

    // ASSUMPTION TRACK: maddn.s / divn.s execute their labelled
    // assumed semantics (below) when the default-off switch is on;
    // with it off they take the fault path exactly as before.
    const stepAssumed = this.assumptions !== null && (m === "maddn.s" || m === "divn.s");
    if ((FAULT_STUB_MNEMONICS.has(m) && !stepAssumed) || m === "break" || m === "break.n") {
      throw new XtensaFault(
        m === "break" || m === "break.n" ? "break" : m === "ill" || m === "ill.n" ? "illegal" : "unimplemented",
        ins.addr,
        `Xtensa ${m} at 0x${ins.addr.toString(16)}: ${m === "dens?" ? "unidentified density encoding (length 2, semantics unknown)" : m === "divn.s" || m === "maddn.s" ? "FP Newton-step instruction decoded (Capstone pattern) but Ghidra's language defines no semantics; refusing to guess" : "instruction is a documented faulting stub in phase 1"}`,
        null, m,
      );
    }
    if (SYNC_OPS.has(m) || CACHE_OPS.has(m) || m === "nop" || m === "nop.n") return;

    // MAC16 family (mnemonics mul./mula./muls./umul. with .ldinc/.lddec forms)
    if (m.startsWith("mul.") || m.startsWith("mula.") || m.startsWith("muls.") || m.startsWith("umul.")) {
      const fam = ins.sr;
      const accumulate = (ins.imm & 1) !== 0;
      const unsigned = (ins.imm & 2) !== 0;
      const subtract = (ins.imm & 4) !== 0; // muls group: ACC := ACC - prod (xspe mac16-op :muls)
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
      this.setAcc(accumulate ? this.getAcc() + prod : subtract ? this.getAcc() - prod : prod);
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
        const newWb = (this.sr[SR.WINDOWBASE] + rot) & 63;
        if (rot !== 0 && this.entryWindowOverflow(newWb, ins.addr)) return;
        this.sr[SR.WINDOWBASE] = newWb;
        if (rot !== 0) this.setWindowLive(newWb, true);
        sA(ins.s, (callSP - ins.imm) >>> 0);
        return;
      }
      case "retw": case "retw.n": {
        const enc = A(0);
        const back = (enc >>> 30) * 4;
        const targetWb = (this.sr[SR.WINDOWBASE] - back) & 63;
        if (
          back !== 0 &&
          (this.sr[SR.PS] & (PS_WOE | PS_EXCM)) === PS_WOE &&
          !this.windowLive(targetWb)
        ) {
          // Caller window was spilled: fill it via the firmware's
          // underflow handler, then re-execute this RETW.
          this.enterWindowException("underflow", back, targetWb, ins.addr);
          return;
        }
        this.lastReturnValue = A(2);
        if (back !== 0) this.setWindowLive(this.sr[SR.WINDOWBASE], false);
        this.sr[SR.WINDOWBASE] = targetWb;
        this.pc = ((enc & 0x3fffffff) | (ins.addr & 0xc0000000)) >>> 0;
        return;
      }
      case "rfwo": case "rfwu": {
        // Return from window overflow/underflow: the handler window
        // is marked spilled (rfwo) or live again (rfwu), WindowBase
        // returns to PS.OWB, EXCM clears, and the ENTRY/RETW at EPC1
        // re-executes. (Sleigh: PS_EXCM=0, rfwo()/rfwu() pcodeop,
        // return EPC1 — the pcodeop body is supplied here.)
        this.setWindowLive(this.sr[SR.WINDOWBASE], m === "rfwu");
        this.sr[SR.WINDOWBASE] = ((this.sr[SR.PS] >>> PS_OWB_SHIFT) & 0xf) * 4;
        this.sr[SR.PS] = (this.sr[SR.PS] & ~PS_EXCM) >>> 0;
        this.pc = this.sr[SR.EPC1];
        return;
      }
      case "rfe": case "rfue": {
        // Return from kernel/user exception. The firmware handler
        // restores PS/EPC1 from its stack frame before RFE (seen in
        // the image's exception tail), so the instruction itself only
        // clears EXCM and jumps to EPC1.
        this.sr[SR.PS] = (this.sr[SR.PS] & ~PS_EXCM) >>> 0;
        this.pc = this.sr[SR.EPC1];
        return;
      }
      case "rfi": {
        const level = ins.imm & 0xf;
        if (level >= 2 && level <= 7) {
          this.sr[SR.PS] = this.sr[SR.EPS2 + (level - 2)];
          this.pc = this.sr[SR.EPC1 + (level - 1)];
        } else {
          throw new XtensaFault("unimplemented", ins.addr, `Xtensa rfi ${level} at 0x${ins.addr.toString(16)}: level outside 2-7`, null, m);
        }
        return;
      }
      case "waiti": {
        // Idle until an interrupt at/above the level. No interrupt
        // source is modelled yet, so this is an honest idle stop
        // (the RTOS idle task reaching WAITI is a boot milestone,
        // not a fault). PS.INTLEVEL takes the wait level.
        this.waitiLevel = ins.imm & 0xf;
        this.sr[SR.PS] = ((this.sr[SR.PS] & ~PS_INTLEVEL) | this.waitiLevel) >>> 0;
        this.halted = "idle-waiti";
        return;
      }
      // -- region TLB maintenance (see writeTlb for grading)
      case "witlb": this.writeTlb("i", A(ins.t), A(ins.s), ins.addr); return;
      case "wdtlb": this.writeTlb("d", A(ins.t), A(ins.s), ins.addr); return;
      case "iitlb": this.itlb[(A(ins.s) >>> 29) & 7] = null; return;
      case "idtlb": this.dtlb[(A(ins.s) >>> 29) & 7] = null; return;
      case "ritlb1": sA(ins.t, this.itlb[(A(ins.s) >>> 29) & 7] ?? 0); return;
      case "rdtlb1": sA(ins.t, this.dtlb[(A(ins.s) >>> 29) & 7] ?? 0); return;
      case "ritlb0": case "rdtlb0":
        // Virtual entry: region base (ASID bits MODELLED as zero).
        sA(ins.t, A(ins.s) & 0xe0000000);
        return;
      case "pitlb": case "pdtlb": {
        const table = m === "pitlb" ? this.itlb : this.dtlb;
        const region = (A(ins.s) >>> 29) & 7;
        // Probe: region index on hit, all-ones on miss (MODELLED).
        sA(ins.t, table[region] === null ? 0xffffffff : region);
        return;
      }
      // -- external registers (MODELLED register file; side effects of
      //    the real external space are UNKNOWN, accesses are logged)
      case "rer": {
        const addr = A(ins.s);
        const value = this.externalRegs.get(addr) ?? 0;
        this.externalRegLog.push({ write: false, addr, value, pc: ins.addr });
        sA(ins.t, value);
        return;
      }
      case "wer": {
        const addr = A(ins.s);
        const value = A(ins.t);
        this.externalRegs.set(addr, value);
        this.externalRegLog.push({ write: true, addr, value, pc: ins.addr });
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
      case "l16ui": case "l16ui.n": sA(ins.t, this.load((A(ins.s) + ins.imm) >>> 0, 2)); return;
      case "l16si": case "l16si.n": sA(ins.t, sext(this.load((A(ins.s) + ins.imm) >>> 0, 2), 16)); return;
      case "l32i": case "l32i.n": case "l32ai": case "l32e":
        sA(ins.t, this.load((A(ins.s) + ins.imm) >>> 0, 4)); return;
      case "s8i": this.store((A(ins.s) + ins.imm) >>> 0, 1, A(ins.t)); return;
      case "s16i": case "s16i.n": this.store((A(ins.s) + ins.imm) >>> 0, 2, A(ins.t)); return;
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
      case "mactie.ldinc": {
        // ASSUMPTION — not evidence (emulator/xtensaAssumptions.ts):
        // the MAC16-space TIE family as an LDINC-role op,
        // M[bits13:12] := *(u32 *)(a_s + 4); a_s := a_s + 4. The
        // selector position is the stock LDINC layout's w field
        // (bits[13:12] = ins.r & 3), per Task DI/DJ; at the reached
        // site (0x601514) it selects the same register (M1) as the
        // earlier t-field reading. Reachable only with the
        // default-off assumption switch enabled.
        if (!this.assumptions?.macTieLdinc) break;
        const ptr = (A(ins.s) + 4) >>> 0;
        this.sr[SR.M0 + (ins.r & 3)] = this.load(ptr, 4);
        sA(ins.s, ptr);
        this.assumptionExecCounts.macTieLdinc++;
        return;
      }
      case "tiefe.nop": {
        // ASSUMPTION — not evidence (emulator/xtensaAssumptions.ts,
        // A5): the FE82/FE86 vendor unary-op family modelled as
        // changing NO architectural state — the register's weakest
        // assumption (see the module for the site census and why
        // anything stronger would invent semantics). Reachable
        // only with the default-off assumption switch enabled.
        if (!this.assumptions?.feVendor) break;
        this.assumptionExecCounts.feVendor++;
        return;
      }
      case "tiehook.nop": {
        // ASSUMPTION — not evidence (emulator/xtensaAssumptions.ts,
        // A6): the trace-hook word 0x0B74A0 modelled as a no-op —
        // its destination results (a7/f7) are dead at the only
        // reached site. Reachable only with the default-off
        // assumption switch enabled.
        if (!this.assumptions?.traceHook) break;
        this.assumptionExecCounts.traceHook++;
        return;
      }
      case "dens.r8": case "dens.r9": {
        // ASSUMPTION — not evidence (emulator/xtensaAssumptions.ts):
        // density sub-opcodes r=8 / r=9 as the assumed unary
        // halfword-extension `a_t := f(a_s)` (defaults sext16 /
        // zext16, the Task BG tilts). Reachable only with the
        // default-off assumption switch enabled.
        if (!this.assumptions) break;
        const kind = m === "dens.r8" ? this.assumptions.densR8 : this.assumptions.densR9;
        sA(ins.t, xtensaDensExtend(kind, A(ins.s)));
        if (m === "dens.r8") this.assumptionExecCounts.densR8++;
        else this.assumptionExecCounts.densR9++;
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
      case "sltu": sA(ins.r, A(ins.s) < A(ins.t) ? 1 : 0); return;
      case "slt": sA(ins.r, s32(A(ins.s)) < s32(A(ins.t)) ? 1 : 0); return;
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
      case "maddn.s": {
        // ASSUMPTION — not evidence (emulator/xtensaAssumptions.ts):
        // the FP Newton-step op with the assumed formula (default
        // "plus": fr := fr + fs·ft — xspe's published formula, per
        // Task DI; the local sign-flipped candidates and the QEMU
        // sequence-NOP reading stay selectable). Reachable only
        // with the default-off assumption switch enabled;
        // otherwise the FAULT_STUB path above throws first.
        if (!this.assumptions) break;
        this.setF(ins.r, xtensaMaddnValue(this.assumptions.maddnS, this.F(ins.r), this.F(ins.s), this.F(ins.t)));
        this.assumptionExecCounts.maddnS++;
        return;
      }
      case "divn.s": {
        // ASSUMPTION — not evidence (emulator/xtensaAssumptions.ts):
        // the sibling Newton-step op executed as a no-op — QEMU's
        // sequence model (Task DI): the sequence's real arithmetic
        // lives in the div/sqrt seed helpers, none of which occur
        // in the corpus, and no per-instruction formula is
        // published. No credible corpus site exists (Task CC).
        // Reachable only with the switch enabled.
        if (!this.assumptions?.divnS) break;
        this.assumptionExecCounts.divnS++;
        return;
      }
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
      // Vendor TIE "movra" (our name; the vendor mnemonic is unknown):
      // a_t = (a_t & 0x3FFFFFFF) | ((a_s & 3) << 30) — insert the 2-bit
      // window-rotation (CALLINC) field from a_s into bits[31:30] of the
      // return-address-like value in a_t, in place; a_s is read-only.
      // This is the MAKE_RA_FOR_CALL idiom: every firmware site first
      // extracts bits[31:30] of a saved RA with EXTUI (pos 30, size 2)
      // into a_s, and the value consumed afterwards is always a_t.
      // Proven from four independent RTOS call-site data flows; see
      // dsp-emu/docs/xtensa-execution.md (Unknown 2).
      case "movra": sA(ins.t, (A(ins.t) & 0x3fffffff) | ((A(ins.s) & 3) << 30)); return;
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
    // Zero-overhead loop wrap: checked at the LEND boundary, and
    // only when LEND is reached by sequential fall-through from the
    // loop body's last instruction. A taken branch/jump/call/return
    // whose target is LEND is the compiler's early loop exit (the
    // strchr idiom in the DSP framework: `beq match, LEND` with the
    // epilogue at LEND) and must NOT wrap — loop-back is suppressed
    // for control transfers into LEND, and the firmware relies on
    // it. Proof: under the previous any-arrival wrap, the booted
    // core's strchr returned a match only when the match coincided
    // with count exhaustion ('z' in a 36-count scan, '9' in a
    // 10-count scan), which falsified the strtol battery; see
    // dsp-emu/docs/xtensa-execution.md.
    if (this.loopArmed && this.pc === this.sr[SR.LEND]) {
      if (this.loopFallNext === this.pc && this.sr[SR.LCOUNT] > 0) {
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
    this.loopFallNext = (ins.addr + ins.size) >>> 0;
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
  /**
   * Boot from reset (PC = image base, as the ROM/preloader release
   * leaves it) until the core halts/faults/idles or the instruction
   * budget runs out. This is the fuller-boot path: reset code, TLB
   * programming, scatter copy, RTOS start.
   */
  boot(maxInstructions = 10_000_000): XtensaRunResult & {
    windowOverflows: number;
    windowUnderflows: number;
    waitiLevel: number | null;
  } {
    this.reset();
    this.returnTrap = 0x0f000000;
    this.pc = 0;
    let n = 0;
    while (!this.halted && n < maxInstructions) {
      if (this.stepOne() === 0 && !this.halted) break;
      n++;
    }
    if (!this.halted && n >= maxInstructions) this.halted = "instruction-limit";
    return {
      status: this.halted ?? "running",
      returnValue: this.lastReturnValue,
      cycles: this.cycles,
      instructions: this.instructions,
      faultInfo: this.faultInfo,
      calls: this.callLog,
      windowOverflows: this.windowOverflows,
      windowUnderflows: this.windowUnderflows,
      waitiLevel: this.waitiLevel,
    };
  }

  runFunction(entry: number, args: number[] = [], opts: XtensaRunOptions = {}): XtensaRunResult {
    const max = opts.maxInstructions ?? 1_000_000;
    const stackTop = (opts.stackTop ?? 0x045ff000) >>> 0;
    this.reset();
    this.returnTrap = (opts.returnTrap ?? 0x0f000000) >>> 0;
    if ((opts.callMode ?? "call8") === "call8") {
      this.setPsCallInc(2);
      this.setA(1, stackTop);
      this.setA(8, ((this.returnTrap & 0x3fffffff) | 0x80000000) >>> 0);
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

  /**
   * Invoke a firmware entry point on the LIVE (already booted) core,
   * debugger-style: builds the same synthetic CALL8 frame runFunction
   * uses, but WITHOUT reset() — memory, TLB state, SRs and every
   * firmware data structure the boot built stay in place, which is
   * what stream/ANC entry points require (they operate on state the
   * boot initialised). The interrupted context is ABANDONED, not
   * resumed: the callee's window rotations and spills proceed exactly
   * as firmware code dictates (overflow/underflow vectors are the
   * firmware's own), but this method does not restore the interrupted
   * task's register window afterwards — it restores only PC, PS,
   * windowBase and the return trap so the core object stays coherent
   * for inspection and further callLive invocations. The stack is
   * harness scratch (default: top of the modelled SYSRAM window, the
   * same region runFunction uses on a fresh core); callers that need
   * the region provably untouched must check it before calling.
   * Status/fault reporting matches runFunction.
   */
  callLive(entry: number, args: number[] = [], opts: XtensaRunOptions = {}): XtensaRunResult {
    const max = opts.maxInstructions ?? 1_000_000;
    const stackTop = (opts.stackTop ?? 0x045ff000) >>> 0;
    const savedPc = this.pc;
    const savedPs = this.sr[SR.PS];
    const savedWindowBase = this.sr[SR.WINDOWBASE];
    const savedTrap = this.returnTrap;
    const savedLoop = this.loopArmed;
    const savedLoopFall = this.loopFallNext;
    this.returnTrap = (opts.returnTrap ?? 0x0f000000) >>> 0;
    this.halted = null;
    this.faultInfo = null;
    this.lastFault = null;
    this.lastReturnValue = null;
    this.setPsCallInc(2);
    this.setA(1, stackTop);
    this.setA(8, ((this.returnTrap & 0x3fffffff) | 0x80000000) >>> 0);
    args.forEach((v, i) => { if (i < 6) this.setA(10 + i, v); });
    this.pc = entry >>> 0;
    let n = 0;
    while (!this.halted && n < max) {
      if (this.stepOne() === 0 && !this.halted) break;
      n++;
    }
    if (!this.halted && n >= max) this.halted = "instruction-limit";
    const result: XtensaRunResult = {
      status: this.halted ?? "running",
      returnValue: this.lastReturnValue,
      cycles: this.cycles,
      instructions: this.instructions,
      faultInfo: this.faultInfo,
      calls: this.callLog,
    };
    // Restore control state (not the register window — see docstring).
    this.pc = savedPc;
    this.sr[SR.PS] = savedPs;
    this.sr[SR.WINDOWBASE] = savedWindowBase;
    this.returnTrap = savedTrap;
    this.loopArmed = savedLoop;
    this.loopFallNext = savedLoopFall;
    this.halted = null;
    this.faultInfo = null;
    return result;
  }
}
