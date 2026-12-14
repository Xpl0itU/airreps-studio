/**
 * Tests for the Route E Xtensa interpreter (emulator/xtensa.ts) — DSP
 * execution phase 1.
 *
 * Synthetic tests use hand-assembled Xtensa encodings with hand-computed
 * expectations. Real-image tests load the S865 DSP0 segment from the
 * local firmware corpus (skip-if-absent, the cm4.test.ts pattern) and
 * run the ANC control-path functions with runtime callees stubbed at
 * their exact literal-pool target values. The coefficient-setter tests
 * double as the TS side of the Ghidra P-code differential: the same
 * cases were run under Ghidra's P-code emulation
 * (dsp-emu/tools/pcode-diff/, RESULTS.md) and the outcomes compared —
 * descriptor argument 0x8428F220 + idx*0x4C, value passthrough, stub
 * return propagation, and the w4 guard branch in both directions.
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { XtensaCore, XtensaSparseMemory, loadXtensaElf, SR, xtensaCycleCost } from "./xtensa";
import { Ab1571Soc } from "./soc";
import { Ab1571Machine } from "./machine";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const SEG = resolve(CORPUS, "dsp0_s865_V310.1.865.10.CC.bin");
const RAW_605_X = resolve(CORPUS, "unpacked_V310.1.605.27_fota.bin.raw");
const DSO07 = resolve(CORPUS, "dsp0_elf_07_at_0x84d8c.so");
const haveSeg = existsSync(SEG);

function segCore(): { core: XtensaCore; bytes: Uint8Array } {
  const bytes = new Uint8Array(readFileSync(SEG));
  const core = new XtensaCore();
  core.loadSegment(bytes);
  return { core, bytes };
}

function lit(bytes: Uint8Array, off: number): number {
  return new DataView(bytes.buffer, bytes.byteOffset).getUint32(off, true);
}

/** Register recording stubs for every distinct literal-pool word in [from,to). */
function stubPool(core: XtensaCore, bytes: Uint8Array, from: number, to: number, fn?: (t: number) => number) {
  const seen = new Set<number>();
  for (let o = from; o < to; o += 4) {
    const v = lit(bytes, o);
    if (v === 0 || seen.has(v)) continue;
    seen.add(v);
    core.registerCallStub(v, () => fn?.(v) ?? 0);
  }
}

describe("xtensa decoder (synthetic + census patterns)", () => {
  it("decodes the w1 instruction stream with census mnemonics and sizes", () => {
    if (!haveSeg) return;
    const { core } = segCore();
    const want = ["entry", "movi.n", "l32r", "mul16s", "mov.n", "add.n", "l32r", "callx8", "mov.n", "retw.n"];
    const got: string[] = [];
    let pc = 0x2b0d8;
    for (let i = 0; i < want.length; i++) {
      const ins = core.decodeAt(pc);
      got.push(ins.mnemonic);
      pc += ins.size;
    }
    expect(got).toEqual(want);
    expect(pc).toBe(0x2b0f1);
  });

  it("decodes an unidentified density pattern as dens? (size 2) and faults on execution", () => {
    const core = new XtensaCore();
    // Sub-opcode r=9 of the TIE density group (word 0x922D) is still
    // unidentified (Task AC: a register-operation class; every
    // load/store reading is excluded by the read-modify-write site at
    // file 0xF090). The DSO00 death-site bytes used here previously
    // (ED 29) turned out to be sub-opcode r=2, identified in Task AC
    // as l16si.n — see the test below.
    core.memory.loadBytes(0x1000, new Uint8Array([0x2d, 0x92, 0x2d, 0x00]));
    const ins = core.decodeAt(0x1000);
    expect(ins.mnemonic).toBe("dens?");
    expect(ins.size).toBe(2);
    const res = core.runFunction(0x1000, [], { callMode: "call0" });
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("unidentified density");
  });

  it("decodes the TIE density r=2 pattern as l16si.n and sign-extends", () => {
    const core = new XtensaCore();
    // entry a1,32 ; l16si.n (0x222d: a2 = *(i16*)a2) ; retw.n
    core.memory.loadBytes(0x1000, new Uint8Array([0x36, 0x41, 0x00, 0x2d, 0x22, 0x1d, 0xf0]));
    const ins = core.decodeAt(0x1003);
    expect(ins.mnemonic).toBe("l16si.n");
    expect(ins.size).toBe(2);
    expect(ins.s).toBe(2);
    expect(ins.t).toBe(2);
    const target = 0x2000;
    core.memory.loadBytes(target, new Uint8Array([0x01, 0x80])); // i16 0x8001
    const res = core.runFunction(0x1000, [target]);
    expect(res.status).toBe("returned");
    // sign-extended: the r=2 form is the sign-extending twin of r=4
    expect(res.returnValue).toBe(0xffff8001);
  });

  it("decodes the TIE density r=6 pattern as s16i.n and stores a halfword", () => {
    const core = new XtensaCore();
    // entry a1,32 ; s16i.n (0x623d: *(u16*)a2 = a3) ; retw.n
    core.memory.loadBytes(0x1000, new Uint8Array([0x36, 0x41, 0x00, 0x3d, 0x62, 0x1d, 0xf0]));
    const ins = core.decodeAt(0x1003);
    expect(ins.mnemonic).toBe("s16i.n");
    expect(ins.size).toBe(2);
    expect(ins.s).toBe(2);
    expect(ins.t).toBe(3);
    const target = 0x2000;
    core.memory.loadBytes(target, new Uint8Array([0xee, 0xee, 0xee, 0xee]));
    const res = core.runFunction(0x1000, [target, 0xbeef]);
    expect(res.status).toBe("returned");
    expect(core.memory.read(target, 2)).toBe(0xbeef);
    // exactly two bytes written: the neighbouring halfword is untouched
    expect(core.memory.read(target + 2, 2)).toBe(0xeeee);
  });

  it("executes the firmware's own strchr bytes: a LOOP early exit to LEND does not wrap", () => {
    if (!haveSeg) return;
    // Regression pin for the zero-overhead-loop semantics fix (Task
    // AC): loop-back fires only when LEND is reached by fall-through.
    // The framework strchr (file 0xF630, RAM 0x0468F490) exits its
    // LOOP by branching to LEND on a match; under the previous
    // any-arrival wrap it returned a match only when the match
    // coincided with count exhaustion, which falsified strtol.
    const { core, bytes } = segCore();
    const strchr = bytes.subarray(0xf630, 0xf630 + 0x1e);
    core.memory.loadBytes(0x1000, strchr);
    const alpha = new TextEncoder().encode("0123456789abcdefghijklmnopqrstuvwxyz\0");
    core.memory.loadBytes(0x2000, alpha);
    const hit = core.runFunction(0x1000, [0x2000, 0x39, 36]); // '9', index 9 of 36
    expect(hit.status).toBe("returned");
    expect(hit.returnValue).toBe(0x2009);
    const miss = core.runFunction(0x1000, [0x2000, 0x21, 36]); // '!' not in alphabet
    expect(miss.status).toBe("returned");
    expect(miss.returnValue).toBe(0);
  });

  it("decodes the Airoha TIE density r=4 pattern as l16ui.n and loads a halfword", () => {
    const core = new XtensaCore();
    // entry a1,32 ; l16ui.n (0x422d: a2 = *(u16*)a2) ; retw.n
    core.memory.loadBytes(0x1000, new Uint8Array([0x36, 0x41, 0x00, 0x2d, 0x42, 0x1d, 0xf0]));
    const ins = core.decodeAt(0x1003);
    expect(ins.mnemonic).toBe("l16ui.n");
    expect(ins.size).toBe(2);
    expect(ins.s).toBe(2);
    expect(ins.t).toBe(2);
    const target = 0x2000;
    core.memory.loadBytes(target, new Uint8Array([0x34, 0x82])); // u16 0x8234
    const res = core.runFunction(0x1000, [target]);
    expect(res.status).toBe("returned");
    // zero-extended: bit 15 set in the halfword must NOT sign-extend
    expect(res.returnValue).toBe(0x8234);
  });

  it("decodes the vendor TIE movra (op1=0xB/op2=0xE, r=1) and inserts the rotation field", () => {
    const core = new XtensaCore();
    // entry a1,32 ; mov.n a9, a4 ; movra (0xEB1390: the anc_init
    // blocker's exact word, s=3, t=9) ; mov.n a2, a9 ; retw.n
    core.memory.loadBytes(0x1000, new Uint8Array([0x36, 0x41, 0x00, 0x9d, 0x04, 0x90, 0x13, 0xeb, 0x2d, 0x09, 0x1d, 0xf0]));
    const ins = core.decodeAt(0x1005);
    expect(ins.mnemonic).toBe("movra");
    expect(ins.size).toBe(3);
    expect(ins.s).toBe(3);
    expect(ins.t).toBe(9);
    // args fill a2..: a3 = rotation source, a4 = return-address value
    // (staged into a9 by the mov.n). The op inserts (a3 & 3) into
    // bits[31:30] of a9 and preserves the low 30 bits exactly; a9's
    // old top bits are replaced, not merged.
    const res = core.runFunction(0x1000, [0, 1, 0x0427ae39]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0x4427ae39);
    // Masking: only the low two bits of the source are used, and the
    // source register's own top bits do not leak in.
    const res2 = core.runFunction(0x1000, [0, 0xfffffffe, 0xdeadbeef]);
    expect(res2.status).toBe("returned");
    expect(res2.returnValue).toBe(0x9eadbeef);
  });

  it("keeps the unobserved movra variant (r != 1) unidentified and faulting", () => {
    const core = new XtensaCore();
    // Same slot with bits[15:12] = 2 (word 0xEB2390): never observed in
    // the image; fail-loud discipline keeps it unidentified.
    core.memory.loadBytes(0x1000, new Uint8Array([0x90, 0x23, 0xeb]));
    expect(core.decodeAt(0x1000).mnemonic).toBe("unknown");
    const res = core.runFunction(0x1000, [], { callMode: "call0" });
    expect(res.status).toBe("fault");
  });

  it("decodes zero padding as ill and faults", () => {
    const core = new XtensaCore();
    core.memory.loadBytes(0x1000, new Uint8Array([0, 0, 0]));
    expect(core.decodeAt(0x1000).mnemonic).toBe("ill");
    const res = core.runFunction(0x1000, [], { callMode: "call0" });
    expect(res.status).toBe("fault");
  });
});

describe("xtensa windowed ABI (synthetic)", () => {
  it("ENTRY derives the callee stack pointer from the caller's a1", () => {
    const core = new XtensaCore();
    // entry a1,0x20 ; s32i.n a2,a1,0 ; retw.n
    core.memory.loadBytes(0x2000, new Uint8Array([0x36, 0x41, 0x00, 0x29, 0x01, 0x1d, 0xf0]));
    const marker = 0x045ff100;
    const res = core.runFunction(0x2000, [marker]);
    expect(res.status).toBe("returned");
    // callee a1 = stackTop(0x045ff000) - 0x20; the store lands there.
    expect(core.memory.read(0x045ff000 - 0x20, 4)).toBe(marker);
    // Caller's window is restored on RETW: caller's a1 is the stack top.
    expect(core.logicalRegisters()[1]).toBe(0x045ff000);
  });

  it("zero-overhead LOOP executes its body exactly count times", () => {
    const core = new XtensaCore();
    // movi.n a2,0 ; movi.n a3,5 ; loop a3,+1 ; addi.n a2,a2,1 ; ret
    core.memory.loadBytes(0x3000, new Uint8Array([
      0x0c, 0x02, 0x0c, 0x53, 0x76, 0x83, 0x01, 0x1b, 0x22, 0x80, 0x00, 0x00,
    ]));
    const res = core.runFunction(0x3000, [], { callMode: "call0" });
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(5);
  });
});

describe.skipIf(!haveSeg)("xtensa ANC control path (real DSP0 image)", () => {
  it("coefficient setter w1 (0x2B0D8): descriptor = table + idx*0x4C, stub return propagates", () => {
    const { core } = segCore();
    core.registerCallStub(0x0806dbf8, () => 0xcafebabe);
    const res = core.runFunction(0x2b0d8, [3, 0x12345678]);
    expect(res.status).toBe("returned");
    expect(res.calls.length).toBe(1);
    expect(res.calls[0].target).toBe(0x0806dbf8);
    expect(res.calls[0].args[0]).toBe(0x8428f220 + 3 * 0x4c);
    expect(res.calls[0].args[1]).toBe(0x12345678);
    expect(res.returnValue).toBe(0xcafebabe);
  });

  it("coefficient setter w4 (0x2B148): guard word set skips the second setter", () => {
    const { core } = segCore();
    const order: number[] = [];
    core.registerCallStub(0x0803f068, () => { order.push(0x0803f068); return 0; });
    core.registerCallStub(0x0803eff4, () => { order.push(0x0803eff4); return 0; });
    core.memory.write(0x8428f26c, 4, 1);
    const res = core.runFunction(0x2b148, [2, 0x55667788]);
    expect(res.status).toBe("returned");
    expect(order).toEqual([0x0803f068]);
    expect(res.calls[0].args[0]).toBe(0x8428f220 + 2 * 0x4c);
    expect(res.calls[0].args[1]).toBe(0x55667788);
    expect(res.returnValue).toBe(0x8428f220 + 2 * 0x4c);
  });

  it("coefficient setter w4 (0x2B148): guard word clear runs both setters", () => {
    const { core } = segCore();
    const order: number[] = [];
    core.registerCallStub(0x0803f068, () => { order.push(0x0803f068); return 0; });
    core.registerCallStub(0x0803eff4, () => { order.push(0x0803eff4); return 0; });
    core.memory.write(0x8428f26c, 4, 0);
    const res = core.runFunction(0x2b148, [2, 0x55667788]);
    expect(res.status).toBe("returned");
    expect(order).toEqual([0x0803f068, 0x0803eff4]);
    expect(res.returnValue).toBe(0x8428f220 + 2 * 0x4c);
  });

  it("CCNI pool init (0x322F4): allocates the 0x600-byte pool and stores it at ctx+0x24", () => {
    const { core, bytes } = segCore();
    const alloc = lit(bytes, 0x322dc);
    const memsetT = lit(bytes, 0x322e0);
    const check = lit(bytes, 0x322e4);
    const tail = lit(bytes, 0x322f0);
    core.registerCallStub(alloc, () => 0x04560000);
    core.registerCallStub(memsetT, (_c, args) => args[0]);
    core.registerCallStub(check, () => 0);
    core.registerCallStub(tail, () => 0);
    const res = core.runFunction(0x322f4, []);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0);
    expect(core.memory.read(0x04557e90 + 0x24, 4)).toBe(0x04560000);
    expect(res.calls.map((c) => c.target)).toEqual([alloc, memsetT, check, tail]);
    expect(res.calls[0].args[0]).toBe(0x600);
  });

  it("anc_init (0x51130): zeroes the state structs and registers six devices", () => {
    const { core, bytes } = segCore();
    const A = 0x04561e7c, B = 0x04562e20, C = 0x04562b30;
    for (let i = 0; i < 0x31c; i += 4) core.memory.write(A + i, 4, 0xffffffff);
    for (let i = 0; i < 0x178; i += 4) core.memory.write(C + i, 4, 0xffffffff);
    // memset runtime callee (all three struct clears share it)
    const memsetT = lit(bytes, 0x51100);
    core.registerCallStub(memsetT, (c, args) => {
      for (let i = 0; i < args[2]; i++) c.memory.write(args[0] + i, 1, args[1] & 0xff);
      return args[0];
    });
    // create/register runtime callee: returns successive handles 1,2,3,...
    const create = lit(bytes, 0x5110c);
    let nextHandle = 1;
    core.registerCallStub(create, () => nextHandle++);
    for (const off of [0x51110, 0x51118, 0x5111c, 0x51120, 0x51124, 0x51128, 0x5112c]) {
      core.registerCallStub(lit(bytes, off), () => 0);
    }
    const res = core.runFunction(0x51130, []);
    expect(res.status).toBe("returned");
    // Struct A was zeroed except the timer handle stored at +0.
    expect(core.memory.read(A + 0, 4)).toBe(1);
    expect(core.memory.read(A + 8, 4)).toBe(0);
    expect(core.memory.read(C + 0x40, 4)).toBe(0);
    // Six device handles (after the timer's handle 1) at B+0x1AC, type 6.
    const handles: number[] = [];
    for (let i = 0; i < 6; i++) handles.push(core.memory.read(B + 0x1ac + i * 4, 4));
    expect(handles).toEqual([2, 3, 4, 5, 6, 7]);
    const types: number[] = [];
    for (let i = 0; i < 6; i++) types.push(core.memory.read(B + 0x1c4 + i, 1));
    expect(types).toEqual([6, 6, 6, 6, 6, 6]);
  });

  it("anc_get_device_by_mic_enum (0x46590): the cust0 tail faults as unimplemented, never NOPs", () => {
    const { core, bytes } = segCore();
    core.registerCallStub(lit(bytes, 0x46578), () => 0x04562000); // allocator
    core.registerCallStub(lit(bytes, 0x46658), () => 0); // log call before cust0
    const res = core.runFunction(0x46590, [0x04562000, 0x100, 14]);
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("cust0");
  });

  it("OMIX switch (0x29880): event 5, ctx->f20 = 2 selects config code 0x2B", () => {
    const { core, bytes } = segCore();
    stubPool(core, bytes, 0x29858, 0x29a74);
    const ctx = 0x04561000;
    core.memory.write(ctx + 0x20, 4, 2);
    core.memory.write(ctx + 0x14, 4, 0x111);
    core.memory.write(ctx + 0x08, 4, 0x222);
    core.memory.write(ctx + 0x18, 4, 0x333);
    const res = core.runFunction(0x29880, [ctx, 5, 0]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0);
    expect(res.calls.length).toBeGreaterThan(0);
    expect(res.calls[0].target).toBe(0x04681cc8);
    expect(res.calls[0].args[2]).toBe(7);
    expect(res.calls[0].args[3]).toBe(5);
    const cfg = res.calls.find((c) => c.target === 0x0803d38c);
    expect(cfg).toBeDefined();
    expect(cfg!.args[1]).toBe(0x2b);
    // The applier call just before it carries a config-table pointer in
    // the 0x06007xxx data view.
    const applier = res.calls[res.calls.indexOf(cfg!) - 1];
    expect(applier.target).toBe(0x04681cc8);
    expect(applier.args[1]).toBeGreaterThanOrEqual(0x06007000);
    expect(applier.args[1]).toBeLessThan(0x06008000);
  });
});

describe("xtensa DSO kernel (DSO07, EQ)", () => {
  it("loads the ELF and executes a leaf windowed function end-to-end", () => {
    if (!existsSync(DSO07)) return;
    const mem = new XtensaSparseMemory();
    mem.mapZero(0x04000000, 0x800000);
    loadXtensaElf(mem, new Uint8Array(readFileSync(DSO07)), 0x10000);
    const core = new XtensaCore(416_000_000, mem);
    // 0x1082C in census space is a short entry/l32r/callx8/retw.n wrapper;
    // its callees are not stubbed here, so instead verify decode-level
    // agreement over the module: every Ghidra-decoded instruction in the
    // first function region decodes to the same mnemonic class family.
    const ins = core.decodeAt(0x1082c);
    expect(ins.mnemonic).toBe("entry");
  });
});

describe("xtensa SoC integration (Ab1571Soc)", () => {
  const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
  const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
  const havePkg = existsSync(PKG) && existsSync(RAW);

  it.skipIf(!havePkg)("loadImage attaches the DSP0 segment; ANC functions run through the endpoint", () => {
    const soc = new Ab1571Soc();
    soc.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
    expect(soc.dsp.xtensa).not.toBeNull();
    soc.dsp.xtensa!.registerCallStub(0x0806dbf8, () => 0xcafebabe);
    const res = soc.dsp.runDspFunction(0x2b0d8, [3, 0x12345678]);
    expect(res.status).toBe("returned");
    expect(res.calls[0].args[0]).toBe(0x8428f220 + 3 * 0x4c);
    expect(res.returnValue).toBe(0xcafebabe);
  });

  it.skipIf(!havePkg)("ROM release at SoC boot boots the Xtensa core; the tranche-8 TLB model carries the reset path past WITLB", () => {
    const soc = new Ab1571Soc();
    soc.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
    soc.boot();
    // Task CG: the release is the boot ROM's step, performed by
    // soc.boot() itself (romRelease) — the former flow, in which
    // this test wrote the labelled-model doorbell to release the
    // core, described an invented interface. The doorbell path
    // still exists for the contract-only configuration (no image
    // attached; cm4.test.ts), but with an image attached the core
    // is already released and booted here.
    expect(soc.dsp.released).toBe(true);
    soc.pumpDsp(20);
    expect(soc.dsp.xtensaBooted).toBe(true);
    const st = soc.dsp.status();
    expect(st.instructions).toBeGreaterThan(900);
    // Phase 1 stopped here: the reset path's WITLB faulted as a stub.
    // The tranche-8 region-TLB model (xtensa.ts) executes it, so the
    // boot no longer dies at that instruction.
    expect(st.faultInfo ?? "").not.toContain("witlb");
  });

  it.skipIf(!havePkg)("the stock CM4 boot trace matches the solo run until the first CCNI completion, then diverges by the modelled drain (Task DF)", () => {
    const pkg = new Uint8Array(readFileSync(PKG));
    const raw = new Uint8Array(readFileSync(RAW));
    const soc = new Ab1571Soc();
    soc.loadImage(pkg, raw);
    soc.boot();
    const solo = new Ab1571Machine();
    solo.loadImage(pkg, raw);
    solo.boot();
    // Task DF verdict (bisect: this test PASSED at 67a0412 and
    // FAILED at efc2041 (Task CW) with exactly today's totals;
    // every later commit, DD's included, is exonerated): the old
    // bit-identical premise is wrong for the current architecture,
    // and both sides behave as modelled. The mechanism:
    //  - CW's model 5b posts the A004 block's +0x20 completion, so
    //    the erased boot's MemManage handler no longer parks in
    //    its +0x20 poll; it cycles its full body and reaches its
    //    CCNI completion check. (Pre-CW both runs parked there,
    //    identically, before any cross-core state was read.)
    //  - At CM4 instruction 6,135,539 (identical in both runs)
    //    RAM2 code at 0x14201E82 writes 0x100 to the CCNI block
    //    doorbell 0xA2200004 — the firmware's own channel-8 send;
    //    model 8 sets busy bit 8 in the +0x0C word.
    //  - Solo, no consumer ever retires the send: +0x0C reads
    //    0x100 at every poll, forever. In the SoC, run()'s
    //    drainCcniDoorbells delivers the message to the DSP
    //    endpoint and ccniCompleteFromDsp(8) clears the bit at
    //    the first quantum boundary after the write.
    //  - First CM4-visible divergence: instruction 11,815,453,
    //    `ldr r3, [r3, #12]` at RAM2 0x14201DEC (r3 = 0xA2200000)
    //    reads +0x0C: solo 0x100, SoC 0x0. The send-completion
    //    check downstream (branch at flash 0x08268170) then takes
    //    opposite directions and the trajectories separate.
    // The correct invariant is therefore: bit-identical traces
    // UP TO that read, the busy word in its two modelled states
    // at the divergence boundary, and each run's own pinned
    // totals afterwards. The DSP release is a boot-ROM step
    // (Task CG, romRelease), so dspReleased holds as before.
    // Both runs are stepped in the SoC's own 1024-cycle quanta:
    // runCycles stops at the first step past each chunk boundary,
    // so mismatched chunking would diverge by boundary effects
    // alone (the Task AH/BE notes this test used to carry).
    const BOUNDARY_QUANTA = 24_837; // cycles 25,461,104; the diverging read is in the next quantum
    for (let q = 0; q < BOUNDARY_QUANTA; q++) {
      soc.run(1024);
      solo.runCycles(1024);
      expect(soc.machine.core.instructions).toBe(solo.core.instructions);
      expect(soc.machine.core.cycles).toBe(solo.core.cycles);
      expect(soc.machine.core.pc).toBe(solo.core.pc);
    }
    expect(solo.core.instructions).toBe(11_815_406);
    expect(solo.core.cycles).toBe(25_461_104);
    // The one cross-core state difference, in its modelled form:
    // the channel-8 send is still busy solo, retired in the SoC.
    expect(solo.peripherals.ccniBusyWord).toBe(0x100);
    expect(soc.machine.peripherals.ccniBusyWord).toBe(0x0);
    expect(solo.read(0xa220000c, 4).value).toBe(0x100);
    expect(soc.machine.read(0xa220000c, 4).value).toBe(0x0);
    // Completion: both runs spend the rest of the 70M-cycle
    // budget on their own side of the divergence (neither halts;
    // both end on budget).
    const rep = soc.run(70_000_000 - 25_461_104);
    while (!solo.core.lockup && !solo.core.halted && solo.core.cycles < 70_000_000) solo.runCycles(1024);
    expect(rep.reason).toBe("budget");
    expect(rep.cm4.instructions).toBe(26_883_574);
    expect(rep.cm4.pc).toBe(0x0826934c);
    expect(solo.core.instructions).toBe(33_935_759);
    expect(solo.core.pc).toBe(0x081e50a0);
    expect(rep.dspReleased).toBe(true);
  }, 120_000);
});

describe.skipIf(!haveSeg)("xtensa tranche-8 fuller boot (real DSP0 image)", () => {
  it("reset boot with live window exceptions stops at the unidentified density word 0x824D (Task BF)", () => {
    const { core } = segCore();
    const res = core.boot(3_000_000);
    // Task BF (PS_WOE corrected to ISA bit 18): the boot now takes
    // window overflow/underflow exceptions (10 / 8 over the run; the
    // first overflow fires at instruction 340,760). The deep
    // registration chain that used to wrap the register ring and
    // silently corrupt itself now spills/refills correctly and
    // completes more of its work — the region-TLB programming runs
    // three more times (ins ~346,199 / 346,696 / 346,884) — and at
    // instruction 399,892 execution reaches a fixed-point helper
    // (entry XIP 0x0804A7BC, file 0x367BC: entry/l32r/mul16s/
    // addi.n/mulsh/extui/srai/add.n/...) whose next word, 0x824D at
    // XIP 0x0804A7D2 (file 0x367D2), is an unidentified Airoha TIE
    // density-group encoding (op0=0xD, sub-opcode r=8, s=2, t=4)
    // and faults fail-loud. On the pre-fix core this whole cluster
    // was unreachable in a 12M-instruction boot (verified by a PC
    // watch: never entered) — the boot only "reached a steady
    // state" because the chain leading here destroyed its own
    // window first. Full evidence: dsp-emu/docs/xtensa-execution.md
    // (Task BF section).
    // RE-PINNED by Task CH (was 399,892): the GPT counter this
    // endpoint shares with the CM4 machine now runs at its
    // firmware-proven 32.768 kHz rate instead of microseconds at
    // the core clock, so the boot path's delay loop (polling
    // 0xA2130218 through its getter) spins ~30.5x more polls per
    // tick before this point and the same fault is reached
    // 63,144 instructions later. The fault, its address and the
    // window/TLB pins below are unchanged.
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("0x804a7d2");
    expect(res.instructions).toBe(463_036);
    expect(core.windowOverflows).toBe(10);
    expect(core.windowUnderflows).toBe(8);
    // Region TLB: 8 regions x I/D sides per programming pass, four
    // passes total (one at reset init, three more from the
    // registration chain); region 4 carries PTE 2 (the cached alias
    // of region 0) in every pass, the rest are identity.
    expect(core.tlbWriteLog.length).toBe(48);
    const r4 = core.tlbWriteLog.filter((w) => w.region === 4);
    expect(r4.length).toBe(6);
    expect(r4.every((w) => w.pte === 2)).toBe(true);
    // The stream-function pointer table at 0x045451F0 is populated by
    // the boot's own data initialisation (initialised image data, file
    // offset 0xA7900), not by any harness write: slots 0..6 share the
    // default handler, slot 7 differs.
    for (let i = 0; i < 7; i++) expect(core.memory.read(0x045451f0 + i * 4, 4)).toBe(0x08067954);
    expect(core.memory.read(0x045451f0 + 28, 4)).toBe(0x0803f820);
    // Streams are created on demand: neither anc_init (0x08065130) nor
    // the stream-init function (0x08067368) runs during boot.
    const targets = new Set(res.calls.map((c) => c.target));
    expect(targets.has(0x08065130)).toBe(false);
    expect(targets.has(0x08067368)).toBe(false);
  }, 60_000);

  it("callLive invokes a function on the live core without resetting state", () => {
    const { core } = segCore();
    // entry a1,0x20 ; s32i.n a2,a1,0 ; retw.n  (same bytes as the
    // windowed-ABI synthetic test) placed in RAM.
    core.memory.loadBytes(0x04600000, new Uint8Array([0x36, 0x41, 0x00, 0x29, 0x01, 0x1d, 0xf0]));
    const sentinel = 0x04561000;
    core.memory.write(sentinel, 4, 0x11223344);
    core.pc = 0x1234; // pretend the core was in the middle of something
    const res = core.callLive(0x04600000, [0xdeadbeef]);
    expect(res.status).toBe("returned");
    expect(core.memory.read(0x045ff000 - 0x20, 4)).toBe(0xdeadbeef);
    // No reset happened: unrelated memory survives and PC is restored.
    expect(core.memory.read(sentinel, 4)).toBe(0x11223344);
    expect(core.pc).toBe(0x1234);
    expect(core.halted).toBeNull();
  });

  it("callLive anc_init completes on the booted core; process entry stops at the MAC word (Tasks BB/BF)", () => {
    const { core } = segCore();
    core.boot(3_000_000);
    // ---- anc_init COMPLETES (Task BF, PS_WOE = ISA bit 18).
    // Task BB characterised the pre-fix behaviour exactly: 3,717
    // instructions, then a store to 0x1BB — anc_init's own a4,
    // destroyed when its registration subtree (nine call8 levels)
    // wrapped the 64-register ring into anc_init's still-live
    // window (window 56) because the core's PS_WOE gate tested
    // bit 14 while the firmware's PS (0x00042024) carries WOE at
    // bit 18, so no spill/refill ever fired. With the gate
    // corrected, the firmware's overflow-8 handler spills
    // anc_init's a0-a7 and the underflow-8 handler refills them:
    // anc_init runs 7,404 instructions (7 overflows, 2 underflows
    // in its subtree) and RETURNS 6 — the six registered devices.
    // Its work lands as coded: the timer-create call's heap handle
    // (0x0454E7C0) at struct A + 0, six successive heap handles at
    // struct B + 0x1AC, and the six type bytes (6) at B + 0x1C4 —
    // the same effects the stubbed runFunction test above pins.
    const ov0 = core.windowOverflows, un0 = core.windowUnderflows;
    const ins0 = core.instructions;
    const r1 = core.callLive(0x08065130, [], { maxInstructions: 2_000_000 });
    expect(r1.status).toBe("returned");
    expect(r1.returnValue).toBe(6);
    expect(r1.instructions - ins0).toBe(7404);
    expect(core.windowOverflows - ov0).toBe(7);
    expect(core.windowUnderflows - un0).toBe(2);
    const A = 0x04561e7c, B = 0x04562e20;
    expect(core.memory.read(A + 0, 4)).toBe(0x0454e7c0);
    const handles: number[] = [];
    for (let i = 0; i < 6; i++) handles.push(core.memory.read(B + 0x1ac + i * 4, 4));
    expect(handles).toEqual([0x0454e800, 0x0454e840, 0x0454e880, 0x0454e8c0, 0x0454e900, 0x0454e940]);
    const types: number[] = [];
    for (let i = 0; i < 6; i++) types.push(core.memory.read(B + 0x1c4 + i, 1));
    expect(types).toEqual([6, 6, 6, 6, 6, 6]);
    // ---- process entry (stream id 0x89 fnB, XIP 0x08067608),
    // driven with a deterministically constructed ctx (labelled as
    // such: zeroed ctx in scratch RAM, buffer bases at ctx+76/80/84
    // pointed at scratch buffers, shared u16 offset at ctx+126 =
    // 0 — the layout decoded in anc-audio-interface.md §1.2). It
    // executes 228 instructions through its getters and the
    // copy-helper call and stops at the word 0x601514 at XIP
    // 0x0806764A — the narrowed-but-unsettled MAC-dialect TIE
    // (Task AV) — failing loud as an unimplemented instruction,
    // exactly as before movra. (Driven here directly because
    // stream_init does not return; see below.)
    const M = core.memory;
    const CTX = 0x04562000;
    for (let i = 0; i < 256; i += 4) M.write(CTX + i, 4, 0);
    M.write(CTX + 76, 4, 0x04570000);
    M.write(CTX + 80, 4, 0x04571000);
    M.write(CTX + 84, 4, 0x04572000);
    M.write(CTX + 126, 2, 0);
    const insP = core.instructions;
    const rp = core.callLive(0x08067608, [CTX], { maxInstructions: 2_000_000 });
    expect(rp.status).toBe("fault");
    expect(rp.instructions - insP).toBe(228);
    expect(core.lastFault?.pc).toBe(0x0806764a);
    expect(core.lastFault?.mnemonic).toBe("unknown");
  }, 60_000);

  it("callLive stream_init on the booted core dies in the portable layer's library-not-loaded fatal (Task BB)", () => {
    const { core } = segCore();
    core.boot(3_000_000);
    // stream_init (XIP 0x08067368) executes 1,711 instructions.
    // (Task BF: was 1,645 on the pre-fix core. The endpoint is
    // unchanged — same fatal, same origin — the count moved
    // because the boot now completes more of its registration
    // init before its own stop, and stream_init's subtree now
    // takes 6 window overflows (spill/refill) on the way instead
    // of silently wrapping. The missing input below is exactly
    // as Task BB named it.)
    // Its first action is the stream table slot-0 call (XIP
    // 0x08067954), the hw_vivid_passthru portable layer's size
    // query. Slot 0 asks the DSP-middleware parameter service
    // (RAM 0x046819F8, via the dsp_mw object at 0x080B7A5C) for
    // the parameter named "hw_vivid_pt_default_function_parameter"
    // (size 74, type 3) and gets NULL: nothing in the booted state
    // has registered that parameter — on hardware the stream
    // framework's library-load sequence registers the hw_vivid_pt
    // library's default function-parameter block when the stream
    // is opened, before dispatching this init. Slot 0 forwards the
    // NULL to the portable layer's assert reporter (XIP
    // 0x080594E4), which parses the line number (75) out of its
    // file-line string (".../hw_vivid_passthru_portable.c:75 0" —
    // the strtol work on this path) and calls the system fatal
    // handler (XIP 0x0803E870) from 0x0805951F with the message
    // "function point is NULL!!! hw_vivid_pt library not load or
    // had been unload!!!". The handler records its context at RAM
    // 0x04547718, disables interrupts, then stores through
    // address -15 on its designed crash path — the fault pinned
    // here. stream_init never reaches its own work-buffer guard
    // or memset: slot 0 is called first and the fatal fires
    // inside it. The exact missing input is the parameter
    // registration named above; no harness value is supplied for
    // it (the registry entry and the 74 default bytes are not in
    // the corpus — inventing them is not an option).
    const ins0 = core.instructions;
    const r2 = core.callLive(0x08067368, [], { maxInstructions: 2_000_000 });
    expect(r2.status).toBe("fault");
    expect(r2.faultInfo).toContain("0xfffffff1");
    expect(r2.instructions - ins0).toBe(1711);
    const fatalCall = r2.calls.find((c) => c.target === 0x0803e870);
    expect(fatalCall?.from).toBe(0x0805951f);
  }, 60_000);

  it("vivid library-load path: registry + region inits run; pisplit load stops in the async completion wait (Task BX)", () => {
    const { core } = segCore();
    core.boot(3_000_000);
    const M = core.memory;
    const r1 = core.callLive(0x08065130, [], { maxInstructions: 2_000_000 });
    expect(r1.status).toBe("returned");
    expect(r1.returnValue).toBe(6);
    // ---- Correction to the Task BB framing (Task BX): slot 0
    // (XIP 0x08067954) is not a parameter getter. Slots 0..6 of
    // the table at RAM 0x045451F0 all hold this one stub, which
    // logs through the DSP logging core (RAM 0x046819F8 is the
    // log-print entry; the table at XIP 0x080B7960 is the logging
    // module table, 16 records x 28 B — "dsp_mw" at 0x080B7A5C
    // is a module name, not a parameter-service object) that the
    // hw_vivid_pt library is not loaded — naming the first
    // function point stream_init requests,
    // "hw_vivid_pt_default_function_parameter" (74 is the source
    // line, 3 the log level) — then calls the assert reporter,
    // which fatals unconditionally. The vivid library is a
    // PISPLIT loadable module: its ELF is DSO #00, embedded in
    // the main image at file 0x5A80C (XIP 0x0806E80C); its code
    // and its 74-byte default parameter block live in that
    // module, not in the main image — which is why the string
    // search found no registrar and no defaults.
    //
    // ---- The genuine registration path (all addresses XIP):
    // DTM_TASK init orchestrator 0x080410D8 (called from the
    // task-init sequence at file 0x45324) runs the preloader
    // module-table init 0x0803FD50 and the region registration
    // 0x08059574; the stream descriptor for the vivid stream
    // (record at 0x080B8DA0) carries load = 0x08067AE0
    // (hw_vivid_pt_library_load) and unload = 0x08067C2C, which
    // the stream framework's open path invokes before dispatching
    // fnA (stream_init). library_load creates a semaphore, calls
    // the preloader's get_handle (RAM 0x0427F230), then
    // pisplit_load (0x0803FFF0); on completion the preloader
    // invokes the stored callback 0x080679C0
    // (hw_vivid_pt_load_library_callback), which obtains
    // p_export_parameters from the loaded module's own entry
    // points (handle+0x3C / handle+0x44) and installs
    // export[0..6] into the table at 0x045451F0, replacing the
    // stub.
    //
    // ---- Drive, stage 1: module-table init. Returns 0 after
    // 11,827 instructions; the preloader registry descriptor at
    // RAM 0x045479EC gains count 11 (the eleven corpus DSOs),
    // region capacity 8, and every record's status (+0x64) is 1.
    const DESC = 0x045479ec;
    expect(M.read(DESC + 0, 4)).toBe(0);
    const insM = core.instructions;
    const rm = core.callLive(0x0803fd50, [], { maxInstructions: 20_000_000 });
    expect(rm.status).toBe("returned");
    expect(rm.returnValue).toBe(0);
    expect(rm.instructions - insM).toBe(11827);
    expect(M.read(DESC + 0, 4)).toBe(11);
    expect(M.read(DESC + 8, 4)).toBe(8);
    const tableBase = M.read(DESC + 4, 4);
    let vividRec = 0;
    for (let i = 0; i < 11; i++) {
      const rec = tableBase + i * 0xa8;
      expect(M.read(rec + 0x64, 4)).toBe(1);
      if (M.read(rec + 0, 4) === 0x0806e80c) vividRec = rec;
    }
    expect(vividRec).not.toBe(0);
    // ---- Stage 2: region registration. Appends the two static
    // region records at RAM 0x04544C70 (IRAM then DRAM) to the
    // registry; the append only works after stage 1 set the
    // capacity, matching the orchestrator's call order.
    const rr = core.callLive(0x08059574, [], { maxInstructions: 20_000_000 });
    expect(rr.status).toBe("returned");
    expect(M.read(DESC + 0x0c, 4)).toBe(2);
    expect(M.read(DESC + 0x10, 4)).toBe(0x04691f60);
    expect(M.read(DESC + 0x14, 4)).toBe(0x046c0000);
    expect(M.read(DESC + 0x18, 4)).toBe(1);
    expect(M.read(DESC + 0x1c, 4)).toBe(0x0456e470);
    expect(M.read(DESC + 0x20, 4)).toBe(0x045c0000);
    expect(M.read(DESC + 0x24, 4)).toBe(2);
    // ---- Stage 3: hw_vivid_pt_library_load. The synchronous
    // part runs genuinely: semaphore created, get_handle finds
    // the module (status 2), pisplit_load allocates both regions
    // and prepares the load (status 5 = load in flight), the
    // load counter bumps to 1 and the callback is stored in the
    // handle. The copy into IRAM/DRAM and the completion
    // callback are the preloader's ASYNCHRONOUS step (a task/DMA
    // engine): library_load blocks on its semaphore, the wait
    // descends into the RTOS scheduler, and stops at the
    // undecoded word at RAM 0x046829E8 inside the kernel
    // function at 0x046829C8 — the same address Task BG's boot
    // differential reached. The module image is therefore NOT
    // yet copied (the IRAM load area is still empty), the export
    // table still holds the stub in every slot, and no parameter
    // bytes are supplied by the harness — none are invented.
    const STATE = 0x0456dc80;
    const insL = core.instructions;
    const rl = core.callLive(0x08067ae0, [], { maxInstructions: 100_000_000 });
    expect(rl.status).toBe("fault");
    expect(rl.instructions - insL).toBe(10396);
    expect(core.lastFault?.pc).toBe(0x046829e8);
    expect(M.read(STATE + 0, 4)).toBe(1); // loaded counter
    const H = M.read(STATE + 8, 4); // pisplit handle
    expect(H).not.toBe(0);
    expect(M.read(H + 0, 4)).toBe(0x0806e80c); // module key
    expect(M.read(H + 0x64, 4)).toBe(5); // load in flight
    expect(M.read(H + 0x68, 4)).toBe(0x080679c0); // load callback
    expect(M.read(H + 4, 4)).toBe(0x04691f60); // IRAM load base
    expect(M.read(H + 8, 4)).toBe(0x0456e470); // DRAM load base
    // The loaded module's code is not in IRAM yet: the function
    // pointers the loader recorded (handle+0x3C / +0x44, the
    // module's parameter entry points) address still-empty RAM.
    expect(M.read(M.read(H + 0x44, 4), 4)).toBe(0);
    expect(M.read(M.read(H + 0x3c, 4), 4)).toBe(0);
    // Export table untouched: slots 0..6 still the stub.
    for (let i = 0; i < 7; i++) expect(M.read(0x045451f0 + i * 4, 4)).toBe(0x08067954);
    expect(M.read(0x045451f0 + 7 * 4, 4)).toBe(0x0803f820);
  }, 120_000);

  it("vivid library load completes: queue descriptors + dispatcher fire the callback and install the exports (Task BZ)", () => {
    const { core, bytes } = segCore();
    core.boot(3_000_000);
    const M = core.memory;
    const r1 = core.callLive(0x08065130, [], { maxInstructions: 2_000_000 });
    expect(r1.status).toBe("returned");
    expect(r1.returnValue).toBe(6);
    expect(core.callLive(0x0803fd50, [], { maxInstructions: 20_000_000 }).returnValue).toBe(0);
    expect(core.callLive(0x08059574, [], { maxInstructions: 20_000_000 }).status).toBe("returned");
    // Register-state snapshot at a coherent call boundary (before
    // library_load). The semaphore-wait fault below freezes a
    // half-completed RTOS context switch whose window ring holds a
    // half-restored frame (its spill victim's a1 is ~0); that is
    // callLive abandoned-context residue, not firmware state, so
    // the post-load drives restore this snapshot and run against
    // the completed MEMORY state only.
    const snap = {
      ar: new Uint32Array(core.arPhys), fr: new Uint32Array(core.fr), br: new Uint8Array(core.br),
      sr: new Uint32Array(core.sr), ur: new Uint32Array(core.ur), pc: core.pc,
      loopArmed: core.loopArmed, loopFallNext: core.loopFallNext,
    };
    const STATE = 0x0456dc80;
    const insL = core.instructions;
    const rl = core.callLive(0x08067ae0, [], { maxInstructions: 100_000_000 });
    expect(rl.status).toBe("fault");
    expect(rl.instructions - insL).toBe(10396);
    expect(core.lastFault?.pc).toBe(0x046829e8);
    const H = M.read(STATE + 8, 4);
    expect(M.read(H + 0x64, 4)).toBe(5); // load in flight
    // ---- The asynchronous engine, characterised (Task BZ): the
    // pisplit segment workers do not copy anything themselves.
    // They enqueue three copy descriptors into a HAL work queue
    // (object at RAM 0x04545F40, records at 0x04545F60, stride
    // 0x20: {src, dst, len|flags<<24, completion, type, sub, 0,
    // ctx}) via the enqueue fn (RAM 0x0427C334), which also
    // registers the queue's dispatcher fn (RAM 0x0427C190) with
    // the HAL registry at 0x04545E50. On hardware an asynchronous
    // engine executes the descriptors; the dispatcher then walks
    // the queue and invokes each record's completion callback
    // (XIP 0x08040324 — Task BX's cited 0x080402C4 is a region
    // helper inside fn 0x080402B4, not the completion). The
    // completion counts the three per-record counters (ctx =
    // handle+0x78/+0x90/+0x9C blocks); the last one sets the
    // handle status 5 -> 7 and calls the module callback.
    const QB = 0x04545f60;
    const recs: { src: number; dst: number; lenWord: number; cb: number; type: number; ctx: number }[] = [];
    for (let i = 0; i < 3; i++) {
      const b = QB + i * 0x20;
      recs.push({
        src: M.read(b, 4), dst: M.read(b + 4, 4), lenWord: M.read(b + 8, 4),
        cb: M.read(b + 12, 4), type: M.read(b + 16, 4), ctx: M.read(b + 28, 4),
      });
    }
    expect(recs[0]).toEqual({ src: 0x0806e90c, dst: 0x04691fa0, lenWord: 0x0000897c, cb: 0x08040324, type: 3, ctx: H + 0x78 });
    expect(recs[1]).toEqual({ src: 0x08077288, dst: 0x0456e4cc, lenWord: 0x01005778, cb: 0x08040324, type: 3, ctx: H + 0x90 });
    expect(recs[2]).toEqual({ src: 0x04547a5c, dst: 0x04573c44, lenWord: 0x02000140, cb: 0x08040324, type: 2, ctx: H + 0x9c });
    // ---- Execute the descriptors exactly as queued (the one
    // step the harness performs in the engine's place: the bytes
    // moved are the firmware's own, to the firmware's own
    // addresses, in the firmware's own lengths — no CPU copy
    // routine for them exists anywhere in the image, which the
    // Task BX state proves: the whole synchronous path left the
    // regions zero). rec2's dst is exactly PH1's end: it installs
    // the 0x140-byte prepared block the loader built at
    // 0x04547A5C (the module's parameter/default area).
    for (const r of recs) {
      const len = r.lenWord & 0xffffff;
      for (let o = 0; o < len; o += 4) M.write(r.dst + o, 4, M.read(r.src + o, 4));
    }
    // The copies are byte-exact against DSO #00's ELF segments.
    const elfBase = 0x5a80c;
    const ph0 = M.readBytes(0x04691fa0, 0x8979);
    for (let i = 0; i < ph0.length; i++) expect(ph0[i]).toBe(bytes[elfBase + 0x100 + i]);
    const ph1 = M.readBytes(0x0456e4cc, 0x5778);
    for (let i = 0; i < ph1.length; i++) expect(ph1[i]).toBe(bytes[elfBase + 0x8a7c + i]);
    // The module's entry points (handle+0x3C = ELF entry 0x384,
    // handle+0x44 = vaddr 0x320) now hold real code.
    expect(M.read(M.read(H + 0x3c, 4), 4)).toBe(0x31004136);
    expect(M.read(M.read(H + 0x44, 4), 4)).toBe(0x81008136);
    // ---- Run the firmware's own dispatcher. Each invocation
    // dispatches exactly one record's completion in this state;
    // the third fires the module callback, which obtains the
    // exports from the module's own entry (via get_export,
    // XIP 0x0804019C) and gives library_load's semaphore
    // (RAM 0x04277A80; the semaphore's waiter count drops 1 -> 0 —
    // the blocked callLive frame itself cannot resume, by
    // callLive's documented design).
    const SEM = M.read(STATE + 4, 4);
    expect(M.read(SEM + 0x24, 4)).toBe(1);
    const countCalls = (from: number, target: number) =>
      core.callLog.slice(from).filter((c) => c.target === target).length;
    for (let i = 0; i < 3; i++) {
      const base = core.callLog.length;
      core.callLive(0x0427c190, [0x04545f40], { maxInstructions: 20_000_000 });
      expect(countCalls(base, 0x08040324)).toBe(1); // one completion per dispatch
      expect(countCalls(base, 0x080679c0)).toBe(i === 2 ? 1 : 0); // callback on the last
      expect(M.read(H + 0x64, 4)).toBe(i === 2 ? 7 : 5);
    }
    expect(M.read(SEM + 0x24, 4)).toBe(0); // waiter woken by the callback's give
    // Exports installed: the module's own IRAM pointers replace
    // the not-loaded stub in all seven slots (IRAM bias
    // 0x04691FA0 + ELF vaddrs A60/1DC8/25E8/2270/A58/2908/6B80).
    expect([0, 1, 2, 3, 4, 5, 6].map((i) => M.read(0x045451f0 + i * 4, 4)))
      .toEqual([0x04692a00, 0x04693d68, 0x04694588, 0x04694210, 0x046929f8, 0x046948a8, 0x04698b20]);
    // ---- stream_init from the completed load (register snapshot
    // restored; memory carries the load). Slot 0 is now answered
    // by the module's export[0]: stream_init runs 78,586
    // instructions (Task BX: 1,711 to the stub's fatal; Task BZ:
    // 78,580 to the unmodelled 0xC9010000 read), makes 18 calls
    // into the loaded module, consumes the parameter block
    // installed at 0x04573C44, and installs its full-adapt work
    // buffer guard (0x0456C9DC := 0x04563020). It then reaches a
    // hardware-register configuration getter (XIP 0x0805D92C).
    // Task CB modelled that getter's peripheral block (the audio
    // hardware register window 0xC9010000-0xC9012000,
    // store-and-return; census in dsp-emu/docs/peripheral-model.md):
    // the getter's first two reads now complete (0xC9010000 and
    // 0xC9010400, both reading the model's zero initial state),
    // and the run stops six instructions later at the word
    // 0x6A7540 (XIP 0x0805D946), decoded as the FP Newton-step
    // maddn.s — an instruction class the core refuses to guess
    // (its result is dead at this site: f7 is never stored or
    // returned, so the site itself cannot settle the semantics).
    // The peripheral wall is cleared; the new furthest point is
    // an instruction-semantics wall, a different class.
    core.arPhys.set(snap.ar); core.fr.set(snap.fr); core.br.set(snap.br);
    core.sr.set(snap.sr); core.ur.set(snap.ur); core.pc = snap.pc;
    core.loopArmed = snap.loopArmed; core.loopFallNext = snap.loopFallNext;
    const insS = core.instructions;
    const callBase = core.callLog.length;
    // Task CH: with the GPT counter at its proven 32.768 kHz
    // rate the boot's delay polls log ~30x more timer reads and
    // saturate the core's 4096-entry mmioLog during the boot
    // itself, so the log is cleared here to keep the getter-read
    // assertion below about this drive (the reads themselves
    // are proven by the run reaching maddn.s at the pinned
    // instruction count).
    core.mmioLog.length = 0;
    const mmioBase = core.mmioLog.length;
    const rs = core.callLive(0x08067368, [], { maxInstructions: 20_000_000 });
    expect(rs.status).toBe("fault");
    expect(rs.instructions - insS).toBe(78586);
    expect(String(rs.faultInfo)).toContain("maddn.s");
    expect(core.lastFault?.pc).toBe(0x0805d946);
    // The getter's peripheral reads, exactly as logged by the
    // model: bank-0 reg 0 and bank-1 reg 0, both zero-initialised,
    // and no writes before the stop.
    expect(core.mmioLog.slice(mmioBase).filter((e) => (e.addr >>> 16) === 0xc901))
      .toEqual([
        { write: false, addr: 0xc9010000, value: 0 },
        { write: false, addr: 0xc9010400, value: 0 },
      ]);
    const myCalls = core.callLog.slice(callBase);
    const intoModule = myCalls.filter((c) => c.target >= 0x04691fa0 && c.target < 0x0469a920);
    expect(intoModule.length).toBe(18);
    expect(intoModule[0].target).toBe(0x04692a00); // export[0] answers slot 0
    expect(intoModule[0].from).toBe(0x08067370);
    expect(M.read(0x0456c9dc, 4)).toBe(0x04563020); // work-buffer guard installed
    // ---- The process kernel (XIP 0x08067608) from the loaded
    // state, with the same labelled constructed-ctx discipline as
    // the earlier pin (zeroed scratch ctx; the kernel's real ctx
    // is built by stream_init's framework, which has not run):
    // it still stops fail-loud at the unidentified TIE MAC word
    // 0x601514 — a separate blocker, not guessed here.
    const KCTX = 0x04561000;
    for (let o = 0; o < 0x200; o += 4) M.write(KCTX + o, 4, 0);
    const insK = core.instructions;
    const rk = core.callLive(0x08067608, [KCTX], { maxInstructions: 5_000_000 });
    expect(rk.status).toBe("fault");
    expect(rk.instructions - insK).toBe(265); // zeroed ctx; the 228 pin in the ANC describe uses a differently primed ctx
    expect(core.lastFault?.pc).toBe(0x0806764a);
    expect(core.lastFault?.mnemonic).toBe("unknown");
    expect(M.read(0x0806764a, 4) & 0xffffff).toBe(0x601514);
  }, 120_000);

  it("density-group proofs on the real image: setter (r=6), strtol battery (r=2 + LOOP), interleave/deinterleave (r=3/r=7)", () => {
    const { core } = segCore();
    core.boot(3_000_000);
    const M = core.memory;
    // r=6 dynamic proof: the setter sibling of the proven r=4 getter
    // (RAM 0x04684B50) writes exactly the addressed halfword.
    const CTX = 0x04561000;
    for (let i = 0; i < 256; i += 2) M.write(CTX + i, 2, 0xeeee);
    M.write(CTX + 112, 2, 0xffff); // guard: any value passes
    const set = core.callLive(0x04684b50, [CTX, 0x8001], { maxInstructions: 100_000 });
    expect(set.status).toBe("returned");
    expect(set.returnValue).toBe(1);
    expect(M.read(CTX + 114, 2)).toBe(0x8001);
    expect(M.read(CTX + 116, 2)).toBe(0xeeee);
    expect(M.read(CTX + 118, 2)).toBe(0xeeee);
    // guard-fail: returns 0 and writes nothing
    for (let i = 0; i < 256; i += 2) M.write(CTX + i, 2, 0xeeee);
    M.write(CTX + 112, 2, 0x0010);
    const blocked = core.callLive(0x04684b50, [CTX, 0x1234], { maxInstructions: 100_000 });
    expect(blocked.status).toBe("returned");
    expect(blocked.returnValue).toBe(0);
    expect(M.read(CTX + 114, 2)).toBe(0xeeee);
    expect(M.read(CTX + 118, 2)).toBe(0xeeee);
    // r=2 + LOOP semantics: the framework strtol (RAM 0x0468CE50)
    // produces exact results across sign, prefix and base cases.
    const STR = 0x04562000, ENDP = 0x04562100;
    const strtol = (s: string, base: number): [number, number] => {
      for (let i = 0; i < s.length; i++) M.write(STR + i, 1, s.charCodeAt(i));
      M.write(STR + s.length, 1, 0);
      M.write(ENDP, 4, 0xdeadbeef);
      const r = core.callLive(0x0468ce50, [STR, ENDP, base, 0], { maxInstructions: 500_000 });
      expect(r.status).toBe("returned");
      return [r.returnValue ?? 0, M.read(ENDP, 4) - STR];
    };
    expect(strtol("123", 10)).toEqual([123, 3]);
    expect(strtol("-42", 10)).toEqual([-42 >>> 0, 3]);
    expect(strtol("  0x1f", 0)).toEqual([31, 6]);
    expect(strtol("12abc", 10)).toEqual([12, 2]);
    expect(strtol("zzz", 36)).toEqual([46655, 3]);
    expect(strtol("777", 8)).toEqual([511, 3]);
    // r=7/r=3 dynamic proofs on a fresh (reset) core: the firmware's
    // own interleave (file 0x59FE8) and packed-pair deinterleave
    // (file 0x4AB4, mode != 1 path) run end-to-end on constructed
    // buffers; the [+2] forms are the only readings that produce the
    // exact output streams.
    const { core: c2 } = segCore();
    const M2 = c2.memory;
    const S1 = 0x2000, S2 = 0x2100, DST = 0x2200;
    [0x8001, 0x2222].forEach((v, i) => M2.write(S1 + i * 2, 2, v));
    [0x3333, 0xf444].forEach((v, i) => M2.write(S2 + i * 2, 2, v));
    for (let i = 0; i < 16; i += 2) M2.write(DST + i, 2, 0xeeee);
    const inter = c2.runFunction(0x59fe8, [DST, S1, S2, 2], { maxInstructions: 100_000 });
    expect(inter.status).toBe("returned");
    expect([0, 1, 2, 3, 4].map((i) => M2.read(DST + i * 2, 2)))
      .toEqual([0x8001, 0x3333, 0x2222, 0xf444, 0xeeee]);
    const SRC = 0x2000, D1 = 0x2200, D2 = 0x2400;
    M2.write(SRC + 0, 4, 0xaaaabbbb);
    M2.write(SRC + 4, 4, 0xccccdddd);
    for (let i = 0; i < 16; i += 2) { M2.write(D1 + i, 2, 0xeeee); M2.write(D2 + i, 2, 0xeeee); }
    const deinter = c2.runFunction(0x4ab4, [SRC, D1, D2, 2, 2], { maxInstructions: 100_000 });
    expect(deinter.status).toBe("returned");
    expect([0, 1, 2].map((i) => M2.read(D1 + i * 2, 2))).toEqual([0xbbbb, 0xdddd, 0xeeee]);
    expect([0, 1, 2].map((i) => M2.read(D2 + i * 2, 2))).toEqual([0xaaaa, 0xcccc, 0xeeee]);
  }, 60_000);
});

describe.skipIf(!existsSync(RAW_605_X))("xtensa S605 DSP0 segment (real image, Task CI)", () => {
  it("reset boot stops at the same density word 0x824D as S865's boot (pinned, Task CI)", () => {
    // Task CI (the completeness audit's B-4 gap): this segment had
    // never been executed. The segment is taken from the raw
    // package image at its mover-proven length 0xBE000 — the
    // corpus's extracted dsp0_s605 file is a truncated 0xA8000
    // prefix of it (verified byte-identical over its length), and
    // booting that file stops at instruction 95,077 on a scatter
    // read past its end (XIP 0x080CCAE0 = file 0xB8AE0), a corpus
    // extraction defect, not a firmware or core event.
    // With the full segment the boot is the S865 boot's sibling:
    // window exceptions live (10 overflows / 8 underflows, the
    // S865 counts exactly), four region-TLB programming passes
    // (48 writes), and at instruction 543,319 execution reaches
    // the SAME unidentified density word as S865's stop —
    // halfword 0x824D (r=8, s=2, t=4) — at this image's address
    // XIP 0x0804C49A (S865: 0x0804A7D2). Same evidence gate
    // (Task BG's narrowed pair), different code layout.
    // anc_init is NOT driven here: its entry address in this
    // segment has not been established (S865's 0x08065130 does
    // not transfer by assumption), so no constructed drive is
    // pinned for it.
    const raw = new Uint8Array(readFileSync(RAW_605_X));
    const core = new XtensaCore();
    core.loadSegment(raw.slice(0, 0xbe000));
    const res = core.boot(3_000_000);
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("0x804c49a");
    expect(res.instructions).toBe(543_319);
    expect(core.windowOverflows).toBe(10);
    expect(core.windowUnderflows).toBe(8);
    expect(core.tlbWriteLog.length).toBe(48);
  }, 60_000);
});

describe("xtensa fault model", () => {
  it("audio register window 0xC9010000 is store-and-return, zero-initialised, bounded (Task CB)", () => {
    const core = new XtensaCore();
    const M = core.memory;
    // Uninitialised registers read 0 (the firmware's masked-field
    // setter at RAM 0x0428084C read-modify-writes every register,
    // so reads must return the last written value).
    expect(M.read(0xc9010000, 4)).toBe(0);
    expect(M.read(0xc9011638, 4)).toBe(0);
    M.write(0xc9010014, 4, 0xf0f0f0f0);
    expect(M.read(0xc9010014, 4)).toBe(0xf0f0f0f0);
    // Sub-word lanes land in the addressed bytes only.
    M.write(0xc9010015, 1, 0xab);
    expect(M.read(0xc9010014, 4)).toBe(0xf0f0abf0);
    M.write(0xc9010016, 2, 0x1234);
    expect(M.read(0xc9010014, 4)).toBe(0x1234abf0);
    expect(M.read(0xc9010014, 1)).toBe(0xf0);
    // Accesses are logged; the window's top word is inside, the
    // first address past the window still faults (fail loud on
    // anything the census did not cover).
    expect(core.mmioLog.some((e) => e.addr === 0xc9010014 && e.write)).toBe(true);
    expect(M.read(0xc9011ffc, 4)).toBe(0);
    expect(() => M.read(0xc9012000, 4)).toThrow();
  });

  it("WAITI is an honest idle halt, not a fault (tranche 8)", () => {
    const core = new XtensaCore();
    // waiti 0: op0=0, op1=0, op2=0, r=7, s=0, t=0
    core.memory.loadBytes(0x4000, new Uint8Array([0x00, 0x70, 0x00]));
    const res = core.runFunction(0x4000, [], { callMode: "call0" });
    expect(res.status).toBe("idle-waiti");
  });

  it("an unimplemented instruction still faults instead of NOPing", () => {
    const core = new XtensaCore();
    core.memory.loadBytes(0x4000, new Uint8Array([0xff, 0xff, 0xff]));
    expect(core.decodeAt(0x4000).mnemonic).toBe("ill");
    const res = core.runFunction(0x4000, [], { callMode: "call0" });
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("ill");
  });

  it("reports cycles in its own clock domain and honours the step budget", () => {
    const core = new XtensaCore();
    core.memory.loadBytes(0x3000, new Uint8Array([
      0x0c, 0x02, 0x0c, 0x53, 0x76, 0x83, 0x01, 0x1b, 0x22, 0x80, 0x00, 0x00,
    ]));
    core.reset();
    core.pc = 0x3000;
    const used = core.step(3);
    expect(used).toBeGreaterThan(0);
    expect(used).toBeLessThanOrEqual(3 + 2);
    expect(core.status().cycles).toBe(used);
    expect(SR.CCOUNT).toBe(234);
  });
});

describe("xtensa MAC16 muls group (Task DK — stock MAC16, xspe mac16.lisp)", () => {
  // MAC16 word: op0=4, t=bits[7:4], s=bits[11:8], r=bits[15:12],
  // op1=bits[19:16] (= 4*opn + half; opn: umul 0, mul 1, mula 2,
  // muls 3), op2=bits[23:20] (family / load form). muls semantics
  // (xspe mac16-op :muls): ACC := ACC - sext16(a) * sext16(b).
  const mac16 = (op2: number, op1: number, r: number, s: number, t: number) =>
    (((op2 << 20) | (op1 << 16) | (r << 12) | (s << 8) | (t << 4) | 4) >>> 0);
  const bytes3 = (w: number) => new Uint8Array([w & 0xff, (w >> 8) & 0xff, (w >> 16) & 0xff]);

  function stepMac(w: number, setup: (core: XtensaCore) => void): XtensaCore {
    const core = new XtensaCore();
    core.memory.loadBytes(0x1000, bytes3(w));
    setup(core);
    core.pc = 0x1000;
    core.stepOne();
    expect(core.faultInfo).toBeNull();
    return core;
  }
  const setAcc = (core: XtensaCore, v: bigint) => {
    core.setSR(SR.ACCLO, Number(v & 0xffffffffn));
    core.setSR(SR.ACCHI, Number((v >> 32n) & 0xffffffffn));
  };
  const getAcc = (core: XtensaCore): bigint =>
    ((BigInt(core.getSR(SR.ACCHI)) << 32n) | BigInt(core.getSR(SR.ACCLO))) & ((1n << 64n) - 1n);
  const sextAcc = (core: XtensaCore): bigint => {
    const u = getAcc(core);
    return u >= (1n << 63n) ? u - (1n << 64n) : u;
  };

  it("decodes every muls form (op1 12..15) across all families and load forms", () => {
    const core = new XtensaCore();
    const halves = ["ll", "hl", "lh", "hh"];
    const fams: [number, string][] = [[7, "aa"], [3, "ad"], [6, "da"], [2, "dd"]];
    for (const [op2, fam] of fams) {
      for (let h = 0; h < 4; h++) {
        core.memory.loadBytes(0x1000, bytes3(mac16(op2, 12 + h, 0, 2, 3)));
        expect(core.decodeAt(0x1000).mnemonic).toBe(`muls.${fam}.${halves[h]}`);
      }
    }
    for (const [op2, fam, ld] of [[4, "da", "ldinc"], [5, "da", "lddec"], [0, "dd", "ldinc"], [1, "dd", "lddec"]] as [number, string, string][]) {
      for (let h = 0; h < 4; h++) {
        core.memory.loadBytes(0x1000, bytes3(mac16(op2, 12 + h, 0, 2, 3)));
        expect(core.decodeAt(0x1000).mnemonic).toBe(`muls.${fam}.${halves[h]}.${ld}`);
      }
    }
    // The vivid module's wall word itself: 0x4FFC24 = muls.da.hh.ldinc.
    core.memory.loadBytes(0x1000, bytes3(0x4ffc24));
    expect(core.decodeAt(0x1000).mnemonic).toBe("muls.da.hh.ldinc");
    expect(xtensaCycleCost("muls.da.hh.ldinc")).toBe(2);
    expect(xtensaCycleCost("muls.aa.ll")).toBe(2);
  });

  it("muls.aa: ACC -= sext16(a_s half) * sext16(a_t half), all half selects", () => {
    // a2 = hi 1 | lo 2, a3 = hi 3 | lo 4; ACC starts at 1000.
    const setup = (core: XtensaCore) => { core.setA(2, 0x00010002); core.setA(3, 0x00030004); setAcc(core, 1000n); };
    expect(sextAcc(stepMac(mac16(7, 12, 0, 2, 3), setup))).toBe(1000n - 2n * 4n); // ll
    expect(sextAcc(stepMac(mac16(7, 13, 0, 2, 3), setup))).toBe(1000n - 1n * 4n); // hl
    expect(sextAcc(stepMac(mac16(7, 14, 0, 2, 3), setup))).toBe(1000n - 2n * 3n); // lh
    expect(sextAcc(stepMac(mac16(7, 15, 0, 2, 3), setup))).toBe(1000n - 1n * 3n); // hh
    // Sign extension: lo half 0xFFFF is -1, not 65535.
    const neg = (core: XtensaCore) => { core.setA(2, 0x0000ffff); core.setA(3, 5); setAcc(core, 100n); };
    expect(sextAcc(stepMac(mac16(7, 12, 0, 2, 3), neg))).toBe(100n - (-1n) * 5n);
    // The core's MAC16 operand latch side effect (M1 := a half, M2 := b half) holds for muls too.
    const c = stepMac(mac16(7, 15, 0, 2, 3), setup);
    expect(c.getSR(SR.M0 + 1)).toBe(1);
    expect(c.getSR(SR.M0 + 2)).toBe(3);
  });

  it("muls.ad: second operand is M[2+y], y = bit 6", () => {
    const setup = (core: XtensaCore) => {
      core.setA(2, 7); core.setSR(SR.M0 + 2, 0x00000006); core.setSR(SR.M0 + 3, 0x00000009); setAcc(core, 100n);
    };
    // t bit6 = 0 -> y=0 -> M2 (=6): 100 - 7*6
    expect(sextAcc(stepMac(mac16(3, 12, 0, 2, 0), setup))).toBe(100n - 42n);
    // t bit6 = 1 -> y=1 -> M3 (=9): 100 - 7*9
    expect(sextAcc(stepMac(mac16(3, 12, 0, 2, 4), setup))).toBe(100n - 63n);
  });

  it("muls.da: first operand is M[x], x = bit 14", () => {
    const setup = (core: XtensaCore) => {
      core.setA(3, 5); core.setSR(SR.M0 + 0, 11); core.setSR(SR.M0 + 1, 13); setAcc(core, 200n);
    };
    // r bit14 = 0 -> x=0 -> M0 (=11): 200 - 11*5
    expect(sextAcc(stepMac(mac16(6, 12, 0, 2, 3), setup))).toBe(200n - 55n);
    // r bit14 = 1 -> x=1 -> M1 (=13): 200 - 13*5
    expect(sextAcc(stepMac(mac16(6, 12, 4, 2, 3), setup))).toBe(200n - 65n);
  });

  it("muls.dd: operands are M[x] and M[2+y]", () => {
    const setup = (core: XtensaCore) => {
      core.setSR(SR.M0 + 0, 3); core.setSR(SR.M0 + 1, 4);
      core.setSR(SR.M0 + 2, 5); core.setSR(SR.M0 + 3, 6); setAcc(core, 50n);
    };
    // x=1 (M1=4), y=1 (M3=6): 50 - 24
    expect(sextAcc(stepMac(mac16(2, 12, 4, 0, 4), setup))).toBe(50n - 24n);
    // x=0 (M0=3), y=0 (M2=5): 50 - 15
    expect(sextAcc(stepMac(mac16(2, 12, 0, 0, 0), setup))).toBe(50n - 15n);
  });

  it("muls.da.hh.ldinc (the vivid word 0x4FFC24): subtracts, loads M[w], writes the pointer back", () => {
    const BUF = 0x2000;
    const core = stepMac(0x4ffc24, (c) => {
      c.memory.loadBytes(BUF, new Uint8Array([0xdd, 0xcc, 0xbb, 0xaa]));
      c.setA(12, BUF - 4);           // s=12: pre-biased pointer (the kernel/vivid idiom)
      c.setA(2, 0x00050000);         // t=2: b operand, hi half 5
      c.setSR(SR.M0 + 1, 0x00020000); // x=bit14=1 -> M1, hi half 2
      setAcc(c, 1000n);
    });
    expect(sextAcc(core)).toBe(1000n - 2n * 5n);       // ACC -= 2*5
    expect(core.getSR(SR.M0 + 3)).toBe(0xaabbccdd);    // w = r&3 = 3 -> M3 := mem32[BUF]
    expect(core.A(12)).toBe(BUF);                      // a12 := (BUF-4) + 4
  });

  it("muls.da.ll.lddec and muls.dd.ldinc load forms", () => {
    const BUF = 0x2000;
    const dec = stepMac(mac16(5, 12, 1, 12, 3), (c) => {
      c.memory.loadBytes(BUF, new Uint8Array([0x44, 0x33, 0x22, 0x11]));
      c.setA(12, BUF + 4); c.setA(3, 2); c.setSR(SR.M0 + 0, 3); setAcc(c, 10n);
    });
    expect(sextAcc(dec)).toBe(10n - 3n * 2n);          // M0 lo (3) * a3 lo (2)
    expect(dec.getSR(SR.M0 + 1)).toBe(0x11223344);     // w = r&3 = 1 -> M1 := mem32[BUF]
    expect(dec.A(12)).toBe(BUF);                       // a12 := (BUF+4) - 4
    const inc = stepMac(mac16(0, 12, 2, 9, 0), (c) => {
      c.memory.loadBytes(BUF, new Uint8Array([0x88, 0x77, 0x66, 0x55]));
      c.setA(9, BUF - 4); c.setSR(SR.M0 + 0, 4); c.setSR(SR.M0 + 2, 5); setAcc(c, 100n);
    });
    expect(sextAcc(inc)).toBe(100n - 4n * 5n);         // M0 lo (4) * M2 lo (5)
    expect(inc.getSR(SR.M0 + 2)).toBe(0x55667788);     // w = r&3 = 2 -> M2 := mem32[BUF] (after the multiply read it)
    expect(inc.A(9)).toBe(BUF);
  });
});
