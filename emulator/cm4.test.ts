/**
 * Tests for the cycle-counting Cortex-M4 core (cm4.ts), the AB1571AM
 * machine (machine.ts), the integrated SoC (soc.ts) and the benchmark
 * harness (bench/bench.ts).
 *
 * Synthetic tests use hand-assembled Thumb code with hand-computed cycle
 * counts (timing-model.md §3). Real-image tests follow the corpus
 * skip-if-absent pattern of ab157x.test.ts.
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Cm4Core, BusFault, UndefinedInstruction, type Bus } from "./cm4";
import { Ab1571Machine, BootRejected } from "./machine";
import { Ab1571Soc } from "./soc";
import { MB_DOORBELL_TO_DSP, MB_MSG0, MB_MSG1 } from "./dspCore";
import { aes128EncryptBlock } from "./aes";
import { benchCrc8, benchNvdmCksum, benchScatterCopy, benchSiv } from "./bench/bench";

// ---- synthetic bus ---------------------------------------------------------

function makeCore(code: number[], base = 0x1000) {
  const mem = new Map<number, number>();
  code.forEach((b, i) => mem.set(base + i, b));
  const bus: Bus = {
    fetch16: (a) => {
      const v = (mem.get(a) ?? 0) | ((mem.get(a + 1) ?? 0) << 8);
      return v;
    },
    read: (a, s) => {
      let v = 0;
      for (let i = 0; i < s; i++) v |= (mem.get(a + i) ?? 0) << (8 * i);
      return { value: v >>> 0, wait: 0 };
    },
    write: (a, s, val) => {
      for (let i = 0; i < s; i++) mem.set(a + i, (val >> (8 * i)) & 0xff);
      return { wait: 0 };
    },
  };
  const core = new Cm4Core(bus);
  core.pc = base;
  core.sp = 0x9000;
  core.lr = 0xffffffff;
  return { core, mem };
}
const W = (hw: number) => [hw & 0xff, hw >> 8];
const W32 = (hw0: number, hw1: number) => [...W(hw0), ...W(hw1)];

describe("cm4 core semantics + cycles (synthetic)", () => {
  it("sums 1..10 = 55 with hand-computed cycles", () => {
    // movs r0,#0 ; movs r1,#10 ; loop: adds r0,r0,r1 ; subs r1,r1,#1 ; bne loop ; bx lr
    const code = [
      ...W(0x2000), ...W(0x210a), ...W(0x1840), ...W(0x1e49), ...W(0xd1fc), ...W(0x4770),
    ];
    const { core } = makeCore(code);
    const res = core.run({ maxCycles: 1000 });
    expect(res).toBe("returned");
    expect(core.r[0]).toBe(55);
    // 2 movs (2) + 10*(adds+subs) (20) + bne 9 taken (27) + 1 not-taken (1) + bx (3)
    expect(core.cycles).toBe(53);
  });

  it("REV r3, r5 byte-reverses (and is not shadowed by the extend group)", () => {
    const { core } = makeCore([...W(0xba2b), ...W(0x4770)]);
    core.r[5] = 0x17221af7;
    core.step();
    expect(core.r[3]).toBe(0xf71a2217);
  });

  it("CBZ branches forward from pc+4", () => {
    // cbz r0, #0 -> target is the second movs (skips movs r1,#1); bx lr
    const code = [...W(0xb100), ...W(0x2101), ...W(0x2102), ...W(0x4770)];
    const { core } = makeCore(code);
    core.r[0] = 0;
    core.run({ maxCycles: 100 });
    expect(core.r[1]).toBe(2);
  });

  it("ITE block: exactly one of movs pair executes per condition", () => {
    // cmp r0,#0 ; ite eq ; movs r1,#1 ; movs r1,#2 ; bx lr
    const code = [
      ...W(0x2800), // cmp r0, #0
      ...W(0xbf0c), // ite eq
      ...W(0x2101), // movs r1, #1 (then)
      ...W(0x2102), // movs r1, #2 (else)
      ...W(0x4770),
    ];
    const a = makeCore(code); a.core.r[0] = 0; a.core.run({ maxCycles: 100 });
    expect(a.core.r[1]).toBe(1);
    const b = makeCore(code); b.core.r[0] = 5; b.core.run({ maxCycles: 100 });
    expect(b.core.r[1]).toBe(2);
  });

  it("BL round trip via push {lr} / pop {pc}", () => {
    // push {lr} ; bl sub ; movs r0, #7 ; pop {pc} ; sub: movs r0, #3 ; bx lr
    const code = [
      ...W(0xb500), // push {lr}
      ...W32(0xf000, 0xf802), // bl +4 -> sub at 0x100A
      ...W(0x2007), // movs r0, #7
      ...W(0xbd00), // pop {pc}
      ...W(0x2003), // sub: movs r0, #3
      ...W(0x4770), // bx lr
    ];
    const { core } = makeCore(code);
    const res = core.run({ maxCycles: 100 });
    expect(res).toBe("returned");
    expect(core.r[0]).toBe(7); // sub set 3, return, then movs 7 overwrote
  });

  it("divide by zero: result 0 without DIV_0_TRP, UsageFault with it", () => {
    // sdiv r0, r1, r2 = FB92 2001? encoding: hw0=0xFB90|(rn), hw1=(rd<<8)|(rm)
    const code = [...W32(0xfb91, 0x2002), ...W(0x4770)]; // sdiv r0, r1, r2
    const a = makeCore(code);
    a.core.r[1] = 100; a.core.r[2] = 0;
    a.core.run({ maxCycles: 100 });
    expect(a.core.r[0]).toBe(0);
    const b = makeCore(code);
    b.core.r[1] = 100; b.core.r[2] = 0; b.core.div0Trp = true;
    expect(() => b.core.step()).toThrow(BusFault);
  });

  it("B.W T4 is discriminated by hw1[15:12]=1011, not by the hw0 condition field", () => {
    // Regression (Task AH): the stock firmware's memset tail-branch at
    // 0x081DF5AA is F087 B809 — B.W T4 to +0x87012. Its hw0[9:6]=0b0010
    // reads as condition CS in the T3 layout, so a decoder that picks
    // T3-vs-T4 from hw0[9:6] either branches to the T3 target (+0x7012,
    // a literal pool, when CS passes) or drops the branch (when it
    // fails). That misdecode was the stock boot's "peripheral wall":
    // execution landed mid-NVDM-function and called strlen(NULL).
    // The T4 target must be taken regardless of the flags.
    for (const carry of [true, false]) {
      const base = 0x1000;
      const target = base + 4 + 0x87012;
      const { core, mem } = makeCore([...W32(0xf087, 0xb809)], base);
      mem.set(target, 0x70); mem.set(target + 1, 0x47); // bx lr at the target
      core.loadXpsr(carry ? 0x20000000 : 0); // xPSR C bit
      core.step();
      expect(core.pc).toBe(target);
    }
  });

  it("TBB [pc, Rm] branches through the byte table (E8DF F0Rm)", () => {
    // Regression (Task AH): hw1 for TBB is 1111 0000 000x Rm, so the
    // match is (hw1 & 0xFFE0) === 0xF000. With a ===0 compare no TBB
    // ever matched and the instruction fell into the LDRD/STRD decode,
    // raising a spurious unaligned-access UsageFault — the stock
    // boot's second wall (TBB at RAM 0x04001CFA / flash 0x08344522).
    // tbb [pc, r0] at 0x1000; byte table at 0x1004: {0x02, 0x06}.
    const code = [...W32(0xe8df, 0xf000), 0x02, 0x06];
    const a = makeCore(code);
    a.core.r[0] = 0;
    a.core.step();
    expect(a.core.pc).toBe(0x1008); // 0x1004 + 2*2
    const b = makeCore(code);
    b.core.r[0] = 1;
    b.core.step();
    expect(b.core.pc).toBe(0x1010); // 0x1004 + 6*2
  });

  it("unmapped read raises BusFault; undefined instruction throws", () => {
    // Bus that faults on any data access (models unmapped space).
    const faultBus: Bus = {
      fetch16: (a) => (a === 0x1000 ? 0x6800 : 0x4770), // ldr r0, [r0] ; bx lr
      read: (a) => { throw new BusFault("bus", a, "unmapped"); },
      write: () => ({ wait: 0 }),
    };
    const core = new Cm4Core(faultBus);
    core.pc = 0x1000; core.sp = 0x9000; core.lr = 0xffffffff;
    core.r[0] = 0xdead0000;
    expect(() => core.step()).toThrow(BusFault);
    const u = makeCore([...W(0xffff), ...W(0xffff)]);
    expect(() => u.core.step()).toThrow(UndefinedInstruction);
  });

  it("AH3: ldr pc, [sp], #4 (imm8 family) loads PC and writes back, not a PLD no-op", () => {
    // F85D FB04 is the standard epilogue. The PLD early-return used to
    // fire for the imm8 family too, silently dropping the load: the
    // RAM2 registry wrapper at 0x142059FC fell through its epilogue
    // into its literal pool and a malloc body, manufacturing the
    // spurious "first fatal assert" of the AH2 boot wall.
    const { core, mem } = makeCore([...W32(0xf85d, 0xfb04), ...W(0x4770)]);
    const put32 = (addr: number, v: number) => { for (let i = 0; i < 4; i++) mem.set(addr + i, (v >> (8 * i)) & 0xff); };
    put32(0x8000, 0x2001);
    mem.set(0x2000, 0x00); mem.set(0x2001, 0xbf); // nop at target
    core.sp = 0x8000;
    core.step();
    expect(core.pc).toBe(0x2000);
    expect(core.sp).toBe(0x8004);
  });

  it("AH3: non-S ADD.W preserves the flags a preceding ANDS.W set (bounded walk terminates)", () => {
    // The exact sequence from the firmware's bounded log-buffer walk
    // (flash 0x081CE3A4): subs / ands.w / add.w (non-S) / bne. The
    // ADD-family helpers always wrote flags, so the non-S ADD.W
    // destroyed the Z the BNE reads and the loop never terminated.
    const code = [
      ...W(0x3d01),             // subs r5, #1
      ...W32(0xf015, 0x05ff),   // ands.w r5, r5, #0xff
      ...W32(0xf104, 0x0402),   // add.w r4, r4, #2
      ...W(0xd1f9),             // bne back to subs
      ...W(0x4770),             // bx lr
    ];
    const { core } = makeCore(code);
    core.r[5] = 55; core.r[4] = 0;
    let steps = 0;
    while (core.pc !== 0x1000 + code.length - 2 && steps < 1000) { core.step(); steps++; }
    expect(core.r[5]).toBe(0);
    expect(core.r[4]).toBe(2 * 55); // add.w executes once per decrement, 55 in all
  });

  it("AH3: B.W discrimination — BL with J1=J2=0 is a BL; T3 uses direct I1/I2 offsets", () => {
    // BL T1 with J1=J2=0 (hw1[15:12]=1101): I1=I2=1 via NOT(J^S).
    const bl = makeCore([...W32(0xf000, 0xd000), ...W(0x4770)]);
    bl.core.step();
    expect(bl.core.pc).toBe(0x1000 + 4 + 0xc00000);
    expect(bl.core.lr).toBe(0x1000 + 4 + 1);
    // B.W T3 (cond EQ) F000 80E5: offset is +0x1CA with I1=J1, I2=J2
    // used directly (objdump: beq.w +0x1CA); the BL NOT(J^S) rule
    // targeted a wrong address 0x2000 bytes away.
    const t3 = makeCore([...W32(0xf000, 0x80e5), ...W(0x4770)]);
    t3.core.z = true;
    t3.core.step();
    expect(t3.core.pc).toBe(0x1000 + 4 + 0x1ca);
    const t3n = makeCore([...W32(0xf000, 0x80e5), ...W(0x4770)]);
    t3n.core.z = false;
    t3n.core.step();
    expect(t3n.core.pc).toBe(0x1000 + 4);
  });

  it("AH3: bitfield group (0xF3xx) is not shadowed by the DP-immediate decode", () => {
    // BFI r3, r8, #16, #1 (F368 4310): was executed as SBC via the
    // DP-immediate fall-through, scrambling the clock-config writes
    // at RAM 0x040011D6 and wedging the boot in the 0xA2020404 poll.
    const bfi = makeCore([...W32(0xf368, 0x4310), ...W(0x4770)]);
    bfi.core.r[3] = 0xffffffff; bfi.core.r[8] = 0;
    bfi.core.step();
    expect(bfi.core.r[3]).toBe(0xfffeffff);
    // UBFX r1, r1, #4, #13 (F3C1 110C, assembler encoding).
    const ubfx = makeCore([...W32(0xf3c1, 0x110c), ...W(0x4770)]);
    ubfx.core.r[1] = 0x12345678;
    ubfx.core.step();
    expect(ubfx.core.r[1]).toBe(0x567);
    // UBFX r1, r1, #24, #6 (F3C1 6105, the firmware's own encoding).
    const ubfx2 = makeCore([...W32(0xf3c1, 0x6105), ...W(0x4770)]);
    ubfx2.core.r[1] = 0x12345678;
    ubfx2.core.step();
    expect(ubfx2.core.r[1]).toBe(0x12);
  });

  it("AH3: VFP data-processing page (0xEExx) is reachable — VMOV/VCVT/VDIV", () => {
    // The dispatch mask excluded the whole 0xEExx page, so the RAM
    // float delay helper (0x040009F0) died on its first VMOV. The
    // sequence below is the helper's own arithmetic (assembler bytes).
    const code = [
      ...W32(0xee08, 0x0a10),   // vmov s16, r0
      ...W32(0xeeb8, 0x8a48),   // vcvt.f32.u32 s16, s16
      ...W32(0xeefc, 0x7ac8),   // vcvt.u32.f32 s15, s16
      ...W32(0xee17, 0x1a90),   // vmov r1, s15
      ...W32(0xeec7, 0x7a26),   // vdiv.f32 s15, s14, s13
      ...W32(0xee17, 0x2a90),   // vmov r2, s15
      ...W(0x4770),
    ];
    const { core } = makeCore(code);
    core.r[0] = 952;
    core.s[14] = 32768; core.s[13] = 1000;
    for (let i = 0; i < 6; i++) core.step();
    expect(core.r[1]).toBe(952);
    expect(core.r[2]).toBe(0x4203126f); // f32 bits of 32768/1000 = 32.768
  });

  it("AH4: VFP opcode matches mask the destination low bit (hw0 bit 6)", () => {
    // AH3's VFP patterns were fitted to instances and embedded the
    // destination register's low bit (hw0 bit 6): VDIV's base was
    // recorded as the odd-destination value 0xEEC0, VCVT int->float
    // matched only even destinations, float->int only odd ones, and
    // VMUL/VADD/VCMP only even ones. The stock boot's percentage
    // helper (flash 0x081E19A8) died on vcvt.f32.u32 s13, s15
    // (EEF8 6A67). All encodings below are assembler ground truth.
    // vcvt.f32.u32 s13, s15 (the boot's own instruction). The
    // source register's bits are set via a float view (the value
    // is the f32 whose bits are 0xFFFFFFF0; only the bits matter).
    const cvt = makeCore([...W32(0xeef8, 0x6a67), ...W(0x4770)]);
    const bitView = new DataView(new ArrayBuffer(4));
    bitView.setUint32(0, 0xfffffff0);
    cvt.core.s[15] = bitView.getFloat32(0);
    cvt.core.step();
    expect(cvt.core.s[13]).toBe(4294967296); // fround(4294967280)
    // vcvt.u32.f32 s0, s0 (EEBC — even destination, previously
    // missed). The result lands in the register's BITS, so read
    // them back through the view (42.0 as a float is 5.9e-44).
    const cvt2 = makeCore([...W32(0xeebc, 0x0ac0), ...W(0x4770)]);
    cvt2.core.s[0] = 42.9;
    cvt2.core.step();
    bitView.setFloat32(0, cvt2.core.s[0]);
    expect(bitView.getUint32(0)).toBe(42);
    // vdiv.f32 s14, s13, s12 (EE86 7A86 — even destination).
    // (This pin originally carried EE86 7086, which is not VDIV at
    // all: hw1[11:9] != 101 makes it a generic coprocessor CDP
    // encoding. It executed as VDIV only because execVfp had no
    // coprocessor gate — Task CL's differential added one, and the
    // pin now uses the assembler encoding.)
    const div = makeCore([...W32(0xee86, 0x7a86), ...W(0x4770)]);
    div.core.s[13] = 100; div.core.s[12] = 8;
    div.core.step();
    expect(div.core.s[14]).toBe(12.5);
    // vmul.f32 s15, s0, s0 (EE60 — odd destination) and
    // vadd.f32 s15, s0, s0 (EE70 — odd destination).
    const mul = makeCore([...W32(0xee60, 0x7a00), ...W(0x4770)]);
    mul.core.s[0] = 3;
    mul.core.step();
    expect(mul.core.s[15]).toBe(9);
    const add = makeCore([...W32(0xee70, 0x7a00), ...W(0x4770)]);
    add.core.s[0] = 3;
    add.core.step();
    expect(add.core.s[15]).toBe(6);
    // vcmp.f32 s15, s13 (EEF4 — odd destination) sets the FPSCR flags.
    const cmp = makeCore([...W32(0xeef4, 0x7a66), ...W(0x4770)]);
    cmp.core.s[15] = 5; cmp.core.s[13] = 5;
    cmp.core.step();
    expect(cmp.core.fpscrZ).toBe(true);
  });

  it("BU: VLDR/VSTR direction is hw0 bit 4 (the L bit), not bit 8", () => {
    // The 0xEDxx branch read the load/store direction from hw0
    // bit 8 — the P bit, which is 1 in both directions for the
    // immediate-offset form — so every VSTR executed as a VLDR:
    // it stored nothing and loaded the addressed slot's stale
    // contents INTO its source register. An image-wide encoding
    // census discriminates unanimously: all 259 VLDR encodings
    // have hw0 bit 4 = 1, all 75 VSTR encodings have it 0, and
    // bit 8 is 1 in every one of the 334. The boot victim is the
    // NVDM write engine's `vstr s17, [sp]` (flash 0x081E71F0,
    // the exact bytes below): it stores the group/name slice
    // length (10) as the slice write's length argument, but the
    // misdecode loaded the previous write's length (19) into
    // s17 instead, so the write programmed 19 bytes and every
    // appended record failed the engine's read-back checksum.
    const bits = new DataView(new ArrayBuffer(4));
    const setBits = (core: Cm4Core, i: number, v: number) => {
      bits.setUint32(0, v >>> 0); core.s[i] = bits.getFloat32(0);
    };
    const getBits = (core: Cm4Core, i: number): number => {
      bits.setFloat32(0, core.s[i]); return bits.getUint32(0) >>> 0;
    };
    const wordAt = (mem: Map<number, number>, a: number): number =>
      ((mem.get(a) ?? 0) | ((mem.get(a + 1) ?? 0) << 8) |
        ((mem.get(a + 2) ?? 0) << 16) | ((mem.get(a + 3) ?? 0) << 24)) >>> 0;

    // vstr s17, [sp] (EDCD 8A00 — the engine's own instruction):
    // stores s17 and leaves the register alone, overwriting the
    // stale 19 the slot held.
    const st = makeCore([...W32(0xedcd, 0x8a00), ...W(0x4770)]);
    st.mem.set(0x9000, 19);
    setBits(st.core, 17, 10);
    st.core.step();
    expect(wordAt(st.mem, 0x9000)).toBe(10);
    expect(getBits(st.core, 17)).toBe(10);

    // vstr s16, [sp] (ED8D 8A00 — the engine's other vstr, an
    // even destination holding a pointer's bits).
    const st16 = makeCore([...W32(0xed8d, 0x8a00), ...W(0x4770)]);
    setBits(st16.core, 16, 0x0830ea10);
    st16.core.step();
    expect(wordAt(st16.mem, 0x9000)).toBe(0x0830ea10);
    expect(getBits(st16.core, 16)).toBe(0x0830ea10);

    // vldr s17, [sp] (EDDD 8A00): loads, and does not store.
    const ld = makeCore([...W32(0xeddd, 0x8a00), ...W(0x4770)]);
    ld.mem.set(0x9000, 0x78); ld.mem.set(0x9001, 0x56);
    ld.mem.set(0x9002, 0x34); ld.mem.set(0x9003, 0x12);
    setBits(ld.core, 17, 0);
    ld.core.step();
    expect(getBits(ld.core, 17)).toBe(0x12345678);
    expect(wordAt(ld.mem, 0x9000)).toBe(0x12345678);

    // The double forms share the direction bit: vstr d8, [sp]
    // (ED8D 8B00) stores both halves; vldr d9, [sp] (ED9D 8B00)
    // loads them back.
    const dbl = makeCore([
      ...W32(0xed8d, 0x8b00),   // vstr d8, [sp]
      ...W32(0xed9d, 0x9b00),   // vldr d9, [sp]
      ...W(0x4770),
    ]);
    setBits(dbl.core, 16, 0xaabbccdd); setBits(dbl.core, 17, 0x11223344);
    dbl.core.step();
    expect(wordAt(dbl.mem, 0x9000)).toBe(0xaabbccdd);
    expect(wordAt(dbl.mem, 0x9004)).toBe(0x11223344);
    setBits(dbl.core, 18, 0); setBits(dbl.core, 19, 0);
    dbl.core.step();
    expect(getBits(dbl.core, 18)).toBe(0xaabbccdd);
    expect(getBits(dbl.core, 19)).toBe(0x11223344);

    // The engine's failure shape in miniature: a stale length in
    // the argument slot, the real length moved into s17 and
    // stored over it — the slot must end up holding 10.
    const eng = makeCore([
      ...W(0x9000),             // str r0, [sp]
      ...W32(0xee08, 0x3a90),   // vmov s17, r3
      ...W32(0xedcd, 0x8a00),   // vstr s17, [sp]
      ...W(0x9a00),             // ldr r2, [sp]
      ...W(0x4770),
    ]);
    eng.core.r[0] = 19; eng.core.r[3] = 10;
    const res = eng.core.run({ maxCycles: 100 });
    expect(res).toBe("returned");
    expect(eng.core.r[2]).toBe(10);
  });

  it("AH3: SXTH.W (Rn=1111) is not stolen by the shift-by-register group", () => {
    // FA0F FC84 (sxth.w ip, r4) used to execute as lsl.w ip, pc, r4,
    // leaving ip = the instruction's own address; the next table load
    // through [r5, ip, lsl #2] read unmapped 0xC27FACA8.
    const sx = makeCore([...W32(0xfa0f, 0xfc84), ...W(0x4770)]);
    sx.core.r[4] = 0x1234f678;
    sx.core.step();
    expect(sx.core.r[12]).toBe(0xfffff678);
    // The genuine shift-by-register form still works (Rn != 1111).
    const lsl = makeCore([...W32(0xfa00, 0xfc04), ...W(0x4770)]);
    lsl.core.r[0] = 1; lsl.core.r[4] = 2;
    lsl.core.step();
    expect(lsl.core.r[12]).toBe(4);
  });

  it("BI: CMN.W immediate (F110 0F51) sets flags and discards the result — no write to PC", () => {
    // Task BI: dpLogic's Rd=1111 discard set named CMP/TST/TEQ but
    // omitted CMN (op 0x8, the test form of ADD), so this exact
    // encoding — calloc's overflow check at RAM2 0x142047BA,
    // `cmn.w r0, #81` with r0 = 0 — wrote r0+81 = 0x51 to the PC
    // and branched to 0x50, raising the UsageFault that parked
    // host-init (docs/fault-model.md, Task BI addendum). The
    // encoding is assembler-verified (arm-none-eabi-as: cmn.w
    // r0, #81 = f110 0f51).
    const { core } = makeCore([...W32(0xf110, 0x0f51), ...W(0x4770)]);
    core.r[0] = 0;
    core.step();
    expect(core.pc).toBe(0x1004); // fell through, did not branch to 0x50
    expect(core.r[0]).toBe(0); // result discarded, Rn untouched
    expect(core.n).toBe(false);
    expect(core.z).toBe(false);
    expect(core.c).toBe(false); // 0 + 81 produces no carry
    expect(core.v).toBe(false);
    // Carry case: 0xFFFFFFFF + 81 wraps to 0x50 with carry out.
    const t2 = makeCore([...W32(0xf110, 0x0f51), ...W(0x4770)]);
    t2.core.r[0] = 0xffffffff;
    t2.core.step();
    expect(t2.core.pc).toBe(0x1004);
    expect(t2.core.c).toBe(true);
    expect(t2.core.z).toBe(false);
    expect(t2.core.r[0]).toBe(0xffffffff);
  });

  it("BI: CMN.W register form (EB10 0F01) also discards; BHI after CMN follows the flags", () => {
    // The register path (0xEA00 block) funnels into the same
    // dpLogic, so the same omission applied: cmn.w r0, r1 =
    // eb10 0f01 (assembler-verified). 5 + (-5) = 0 -> Z=1, C=1.
    const { core } = makeCore([...W32(0xeb10, 0x0f01), ...W(0x4770)]);
    core.r[0] = 5; core.r[1] = 0xfffffffb;
    core.step();
    expect(core.pc).toBe(0x1004);
    expect(core.z).toBe(true);
    expect(core.c).toBe(true);
    expect(core.r[0]).toBe(5);
    // The calloc sequence itself: cmn.w r0, #81 ; bhi err.
    // Layout: cmn ; bhi -> marker2 ; movs r1,#1 ; b -> end ;
    // marker2: movs r1,#2 ; end: bx lr.
    const seqCode = [
      ...W32(0xf110, 0x0f51), // 0x1000 cmn.w r0, #81
      ...W(0xd801), // 0x1004 bhi +2 -> 0x100a
      ...W(0x2101), // 0x1006 movs r1, #1 (fall-through)
      ...W(0xe000), // 0x1008 b +0 -> 0x100c
      ...W(0x2102), // 0x100a movs r1, #2 (bhi target)
      ...W(0x4770), // 0x100c bx lr
    ];
    // r0 = 0 -> C=0 -> BHI not taken, fall-through marker runs.
    const seq = makeCore(seqCode);
    seq.core.r[0] = 0;
    expect(seq.core.run({ maxCycles: 100 })).toBe("returned");
    expect(seq.core.r[1]).toBe(1);
    // r0 = 0xFFFFFFFF -> C=1, Z=0 -> BHI taken.
    const seq2 = makeCore(seqCode);
    seq2.core.r[0] = 0xffffffff;
    expect(seq2.core.run({ maxCycles: 100 })).toBe("returned");
    expect(seq2.core.r[1]).toBe(2);
  });

  it("BR: the sysram memcpy tail copies exactly len bytes for len 1/2/3 (defect 2: the storage-read over-deposit)", () => {
    // Task BR (defect 2 of Task BQ, isolated): the modelled
    // storage read's one-byte over-deposit is this core's IT
    // decode, not the operation-block model. The sysram bounded
    // read service copies with the shared memcpy; its small-size
    // tail (sysram 0x04000420, bytes verbatim) ends in
    // `cmp r2,#3 ; itt eq ; ldrbeq ; strbeq`. The old hint
    // decode took the selector from imm8's LOW nibble, so ITT EQ
    // (imm8 0x04) was eaten as a "hint" and the EQ block ran
    // unconditionally: a 2-byte copy deposited a third byte —
    // the flash byte after the NVDM item's trailing checksum,
    // which lands on the walker's header copy and corrupts the
    // directory entry of exactly each unit's last item
    // (docs/fault-model.md, Task BR addendum).
    const TAIL = [
      0x00, 0x2a, // cmp r2, #0
      0x08, 0xbf, // it eq
      0x70, 0x47, // bxeq lr
      0x11, 0xf8, 0x01, 0x3b, // ldrb.w r3, [r1], #1
      0x00, 0xf8, 0x01, 0x3b, // strb.w r3, [r0], #1
      0x02, 0x2a, // cmp r2, #2
      0x24, 0xbf, // itt cs
      0x11, 0xf8, 0x01, 0x3b, // ldrbcs.w r3, [r1], #1
      0x00, 0xf8, 0x01, 0x3b, // strbcs.w r3, [r0], #1
      0x03, 0x2a, // cmp r2, #3
      0x04, 0xbf, // itt eq
      0x11, 0xf8, 0x01, 0x3b, // ldrbeq.w r3, [r1], #1
      0x00, 0xf8, 0x01, 0x3b, // strbeq.w r3, [r0], #1
      0x70, 0x47, // bx lr
    ];
    const SRC = 0x2000, DST = 0x3000;
    for (const len of [1, 2, 3]) {
      const { core, mem } = makeCore(TAIL);
      // Source: AA BB CC DD — a len-2 copy must not touch CC.
      [0xaa, 0xbb, 0xcc, 0xdd].forEach((b, i) => mem.set(SRC + i, b));
      core.r[0] = DST; core.r[1] = SRC; core.r[2] = len;
      expect(core.run({ maxCycles: 1000 })).toBe("returned");
      expect(core.r[0] - DST).toBe(len); // exactly len bytes deposited
      expect(core.r[1] - SRC).toBe(len); // exactly len bytes read
      for (let i = 0; i < len; i++) expect(mem.get(DST + i)).toBe([0xaa, 0xbb, 0xcc][i]);
      expect(mem.get(DST + len) ?? 0).toBe(0); // the over-deposit byte stays untouched
    }
  });

  it("BR: IT encodings with firstcond EQ and mask 1..4 are IT, not hints (ITTTE EQ is not a WFI)", () => {
    // The other half of the Task BR decode defect: the fault
    // handler's supposed WFI park at flash 0x082676D0 was the
    // halfword at 0x082676CE — ITTTE EQ (0xBF03: firstcond EQ,
    // mask 0011, T/T/T/E over the crash-record function's
    // conditional loads) — misread as hint 3, halting the core
    // with a fake "wfi". ITTT EQ (0xBF02) and ITT EQ (0xBF04,
    // in the memcpy test above) were likewise eaten (as
    // "hints" 2/4), so their blocks ran unconditionally; ITE
    // EQ (0xBF0C, mask 12) fell outside the eaten range and
    // decoded correctly even before — it is pinned below
    // against regression. (Mask recap: the lowest set mask bit sets
    // the block length — 8=1, 4=2, 2=3, 1=4 instructions — and
    // mask bits [3:1] are the T/E bits of instructions 2..4.)
    // ittte eq (0xBF03): movs r1,#1 (T) / movs r2,#2 (T) /
    // movs r3,#3 (T) / movs r4,#4 (E)
    const ittte = [...W(0xbf03), ...W(0x2101), ...W(0x2202), ...W(0x2303), ...W(0x2404), ...W(0x4770)];
    const t = makeCore([...W(0x2001), ...W(0x2801), ...ittte]); // movs r0,#1 ; cmp r0,#1 (Z=1)
    expect(t.core.run({ maxCycles: 100 })).toBe("returned"); // NOT a fake "wfi" halt
    expect([t.core.r[1], t.core.r[2], t.core.r[3], t.core.r[4]]).toEqual([1, 2, 3, 0]);
    const e = makeCore([...W(0x2001), ...W(0x2802), ...ittte]); // cmp r0,#2 (Z=0)
    expect(e.core.run({ maxCycles: 100 })).toBe("returned");
    expect([e.core.r[1], e.core.r[2], e.core.r[3], e.core.r[4]]).toEqual([0, 0, 0, 4]);
    // ite eq (0xBF0C): movs r1,#2 (T) / movs r1,#3 (E)
    const ite = [...W(0xbf0c), ...W(0x2102), ...W(0x2103), ...W(0x4770)];
    const t2 = makeCore([...W(0x2001), ...W(0x2801), ...ite]);
    expect(t2.core.run({ maxCycles: 100 })).toBe("returned");
    expect(t2.core.r[1]).toBe(2);
    const e2 = makeCore([...W(0x2001), ...W(0x2802), ...ite]);
    expect(e2.core.run({ maxCycles: 100 })).toBe("returned");
    expect(e2.core.r[1]).toBe(3);
    // ittt eq (0xBF02): three T instructions, all gated on EQ.
    const ittt = [...W(0xbf02), ...W(0x2101), ...W(0x2202), ...W(0x2303), ...W(0x4770)];
    const t3 = makeCore([...W(0x2000), ...W(0x2800), ...ittt]); // cmp r0,#0 (Z=1)
    expect(t3.core.run({ maxCycles: 100 })).toBe("returned");
    expect([t3.core.r[1], t3.core.r[2], t3.core.r[3]]).toEqual([1, 2, 3]);
    const f3 = makeCore([...W(0x2001), ...W(0x2800), ...ittt]); // cmp r0,#0 (Z=0)
    expect(f3.core.run({ maxCycles: 100 })).toBe("returned");
    expect([f3.core.r[1], f3.core.r[2], f3.core.r[3]]).toEqual([0, 0, 0]);
  });

  it("BR: the genuine hint encodings still behave (WFI 0xBF30 halts; YIELD/WFE/SEV are NOPs)", () => {
    // The hint selector is imm8[7:4] with imm8[3:0] == 0. Before
    // the fix, 0xBF30 (WFI) fell into the IT branch and set a
    // spurious IT state instead of halting.
    const w = makeCore([...W(0xbf30), ...W(0x4770)]);
    expect(w.core.run({ maxCycles: 100 })).toBe("wfi");
    for (const hint of [0xbf10, 0xbf20, 0xbf40]) { // YIELD / WFE / SEV
      const h = makeCore([...W(hint), ...W(0x2007), ...W(0x4770)]);
      expect(h.core.run({ maxCycles: 100 })).toBe("returned");
      expect(h.core.r[0]).toBe(7);
      expect(h.core.itState).toBe(0); // no spurious IT state
    }
  });

  it("AH3: VPUSH {d8} moves SP and saves the register before VLDR/VSTR decode", () => {
    // VPUSH (ED2D 8B02) matches the VLDR/VSTR mask; decoded as a load
    // it never pushed, while VPOP popped — an 8-byte imbalance per
    // call that overwrote the float helper's saved LR with 0.
    const { core, mem } = makeCore([...W32(0xed2d, 0x8b02), ...W32(0xecbd, 0x8b02), ...W(0x4770)]);
    core.sp = 0x8000;
    core.s[16] = 1.5; core.s[17] = 0; // d8 = 1.5
    core.step();
    expect(core.sp).toBe(0x8000 - 8);
    const lo = (mem.get(0x7ff8) ?? 0) | ((mem.get(0x7ff9) ?? 0) << 8) | ((mem.get(0x7ffa) ?? 0) << 16) | ((mem.get(0x7ffb) ?? 0) << 24);
    expect(lo >>> 0).toBe(0x3fc00000); // f64 1.5 low word
    core.s[16] = 0; core.s[17] = 0;
    core.step();
    expect(core.sp).toBe(0x8000);
    expect(core.s[16]).toBe(1.5);
  });

  it("faults-as-exceptions: undefined instruction enters the UsageFault handler", () => {
    const { core, mem } = makeCore([...W(0xde00), ...W(0x4770)]); // UDF #0 (permanently undefined)
    // Vector table at 0x2000: UsageFault vector (exc 6) at 0x2000+24.
    const vt = 0x2000;
    const handler = 0x3000;
    const put32 = (addr: number, v: number) => { for (let i = 0; i < 4; i++) mem.set(addr + i, (v >> (8 * i)) & 0xff); };
    put32(vt + 24, handler | 1);
    // handler: bx lr (returns via EXC_RETURN in lr after entry)
    mem.set(handler, 0x70); mem.set(handler + 1, 0x47);
    core.vtor = vt;
    core.faultsAsExceptions = true;
    core.step();
    expect(core.ipsr).toBe(6);
    expect(core.pc).toBe(handler);
  });
});

describe("cm4 decoder: branch/template collisions + FA-page parallel group (Task BP)", () => {
  // All 32-bit encodings below are arm-none-eabi-as output for the named
  // instruction (r0, r1, r2 forms unless noted), not hand-derived bits.
  const plant = (mem: Map<number, number>, addr: number, bytes: number[]) => bytes.forEach((b, i) => mem.set(addr + i, b));

  it("BL whose hw0 matches the MOVT template still branches", () => {
    // bl +0x2C0100 encodes as F2C0 F87E: hw0 & 0xFBF0 == 0xF2C0 (the MOVT
    // template). MOVW/MOVT carry imm3 at hw1[14:12], so hw1[15] is a
    // template 0 for them; every B.W/BL has hw1[15]=1. The pre-fix core
    // dispatched on hw0 alone and executed this BL as a MOVT into r8,
    // falling through.
    const { core, mem } = makeCore([...W32(0xf2c0, 0xf87e), ...W(0x20ee), ...W(0x4770)]);
    plant(mem, 0x2c1100, [...W(0x2042), ...W(0xe7fe)]); // target: movs r0,#0x42 ; b .
    core.run({ maxCycles: 100 });
    expect(core.r[0]).toBe(0x42);
  });

  it("BL whose hw0 is in the F300 bitfield page still branches", () => {
    // bl +0x300100 encodes as F300 F87E (hw1[15]=1); the pre-fix core
    // routed it into the SSAT/USAT/bitfield block, whose templates all
    // carry hw1[15]=0.
    const { core, mem } = makeCore([...W32(0xf300, 0xf87e), ...W(0x20ee), ...W(0x4770)]);
    plant(mem, 0x301100, [...W(0x2042), ...W(0xe7fe)]); // target: movs r0,#0x42 ; b .
    core.run({ maxCycles: 100 });
    expect(core.r[0]).toBe(0x42);
  });

  it("the genuine bls.w F240 8085 (main's registry loop) honours its condition", () => {
    // The exact encoding at flash 0x08261BD8: cmp r4,#15 ; bls.w +0x10A.
    // hw0 & 0xFBF0 == 0xF240 (the MOVW template): the pre-fix core ran it
    // as MOVW r0, #0x85 every iteration and never took the loop branch.
    const taken = makeCore([...W(0x2402), ...W(0x2c0f), ...W32(0xf240, 0x8085), ...W(0x21ee), ...W(0x4770)]);
    plant(taken.mem, 0x1112, [...W(0x2142), ...W(0xe7fe)]); // target (insn at 0x1004, T3 offset +0x10A): movs r1,#0x42 ; b .
    taken.core.run({ maxCycles: 100 });
    expect(taken.core.r[1]).toBe(0x42);

    const skipped = makeCore([...W(0x2414), ...W(0x2c0f), ...W32(0xf240, 0x8085), ...W(0x21ee), ...W(0x4770)]);
    skipped.core.r[0] = 0xdeadbeef;
    skipped.core.run({ maxCycles: 100 });
    expect(skipped.core.r[1]).toBe(0xee); // fell through
    expect(skipped.core.r[0]).toBe(0xdeadbeef); // and wrote no register
  });

  it("genuine MOVW/MOVT (hw1 bit15 = 0) still execute, with the i bit from hw0[10]", () => {
    const { core } = makeCore([...W32(0xf242, 0x5034), ...W32(0xf6ca, 0x30cd), ...W(0x4770)]);
    core.run({ maxCycles: 100 });
    expect(core.r[0]).toBe(0xabcd2534); // movw r0,#0x2534 ; movt r0,#0xABCD
    // movw r0, #0x800 = F640 0000: the immediate's bit 11 lives at
    // hw0[10]; reading it from hw1[15] (a template 0) decoded this as 0.
    const iBit = makeCore([...W32(0xf640, 0x0000), ...W(0x4770)]);
    iBit.core.run({ maxCycles: 100 });
    expect(iBit.core.r[0]).toBe(0x800);
  });

  it("genuine BFI/SBFX (F300 page, hw1 bit15 = 0) still execute", () => {
    const bfi = makeCore([...W32(0xf361, 0x100b), ...W(0x4770)]); // bfi r0, r1, #4, #8
    bfi.core.r[0] = 0; bfi.core.r[1] = 0xab;
    bfi.core.run({ maxCycles: 100 });
    expect(bfi.core.r[0]).toBe(0xab0);
    const sbfx = makeCore([...W32(0xf341, 0x1007), ...W(0x4770)]); // sbfx r0, r1, #4, #8
    sbfx.core.r[1] = 0xf80;
    sbfx.core.run({ maxCycles: 100 });
    expect(sbfx.core.r[0]).toBe(0xfffffff8);
  });

  const runPair = (enc: [number, number], r1: number, r2: number) => {
    const { core } = makeCore([...W32(enc[0], enc[1]), ...W(0x4770)]);
    core.r[1] = r1; core.r[2] = r2;
    core.run({ maxCycles: 50 });
    return core;
  };

  it("UADD8/USUB8 compute per-byte lanes and set GE per lane", () => {
    const a = runPair([0xfa81, 0xf042], 0xff028001, 0x02030401); // uadd8 r0, r1, r2
    expect(a.r[0]).toBe(0x01058402);
    expect(a.ge).toBe(0b1000); // only the top lane carries
    const s = runPair([0xfac1, 0xf042], 0x02030401, 0x01020304); // usub8 r0, r1, r2
    expect(s.r[0]).toBe(0x010101fd);
    expect(s.ge).toBe(0b1110); // only the bottom lane borrows
  });

  it("SADD8 sets GE from the signed lane result", () => {
    const c = runPair([0xfa81, 0xf002], 0x000000fe, 0x00000001); // sadd8: -2 + 1 = -1 in lane 0
    expect(c.r[0]).toBe(0x000000ff);
    expect(c.ge).toBe(0b1110);
  });

  it("SEL after UADD8 picks bytes by GE (the memchr word-path idiom)", () => {
    const { core } = makeCore([...W32(0xfa81, 0xf342), ...W32(0xfaa4, 0xf085), ...W(0x4770)]);
    core.r[1] = 0xff028001; core.r[2] = 0x02030401; // uadd8 r3, r1, r2 -> GE = 0b1000
    core.r[4] = 0xaaaaaaaa; core.r[5] = 0xbbbbbbbb; // sel r0, r4, r5
    core.run({ maxCycles: 50 });
    expect(core.r[3]).toBe(0x01058402);
    expect(core.r[0]).toBe(0xaabbbbbb); // only the top byte comes from r4
  });

  it("SADD16 is not REVSH and SASX is not SEL", () => {
    const a = runPair([0xfa91, 0xf002], 0x00010002, 0x00010001); // sadd16 r0, r1, r2
    expect(a.r[0]).toBe(0x00020003);
    expect(a.ge).toBe(0b1111);
    const x = runPair([0xfaa1, 0xf002], 0x00020003, 0x00040005); // sasx: lo = 3-4, hi = 2+5
    expect(x.r[0]).toBe(0x0007ffff);
    expect(x.ge).toBe(0b1100);
  });

  it("QADD8 saturates, sets Q, and leaves GE unchanged", () => {
    const { core } = makeCore([...W32(0xfa81, 0xf342), ...W32(0xfa81, 0xf012), ...W(0x4770)]);
    core.r[1] = 0xff028001; core.r[2] = 0x02030401; // uadd8 r3, r1, r2 -> GE = 0b1000
    core.step();
    core.r[1] = 0x7f7f7f7f; core.r[2] = 0x01010101; // qadd8 r0, r1, r2
    core.step();
    expect(core.r[0]).toBe(0x7f7f7f7f);
    expect(core.q).toBe(true);
    expect(core.ge).toBe(0b1000);
  });

  it("SHADD8 halves the signed lane sums and sets GE from the unhalved sum", () => {
    const c = runPair([0xfa81, 0xf022], 0x02040608, 0x01020304); // shadd8 r0, r1, r2
    expect(c.r[0]).toBe(0x01030406);
    expect(c.ge).toBe(0b1111);
  });

  it("UQADD16 saturates the overflowing halfword and sets Q", () => {
    const c = runPair([0xfa91, 0xf052], 0xffff0001, 0x00010002); // uqadd16 r0, r1, r2
    expect(c.r[0]).toBe(0xffff0003);
    expect(c.q).toBe(true);
  });

  it("UHADD16 averages and sets GE pairs on carry", () => {
    const a = runPair([0xfa91, 0xf062], 0x00030005, 0x00010003); // uhadd16 r0, r1, r2
    expect(a.r[0]).toBe(0x00020004);
    expect(a.ge).toBe(0);
    const b = runPair([0xfa91, 0xf062], 0xffff0000, 0xffff0000);
    expect(b.r[0]).toBe(0xffff0000);
    expect(b.ge).toBe(0b1100);
  });

  it("QDADD doubles the second operand; QSUB subtracts in syntax order (map and field order were both wrong)", () => {
    // Unicorn ground truth: qdadd r1=1, r2=2 -> 5 (1 + 2*2);
    // qsub r1=10, r2=3 -> 7. The QADD family encodes its first operand
    // in hw1[3:0] and its second in hw0[3:0] — the reverse of the
    // parallel rows — and hw1[7:4] 9/A are QDADD/QSUB (the previous
    // map had them swapped).
    const d = runPair([0xfa82, 0xf091], 1, 2); // qdadd r0, r1, r2
    expect(d.r[0]).toBe(5);
    const dSat = runPair([0xfa82, 0xf091], 0x40000000, 0x40000000);
    expect(dSat.r[0]).toBe(0x7fffffff); // sat(0x40000000 + sat(2*0x40000000))
    const s = runPair([0xfa82, 0xf0a1], 10, 3); // qsub r0, r1, r2
    expect(s.r[0]).toBe(7);
    const sSat = runPair([0xfa82, 0xf0a1], 0x80000000, 0x00000001);
    expect(sSat.r[0]).toBe(0x80000000); // sat(-2^31 - 1)
  });
});

describe("cm4 decoder differential fixes (Task CL)", () => {
  // Every encoding below is arm-none-eabi-as output (cortex-m4,
  // fpv5-d16) for the named instruction, found by the Capstone
  // differential in emulator/tools/cm4_decode_check.py over the
  // census visited streams. Pre-fix behaviour is named in each test.

  it("ADDW adds imm12 (was: executed as AND with a ThumbExpandImm constant); SUBW subtracts (was: UndefinedInstruction)", () => {
    const a = makeCore([...W32(0xf200, 0x11b3), ...W(0x4770)]); // addw r1, r0, #0x1b3
    a.core.r[0] = 0x12345678;
    a.core.step();
    expect(a.core.r[1]).toBe(0x1234582b);
    expect(a.core.lastDecode).toBe("addw");
    const b = makeCore([...W32(0xf2a5, 0x35ff), ...W(0x4770)]); // subw r5, r5, #0x3ff
    b.core.r[5] = 0x12345678;
    b.core.step();
    expect(b.core.r[5]).toBe(0x12345279);
    expect(b.core.lastDecode).toBe("subw");
    const c = makeCore([...W32(0xf600, 0x71ff), ...W(0x4770)]); // addw r1, r0, #0xfff
    c.core.r[0] = 1;
    c.core.step();
    expect(c.core.r[1]).toBe(0x1000);
  });

  it("extend-and-add: UXTAH/UXTAB execute (were Undefined), SXTAH adds (was eaten as LSL.W)", () => {
    const a = makeCore([...W32(0xfa12, 0xf183), ...W(0x4770)]); // uxtah r1, r2, r3
    a.core.r[2] = 0x1000; a.core.r[3] = 0x1234abcd;
    a.core.step();
    expect(a.core.r[1]).toBe(0x1000 + 0xabcd);
    expect(a.core.lastDecode).toBe("uxtah");
    const b = makeCore([...W32(0xfa02, 0xf183), ...W(0x4770)]); // sxtah r1, r2, r3
    b.core.r[2] = 0x1000; b.core.r[3] = 0x0000abcd;
    b.core.step();
    expect(b.core.r[1]).toBe((0x1000 - 0x5433) >>> 0);
    expect(b.core.lastDecode).toBe("sxtah");
    const c = makeCore([...W32(0xfa52, 0xf1a3), ...W(0x4770)]); // uxtab r1, r2, r3, ror #16
    c.core.r[2] = 0x1000; c.core.r[3] = 0xabcd1234;
    c.core.step();
    expect(c.core.r[1]).toBe(0x1000 + 0xcd); // ror #16 then zero-extend byte
    expect(c.core.lastDecode).toBe("uxtab");
  });

  it("shift-by-register S forms execute and set flags (were UndefinedInstruction)", () => {
    const a = makeCore([...W32(0xfa52, 0xf103), ...W(0x4770)]); // asrs.w r1, r2, r3
    a.core.r[2] = 0x80000000; a.core.r[3] = 4;
    a.core.step();
    expect(a.core.r[1]).toBe(0xf8000000);
    expect(a.core.n).toBe(true);
    expect(a.core.lastDecode).toBe("asrs");
    const b = makeCore([...W32(0xfa12, 0xf103), ...W(0x4770)]); // lsls.w r1, r2, r3
    b.core.r[2] = 0x40000000; b.core.r[3] = 1;
    b.core.step();
    expect(b.core.r[1]).toBe(0x80000000);
    expect(b.core.c).toBe(false);
  });

  it("register-offset LDRSB sign-extends (was LDRB); LDRSH likewise", () => {
    const a = makeCore([...W32(0xf913, 0x0020), ...W(0x4770)]); // ldrsb.w r0, [r3, r0, lsl #2]
    a.mem.set(0x2004, 0x80);
    a.core.r[3] = 0x2000; a.core.r[0] = 1;
    a.core.step();
    expect(a.core.r[0]).toBe(0xffffff80);
    expect(a.core.lastDecode).toBe("ldrsb");
    const b = makeCore([...W32(0xf933, 0x0020), ...W(0x4770)]); // ldrsh.w r0, [r3, r0, lsl #2]
    b.mem.set(0x2004, 0x00); b.mem.set(0x2005, 0x80);
    b.core.r[3] = 0x2000; b.core.r[0] = 1;
    b.core.step();
    expect(b.core.r[0]).toBe(0xffff8000);
    expect(b.core.lastDecode).toBe("ldrsh");
  });

  it("VLDM/VSTM general form stores/loads the register list (was decoded as VMOV two-register)", () => {
    const a = makeCore([...W32(0xec80, 0x8a10), ...W(0x4770)]); // vstmia r0, {s16-s31}
    for (let i = 0; i < 16; i++) a.core.s[16 + i] = i + 0.5;
    a.core.r[0] = 0x2000;
    a.core.step();
    expect(a.core.lastDecode).toBe("vstmia");
    const word = (addr: number) => (a.mem.get(addr) ?? 0) | ((a.mem.get(addr + 1) ?? 0) << 8) |
      ((a.mem.get(addr + 2) ?? 0) << 16) | ((a.mem.get(addr + 3) ?? 0) << 24);
    const f32 = (v: number) => { const buf = new ArrayBuffer(4); new Float32Array(buf)[0] = v; return new Uint32Array(buf)[0]; };
    expect(word(0x2000) >>> 0).toBe(f32(0.5));
    expect(word(0x2000 + 15 * 4) >>> 0).toBe(f32(15.5));
    expect(a.core.r[0]).toBe(0x2000); // no writeback without !
    const b = makeCore([...W32(0xecb0, 0x0a04), ...W(0x4770)]); // vldmia r0!, {s0-s3}
    for (let i = 0; i < 4; i++) {
      const bits = f32(i + 1.25);
      for (let j = 0; j < 4; j++) b.mem.set(0x2000 + i * 4 + j, (bits >> (8 * j)) & 0xff);
    }
    b.core.r[0] = 0x2000;
    b.core.step();
    expect(b.core.lastDecode).toBe("vldmia");
    expect([...b.core.s.slice(0, 4)]).toEqual([1.25, 2.25, 3.25, 4.25]);
    expect(b.core.r[0]).toBe(0x2010);
  });

  it("VFP register ops: VMOV/VABS/VNEG/VSQRT and VCMP/VCMPE with #0 (were UndefinedInstruction)", () => {
    const a = makeCore([...W32(0xeeb0, 0x8a47), ...W(0x4770)]); // vmov.f32 s16, s14
    a.core.s[14] = 3.5;
    a.core.step();
    expect(a.core.s[16]).toBe(3.5);
    expect(a.core.lastDecode).toBe("vmov.f32");
    const b = makeCore([...W32(0xeeb1, 0x6a46), ...W(0x4770)]); // vneg.f32 s12, s12
    b.core.s[12] = 1.5;
    b.core.step();
    expect(b.core.s[12]).toBe(-1.5);
    const c = makeCore([...W32(0xeeb1, 0x0ac0), ...W(0x4770)]); // vsqrt.f32 s0, s0
    c.core.s[0] = 2.25;
    c.core.step();
    expect(c.core.s[0]).toBe(1.5);
    const d = makeCore([...W32(0xeeb5, 0x0a40), ...W(0x4770)]); // vcmp.f32 s0, #0
    d.core.s[0] = -1;
    d.core.step();
    expect(d.core.lastDecode).toBe("vcmp.f32");
    expect([d.core.fpscrN, d.core.fpscrZ, d.core.fpscrC, d.core.fpscrV]).toEqual([true, false, false, false]);
    const e = makeCore([...W32(0xeeb0, 0x6ac6), ...W(0x4770)]); // vabs.f32 s12, s12
    e.core.s[12] = -2.5;
    e.core.step();
    expect(e.core.s[12]).toBe(2.5);
  });

  it("VFMA family semantics (Unicorn oracle: vd=10, vn*vm=6 -> 16 / 4 / -16 / -4)", () => {
    const run = (hw0: number, hw1: number) => {
      const { core } = makeCore([...W32(hw0, hw1), ...W(0x4770)]);
      core.s[0] = 10; core.s[1] = 3; core.s[2] = 2; core.s[22] = 3; core.s[15] = 2;
      core.step();
      return core;
    };
    expect(run(0xeeab, 0x0a27).s[0]).toBe(16); // vfma.f32 s0, s22, s15
    expect(run(0xeeab, 0x0a67).s[0]).toBe(4); // vfms.f32 s0, s22, s15 (bit6 set)
    expect(run(0xee90, 0x0ac1).s[0]).toBe(-16); // vfnma.f32 s0, s1, s2
    expect(run(0xee90, 0x0a81).s[0]).toBe(-4); // vfnms.f32 s0, s1, s2
    expect(run(0xeeab, 0x0a27).lastDecode).toBe("vfma.f32");
  });

  it("VMOV immediate and VCVT float<->float / fixed-point (were UndefinedInstruction)", () => {
    const a = makeCore([...W32(0xeeb7, 0x8a00), ...W(0x4770)]); // vmov.f32 s16, #1.0
    a.core.step();
    expect(a.core.s[16]).toBe(1.0);
    const b = makeCore([...W32(0xeef6, 0x7a00), ...W(0x4770)]); // vmov.f32 s15, #0.5
    b.core.step();
    expect(b.core.s[15]).toBe(0.5);
    const c = makeCore([...W32(0xeeb7, 0x0ac0), ...W(0x4770)]); // vcvt.f64.f32 d0, s0
    c.core.s[0] = 1.5;
    c.core.step();
    expect(c.core.lastDecode).toBe("vcvt.f64.f32");
    const d = makeCore([...W32(0xeefe, 0x7aeb), ...W(0x4770)]); // vcvt.s32.f32 s15, s15, #9
    d.core.s[15] = 1.5;
    d.core.step();
    const buf = new ArrayBuffer(4); new Float32Array(buf)[0] = d.core.s[15];
    expect(new Uint32Array(buf)[0]).toBe(768);
  });

it("ORN keeps its Rn operand (was MVN); VNMUL negates (was VMUL); VNEG odd-destination is not VMRS", () => {
    const a = makeCore([...W32(0xf063, 0x03ff), ...W(0x4770)]); // orn r3, r3, #0xff
    a.core.r[3] = 0x0f0f0000;
    a.core.step();
    expect(a.core.r[3]).toBe(0xffffff00); // 0x0f0f0000 | ~0xff
    expect(a.core.lastDecode).toBe("orn");
    const b = makeCore([...W32(0xee29, 0x0ae9), ...W(0x4770)]); // vnmul.f32 s0, s19, s19
    b.core.s[19] = 3;
    b.core.step();
    expect(b.core.s[0]).toBe(-9);
    expect(b.core.lastDecode).toBe("vnmul.f32");
    const c = makeCore([...W32(0xeef1, 0x5a65), ...W(0x4770)]); // vneg.f32 s11, s11
    c.core.s[11] = 2.5;
    c.core.step();
    expect(c.core.s[11]).toBe(-2.5);
    expect(c.core.lastDecode).toBe("vneg.f32");
    const d = makeCore([...W32(0xee00, 0x0a81), ...W(0x4770)]); // vmla.f32 s0, s1, s2
    d.core.s[0] = 10; d.core.s[1] = 3; d.core.s[2] = 2;
    d.core.step();
    expect(d.core.s[0]).toBe(16);
  });

  it("USAT is not MSR (hw1[15] discriminates the F380 page); coprocessor/NEON space fails loud", () => {
    const a = makeCore([...W32(0xf380, 0x0007), ...W(0x4770)]); // usat r0, #7, r0
    a.core.r[0] = 0x1234;
    a.core.step();
    expect(a.core.r[0]).toBe(127);
    expect(a.core.lastDecode).toBe("usat");
    for (const [hw0, hw1] of [[0xee20, 0x0830], [0xff03, 0x0000], [0xfd79, 0x0830], [0xfbcf, 0xb5c0]] as const) {
      // mcr p8 (pool word) / vhadd.u8 (NEON) / ldc2l p8 (pool word) /
      // smlald (unimplemented FB occupant): all fail loud, none is
      // silently executed as a VFP/load-store/long-multiply op.
      const { core } = makeCore([...W32(hw0, hw1), ...W(0x4770)]);
      expect(() => core.step()).toThrow(UndefinedInstruction);
    }
  });

  it("reserved encodings fail loud: REV page op2, CPS bit3, empty PUSH/POP/LDM/STM lists", () => {
    for (const hw of [0xba80, 0xb668, 0xb400, 0xbc00, 0xc000, 0xc800]) {
      const { core } = makeCore([...W(hw), ...W(0x4770)]);
      expect(() => core.step()).toThrow(UndefinedInstruction);
    }
  });
});

describe("aes128 (harness-boundary substitute)", () => {
  it("matches the FIPS-197 vector", () => {
    const key = Uint8Array.from({ length: 16 }, (_, i) => i);
    const pt = Uint8Array.from([0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff]);
    expect(Buffer.from(aes128EncryptBlock(key, pt)).toString("hex")).toBe("69c4e0d86a7b0430d8cdb78070b4c55a");
  });
});

// ---- real-image tests (skip when the corpus is absent) ---------------------

const CORPUS = resolve(process.cwd(), "..", "firmware");
const PKG_865 = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW_865 = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const SEG_V150 = resolve(process.cwd(), "..", "mp-build", "cm4_865_v150.bin");
const haveCorpus = existsSync(RAW_865) && existsSync(PKG_865);
const PKG_605 = resolve(CORPUS, "V310.1.605.27_fota.bin");
const RAW_605 = resolve(CORPUS, "unpacked_V310.1.605.27_fota.bin.raw");
const haveCorpus605 = existsSync(RAW_605) && existsSync(PKG_605);
const PKG_705 = resolve(process.cwd(), "public", "firmware", "V310.1.705.59_fota.bin");
const RAW_705 = resolve(CORPUS, "unpacked_V310.1.705.59_fota.bin.raw");
const BUILT_705 = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const haveCorpus705 = existsSync(RAW_705) && existsSync(PKG_705);
const haveMapped705 = haveCorpus705 && existsSync(BUILT_705);

describe.skipIf(!haveCorpus)("real firmware (S865 stock CC)", () => {
  it("CRC-8 leaf verifies against the independent reference", () => {
    const raw = new Uint8Array(readFileSync(RAW_865));
    const r = benchCrc8(raw);
    expect(r.verified).toBe(true);
    expect(r.cycles).toBe(859);
  });

  it("NVDM checksum leaf reproduces the stored record checksum", () => {
    const raw = new Uint8Array(readFileSync(RAW_865));
    expect(benchNvdmCksum(raw).verified).toBe(true);
  });

  it("scatter_copy leaf copies byte-exactly", () => {
    const raw = new Uint8Array(readFileSync(RAW_865));
    expect(benchScatterCopy(raw).verified).toBe(true);
  });

  it("memchr (flash 0x081CB1A0) over the formatter's tables, incl. the word path (Task BP)", () => {
    // The vfprintf core classifies format bytes with memchr over the
    // character table at flash 0x0833883C ("#-0+ \0hlL\0efgEFG\0+-\0xX\0...").
    // Two decoder defects once broke it in-boot: a BL into memchr whose
    // hw0 matched the MOVT template never branched, and UADD8 (the
    // word-at-a-time scan's compare step) executed as QDSUB. These cases
    // pin both paths against the genuine function on the genuine table.
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    const T = 0x0833883c, MEMCHR = 0x081cb1a0;
    const cases: Array<[number, number, number]> = [
      [0x23, 5, T],       // '#' -> first table byte
      [0x58, 5, 0],       // 'X' is past the n=5 window -> NULL
      [0x20, 5, T + 4],   // ' ' -> table + 4
      [0x00, 5, 0],       // NUL at index 5 is outside n=5 -> NULL
      [0x00, 6, T + 5],   // ... and inside n=6 -> table + 5
      [0x67, 16, T + 12], // 'g', n=16 -> the word-at-a-time path (UADD8/SEL)
      [0xff, 5, 0],       // absent byte -> NULL
    ];
    for (const [ch, n, expectVal] of cases) {
      const r = m.core.callFunction(MEMCHR, [T, ch, n], { sp: 0x04030000, maxCycles: 100000 });
      expect(r.r0).toBe(expectVal);
    }
  });

  it("verified loader accepts the stock package and rejects a corrupted segment", () => {
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    expect(() => m.loadImage(pkg, raw)).not.toThrow();
    const bad = new Uint8Array(raw);
    bad[0xa8000 + 100] ^= 0xff; // flip a byte inside the CM4 segment
    const m2 = new Ab1571Machine();
    expect(() => m2.loadImage(pkg, bad)).toThrow(BootRejected);
  });

  it("boot reaches main() with no faults", () => {
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    const MAIN = 0x08261abc;
    let steps = 0;
    while (m.core.pc !== MAIN && steps < 5_000_000) {
      m.core.step();
      steps++;
      if (m.core.halted) break;
    }
    expect(m.core.pc).toBe(MAIN);
    expect(m.faultEvents.length).toBe(0);
  });

  it("boot passes the former peripheral wall and crosses BT-stack bring-up (AH4)", () => {
    // Task AH4: with the engine completion-status half of the
    // 0xA21E0000 contract modelled (peripherals.ts model 3 — the
    // credit check at flash 0x081D08B4 requires +0x0C to read exactly
    // 1 after the operation completes; no firmware write ever posts
    // it), the type-2 channel send (flash 0x081D10BC) SUCCEEDS on its
    // first attempt and the AH3 retry/assert wall is gone. The boot
    // continues through the CKSYS clock switch (model 4), the
    // subsystem block family's ready commit (model 5) and the
    // upload/control block's completion poll (model 6) — see
    // docs/fault-model.md. The engine busy register is still polled
    // by the firmware's waits (two genuine waits per send), just no
    // longer 61 times per send.
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    m.addBreak(0x08267e20, 4);
    while (!m.core.halted && m.core.cycles < 20_000_000) m.runCycles(5_000_000);
    expect(m.core.lockup).toBeFalsy();
    // Task AZ: the run halted inside this window — the fault
    // handler's RAM delay waited on the second GPT block's
    // counter (0xA2130418), unmodelled until AZ extended
    // model 1 to it; the delay completed and the handler
    // reached its "WFI park". RE-PINNED by Task BR: the park
    // was never a WFI — the halfword at 0x082676CE is ITTTE EQ
    // (0xBF03) inside the handler's crash-record function, and
    // the core's hint decode misread it as hint 3 (WFI). With
    // the decode fixed the handler completes its course and
    // the core stays in the exception context's poll loop
    // (flash 0x081CBC7C) until the budget ends, so the count
    // is the budget-bound total, not a halt point.
    // RE-PINNED by Task CH (was 11,204,134): the GPT counters
    // now run at their firmware-proven 32.768 kHz rate instead
    // of microseconds at the core clock, so the window's cycles
    // buy ~534K more delay-spin instructions before this point
    // and correspondingly fewer poll-loop iterations inside
    // the same 20M-cycle window; the qualitative pins below
    // (one fault, no assert, engine polling) are unchanged.
    // RE-PINNED by Task CW (was 10,670,200; the pristine tree
    // already drifted +60 to 10,670,260 — the CR/CS-flagged
    // AH4 drift, cause settled by Task DA: Task CM's model 9
    // A208 commit-poll spins in the bring-up window; the run
    // totals 10,670,200 at CL and 10,670,260 at CM): model 5b's +0x20
    // completion read is on this path — block 0 is armed
    // (kind 1) in the early bring-up and the diagnostic-
    // pattern +0x20 reads at cycles 7,585,969 / 7,597,307
    // now return the posted bit 16 instead of the old
    // STORE-ONLY 0, rerouting the bring-up; qualitative
    // pins unchanged.
    expect(m.core.instructions).toBe(9_332_535);
    expect(m.core.halted).toBeNull();
    const eng = m.mmioLog.get(0xa21e0038);
    expect(eng && eng.count).toBeGreaterThan(200);
    // No assert entry anywhere in the window: the AH3 channel-send
    // assert no longer occurs. Exactly one fault event: the
    // registry-search MemManage fault pinned in the next test.
    expect(m.breakCount(0x08267e20)).toBe(0);
    expect(m.faultEvents.length).toBe(1);
    expect(m.faultEvents[0].info).toContain("0x1c20b608");
  }, 180_000);

  it("furthest point (pinned, AH4): BT init crossed; registry search faults on the corpus-missing phys-0 resource table", () => {
    // The AH3 wall (channel-send assert at insn 1,236,537) is gone:
    // the send succeeds and BT-stack bring-up completes its
    // synchronous work. The sysram host-init task (0x04000120) now
    // runs in the ordinary scheduler course and arms log level 4
    // (insn 1,428,696) — no crash is needed to give it a slice.
    // The new furthest point is a corpus gap, not a model defect:
    // a bring-up routine builds a sorted index over a resource
    // table in flash phys [0, 0xFF0) (85 records of 0x30 bytes,
    // terminated by a "DUMMYEND" record, scanned by the function at
    // flash 0x081E5AD0) — a region below every mover destination
    // that no package in the corpus contains, so it reads back as
    // erased flash (all keys 0xFFFFFFFF). The binary search
    // (flash 0x081E5A68, key 3, from lr 0x081E5C03) over the
    // all-erased index loses its invariant, walks out of bounds,
    // and its probe load at 0x081E5A82 reads 0x1C20B608: a
    // MemManage fault. The handler's path gives the host-init task
    // its slice (it arms the gate), then delays in its RAM delay
    // loop. Task AZ resolved what that delay waits on: the second
    // GPT block's counter (0xA2130418) — the same unmodelled
    // counter that parked the mapped configuration's host-init
    // wait service. With model 1 extended to that block, the
    // delay completed and the handler proceeded to what every
    // task since recorded as its WFI park at flash 0x082676D0,
    // halting at instruction 1,439,079. RE-PINNED by Task BR:
    // that park was the core's hint-decode defect — the
    // halfword at 0x082676CE is ITTTE EQ (0xBF03) inside the
    // handler's crash-record function, misread as hint 3
    // (WFI); there is no WFI there. With the decode fixed the
    // handler completes its crash-record work and the core
    // remains in the MemManage context in a poll loop over a
    // firmware state table (flash 0x081CBC7C — it spins on
    // per-object status words nothing else updates once the
    // scheduler is dead) until the budget ends: the furthest
    // point is now budget-bound at 67,454,134 instructions,
    // pc 0x081CBC80 in that loop, ipsr 5. The qualitative pins
    // are unchanged: the same single MemManage fault on
    // 0x1C20B608, no assert, the level-4 arming landed.
    // Settling
    // evidence for the table itself was a dump of flash phys
    // [0, 0x14000) from a real AB1571AM device: it has since
    // been taken and the region rebuilt from source (Task AU);
    // the mapped configuration is pinned in bootregion.test.ts.
    // Task AU also resolved why the search runs at all here:
    // build_index DID fail cleanly (returned -5, built flag 0)
    // but left count=85 and a valid index pointer in the
    // descriptor at 0x04024694, and the consumer path that calls
    // search(3) does not gate on the built flag. Pinned so any
    // change is deliberate.
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    m.addBreak(0x08267e20, 4);
    while (!m.core.halted && m.core.cycles < 120_000_000) m.runCycles(5_000_000);
    expect(m.core.lockup).toBeFalsy();
    // RE-PINNED by Task CH (was 67,454,134, pc 0x081CBC80):
    // with the GPT counters at their proven 32.768 kHz rate
    // the pre-fault delays spin ~30.5x more polls per tick
    // (GPT block-0 reads over the run: 15,265 -> 464,337),
    // consuming more of the 120M-cycle budget before the
    // handler's poll loop, so fewer loop iterations fit and
    // the budget cuts the loop at a different phase. The
    // trajectory is otherwise identical: same single fault,
    // no assert, same event sequence and arguments (verified
    // by the Task CH trajectory probe).
    // RE-PINNED by Task CM (was 66,920,200): the A208 commit
    // busy bit (model 9) now posts for the modelled 10 µs, so
    // the commit helper's poll spins instead of exiting on a
    // stored 0; qualitative pins unchanged.
    // RE-CHARACTERISED by Task DA (was 66,920,260, pc
    // 0x081CBC86): under model 5b (Task CW) the handler's own
    // +0x20 completion poll completes, so the "poll loop" end
    // state above no longer exists — the MemManage handler
    // cycles its full body indefinitely (crash-record work,
    // sysram state-query cluster, RAM2-alias code, flash
    // service functions). Characterised over 620M cycles
    // (docs/fault-model.md, Task DA): the single fault is
    // unchanged, ipsr stays 5, halted stays null, and the
    // steady rate is 49,664,743–49,664,754 instructions per
    // 100M cycles. The total and pc below are the
    // deterministic phase of that cycle at the 120M-cycle
    // budget cut, and the continuation after them proves the
    // cycle is live rather than parked in the old waiter
    // loop (0x081CBC7C–0x081CBC8C).
    expect(m.core.instructions).toBe(58_767_918);
    expect(m.breakCount(0x08267e20)).toBe(0);
    expect(m.faultEvents.length).toBe(1);
    expect(m.faultEvents[0].info).toContain("0x1c20b608");
    expect(m.core.halted).toBeNull();
    expect(m.core.ipsr).toBe(5);
    expect(m.core.pc).toBe(0x14201e06);
    // The level-4 arming landed (host init ran): table byte = 4.
    expect(m.read(0x0428fcdc, 1).value).toBe(4);
    // Continuation (Task DA): sample pc over +10M cycles —
    // a live cycle visits at least 3 distinct pcs and is
    // never parked inside the old waiter poll loop.
    const phases = new Set<number>();
    for (let i = 0; i < 10; i++) {
      m.runCycles(1_000_000);
      phases.add(m.core.pc);
    }
    expect(phases.size).toBeGreaterThanOrEqual(3);
    expect([...phases].every((p) => p >= 0x081cbc74 && p <= 0x081cbc8c)).toBe(false);
    expect(m.faultEvents.length).toBe(1);
    expect(m.core.ipsr).toBe(5);
    expect(m.core.halted).toBeNull();
  }, 300_000);

  it("debug tooling: watchpoints record the scatter copy into the veneer segment", () => {
    // The machine's watchpoint tooling (Task AH2, permanent): watch the
    // RAM veneer segment [0x04024200, 0x04024380) for writes. The first
    // writers must be the pre-main scatter copy (store loop at
    // 0x081CA188); a small per-spec limit caps recording while the
    // count keeps accruing.
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    const spec = m.addWatch(0x04024200, 0x04024380, { reads: false, writes: true, limit: 8 });
    while (m.core.cycles < 4_000_000 && spec.count < 90) m.runCycles(100_000);
    expect(spec.count).toBeGreaterThanOrEqual(90);
    expect(m.watchHits.length).toBe(8);
    for (const h of m.watchHits) {
      expect(h.write).toBe(true);
      expect(h.addr).toBeGreaterThanOrEqual(0x04024200);
      expect(h.addr).toBeLessThan(0x04024380);
      expect(h.pc).toBe(0x081ca188);
    }
    m.clearWatches();
    expect(m.watchCount(0x04024200, 0x04024380)).toBe(0);
  }, 60_000);

  it("debug tooling: conditional breakpoints pin the AH4 ordering — search fault, init slice, gate arming", () => {
    // Task AH4: the ordering that replaces AH3's. The registry
    // search (flash 0x081E5A68) is entered at instruction 1,428,164
    // with key 3 (r0) from lr 0x081E5C03; its out-of-bounds probe
    // faults (see the pinned furthest-point test); the scheduler's
    // context-restore trampoline (sysram 0x04000240) runs at
    // 1,428,346 and the sysram host-init task (0x04000120, entered
    // from lr 0x040002B3) at 1,428,386; the log level-4 arming
    // (setter 0x081D0528 with r1 = 4, from lr 0x04000145) lands at
    // 1,428,696. No fatal assert occurs anywhere (count 0) — under
    // AH3 the arming landed only after the send assert, ~600
    // instructions too late; under AH4 the send succeeded long
    // before, and init runs because bring-up completed, not
    // because anything crashed.
    // RE-PINNED by Task CH: with the GPT counters at their
    // proven 32.768 kHz rate, bring-up's GPT-mediated delays
    // spin ~1.96M more instructions before the search, moving
    // all four indices by the same +1,964,385; the inter-event
    // deltas (+182 / +222 / +532 from the search) are
    // instruction-identical, because no GPT wait sits between
    // these four events — the shift is entirely upstream.
    // RE-PINNED by Task DA (arm only, 3,393,081 ->
    // 3,395,013): the +1,932 drift CR/CS flagged and CW
    // verified bit-identical with and without model 5b is
    // Task CM's model 9 (the A208 commit busy bit), bisected
    // to commit 0028d60 — the test passes at CH/CG/CL and
    // first fails at CM with exactly this value. The
    // host-init slice (entry -> arming) performs two A208
    // configuration commits whose helper polls 0xA2080074
    // bit 8; store-and-return read it 6 times and the slice
    // was 310 instructions, while model 9's posted busy bit
    // (10 µs) makes it 48 reads and a 2,242-instruction
    // slice: +42 poll iterations x 46 instructions = +1,932,
    // entirely inside the slice — the search, trampoline
    // and init indices above are unchanged. See
    // docs/fault-model.md, Task DA.
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    m.addBreak(0x08267e20, 4);
    m.addBreak(0x081e5a68, 4);
    m.addBreak(0x04000240, 4);
    m.addBreak(0x04000120, 4);
    m.addBreak(0x081d0528, 8, (c) => c.r[1] === 4);
    while (m.core.cycles < 10_000_000 && m.breakCount(0x081d0528) < 1) m.runCycles(100_000);
    const search = m.breakHits.find((h) => h.pc === 0x081e5a68);
    expect(search).toBeDefined();
    expect(search!.instructions).toBe(3_392_549);
    expect(search!.regs[0]).toBe(3);
    expect(search!.regs[14]).toBe(0x081e5c03);
    const tramp = m.breakHits.find((h) => h.pc === 0x04000240);
    expect(tramp).toBeDefined();
    expect(tramp!.instructions).toBe(3_392_731);
    const init = m.breakHits.find((h) => h.pc === 0x04000120);
    expect(init).toBeDefined();
    expect(init!.instructions).toBe(3_392_771);
    expect(init!.regs[14]).toBe(0x040002b3);
    const arm = m.breakHits.find((h) => h.pc === 0x081d0528);
    expect(arm).toBeDefined();
    expect(arm!.instructions).toBe(3_395_013); // Task DA re-pin (CM model 9 commit-poll spins inside the init slice), was 3,393,081
    expect(arm!.regs[14]).toBe(0x04000145);
    expect(m.breakCount(0x08267e20)).toBe(0);
  }, 60_000);
});

describe.skipIf(!haveCorpus605)("real firmware (S605 stock CC)", () => {
  it("flash placement: the CM4 segment lands at its mover destination, not at the S865 raw offset (Task BL)", () => {
    // The machine's flash model originally hardcoded the raw-image
    // base from the S865/S705 layout (CM4 segment at raw 0xA8000).
    // S605's DSP0 segment is 0xBE000 long, so its CM4 segment sits
    // at raw 0xBE000 — with the constant base, the entry fetch at
    // 0x081CA000 served DSP0-segment bytes and the boot slid
    // through them as Thumb for 473 instructions, stopping on the
    // halfword pair 0xFFE5/0xF03D at DSP0+0xA83B0 (an unallocated
    // ARMv7-M encoding the decoder correctly faulted on — the
    // bytes were never CM4 code). loadImage now derives the base
    // from the package's mover table (CM4 dst − CM4 raw offset).
    const pkg = new Uint8Array(readFileSync(PKG_605));
    const raw = new Uint8Array(readFileSync(RAW_605));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    // Reset_Handler's first instruction (LDR.W SP, [PC, #208]).
    expect(m.read(0x081ca000, 4).value).toBe(0xd0d0f8df);
    // CM4+0x3B0 — the address the pre-fix boot stopped at — is a
    // BEQ inside the float-compare runtime helper, byte-identical
    // to the S865 image's.
    expect(m.read(0x081ca3b0, 2).value).toBe(0xd005);
  });

  it("boot reaches main() with no faults", () => {
    const pkg = new Uint8Array(readFileSync(PKG_605));
    const raw = new Uint8Array(readFileSync(RAW_605));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    const MAIN = 0x0825fe90; // S605 census (Task BH)
    let steps = 0;
    while (m.core.pc !== MAIN && steps < 5_000_000) {
      m.core.step();
      steps++;
      if (m.core.halted) break;
    }
    expect(m.core.pc).toBe(MAIN);
    expect(m.faultEvents.length).toBe(0);
  });

  it("furthest point (pinned, Task BL): registry search faults over the erased boot region; MemManage handler cycles its full body — the S865 erased configuration's end state", () => {
    // With no boot region mapped (no S605 capture exists; the
    // registry page reads back erased), the boot crosses reset,
    // scatter, pre-main and BT-stack bring-up and reaches the
    // resource-registry code the S865 path reaches: build_index
    // over the all-0xFF table leaves count=85 and a valid index
    // pointer, and the ungated search(3) runs over the erased
    // index. Its probe load at 0x081E5ABA (the search function at
    // 0x081E5AA0, +0x1A — the same offset as S865's probe at
    // 0x081E5A82) reads 0x1C20B460: a MemManage fault. This was
    // pinned by Task BL as a WFI park at 0x08265AA8; RE-PINNED
    // by Task BR — the park was the core's hint-decode defect
    // (an EQ-firstcond IT halfword in the handler's crash path
    // misread as a WFI, the same defect as on S865). The
    // handler completes its course and the core remains in the
    // MemManage context in the same poll loop as S865's
    // (0x081CBC7C; the S605 image's copy is byte-identical)
    // until the budget ends. The fault pins are unchanged —
    // parity with the S865 path, which is where this task
    // stops; the mapped configuration awaits an S605
    // boot-region capture. (Task DA supersedes the poll-loop
    // sentence: under model 5b the handler cycles its full
    // body — see the re-characterisation at the pins below.)
    const pkg = new Uint8Array(readFileSync(PKG_605));
    const raw = new Uint8Array(readFileSync(RAW_605));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    while (!m.core.halted && m.core.cycles < 120_000_000) m.runCycles(5_000_000);
    expect(m.core.lockup).toBeFalsy();
    // RE-PINNED by Task CH (was 67,455,108 instructions /
    // 120,000,001 cycles): the GPT rate correction (32.768
    // kHz proven rate) spends more of the budget in pre-fault
    // delay spins and cuts the handler poll loop at a
    // different cycle phase; same fault, same end pc/ipsr —
    // parity with the S865 re-pin in the test above.
    // RE-CHARACTERISED by Task DA (was 66,921,324
    // instructions / 120,000,004 cycles, pc 0x081CBC7E): as
    // on S865, model 5b completes the handler's +0x20 poll
    // and the end state is the handler's full cyclic body,
    // not the poll loop — characterised over 620M cycles
    // (single fault unchanged, ipsr 5 throughout, steady
    // rate 49,664,744–49,664,751 instructions per 100M
    // cycles; docs/fault-model.md, Task DA). The total and
    // pc below are the deterministic phase at the budget
    // cut (pc happens to sit at the sysram state-query
    // entry, 0x040019F8); the continuation proves the
    // cycle is live.
    expect(m.core.instructions).toBe(58_769_816);
    expect(m.core.cycles).toBe(120_000_024);
    expect(m.faultEvents.length).toBe(1);
    expect(m.faultEvents[0].info).toContain("0x1c20b460");
    expect(m.faultEvents[0].pc).toBe(0x081e5aba);
    expect(m.core.halted).toBeNull();
    expect(m.core.ipsr).toBe(5);
    expect(m.core.pc).toBe(0x040019f8);
    const phases = new Set<number>();
    for (let i = 0; i < 10; i++) {
      m.runCycles(1_000_000);
      phases.add(m.core.pc);
    }
    expect(phases.size).toBeGreaterThanOrEqual(3);
    expect([...phases].every((p) => p >= 0x081cbc74 && p <= 0x081cbc8c)).toBe(false);
    expect(m.faultEvents.length).toBe(1);
    expect(m.core.ipsr).toBe(5);
    expect(m.core.halted).toBeNull();
  }, 300_000);
});

describe.skipIf(!haveCorpus705)("real firmware (S705 stock CC)", () => {
  it("boot reaches main() with no faults", () => {
    const pkg = new Uint8Array(readFileSync(PKG_705));
    const raw = new Uint8Array(readFileSync(RAW_705));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    const MAIN = 0x0825dd34; // S705 census (Task BW)
    let steps = 0;
    while (m.core.pc !== MAIN && steps < 5_000_000) {
      m.core.step();
      steps++;
      if (m.core.halted) break;
    }
    expect(m.core.pc).toBe(MAIN);
    expect(m.faultEvents.length).toBe(0);
  });

  it("furthest point, erased (pinned, Task CI): registry search faults over the erased boot region; MemManage handler cycles its full body — the siblings' end state", () => {
    // Task CI (the completeness audit's B-4 gap): this image had
    // never been booted in the emulator. The erased trajectory is
    // the siblings' shape exactly: build_index over the all-0xFF
    // table leaves the descriptor unbuilt, the ungated search(3)
    // (entry 0x081E5A60, derived: the faulting probe load sits at
    // +0x1A, the same offset as both siblings) walks out of
    // bounds and its probe at 0x081E5A7A reads 0x1C20B998 — a
    // MemManage fault — and the handler ends in the same status
    // poll loop (0x081CBC7C) until the budget ends. No new wall,
    // no divergence: parity with S865/S605 erased. (Task DA
    // supersedes the poll-loop sentence: under model 5b the
    // handler cycles its full body — see the
    // re-characterisation at the pins below.)
    const pkg = new Uint8Array(readFileSync(PKG_705));
    const raw = new Uint8Array(readFileSync(RAW_705));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    while (!m.core.halted && m.core.cycles < 120_000_000) m.runCycles(5_000_000);
    expect(m.core.lockup).toBeFalsy();
    // RE-CHARACTERISED by Task DA (was 66,919,392
    // instructions / 120,000,000 cycles, pc 0x081CBC8A): as
    // on the siblings, model 5b completes the handler's
    // +0x20 poll and the end state is the handler's full
    // cyclic body, not the poll loop — characterised over
    // 620M cycles (single fault unchanged, ipsr 5
    // throughout, steady rate 49,664,743–49,664,754
    // instructions per 100M cycles; docs/fault-model.md,
    // Task DA). The total and pc below are the
    // deterministic phase at the budget cut; the
    // continuation proves the cycle is live.
    expect(m.core.instructions).toBe(58_765_790);
    expect(m.core.cycles).toBe(120_000_021);
    expect(m.faultEvents.length).toBe(1);
    expect(m.faultEvents[0].info).toContain("0x1c20b998");
    expect(m.faultEvents[0].pc).toBe(0x081e5a7a);
    expect(m.core.halted).toBeNull();
    expect(m.core.ipsr).toBe(5);
    expect(m.core.pc).toBe(0x08266e38);
    const phases = new Set<number>();
    for (let i = 0; i < 10; i++) {
      m.runCycles(1_000_000);
      phases.add(m.core.pc);
    }
    expect(phases.size).toBeGreaterThanOrEqual(3);
    expect([...phases].every((p) => p >= 0x081cbc74 && p <= 0x081cbc8c)).toBe(false);
    expect(m.faultEvents.length).toBe(1);
    expect(m.core.ipsr).toBe(5);
    expect(m.core.halted).toBeNull();
  }, 300_000);
});

describe.skipIf(!haveMapped705)("real firmware (S705 stock CC, mapped boot region)", () => {
  it("furthest point, mapped (pinned, Task CI): index builds, host-init reached, the calibration assert's deliberate crash; handler cycles its full body in the UsageFault context", () => {
    // The mapped configuration uses the source-built boot region
    // from the S865 capture (decomp/build/bootregion): the
    // registry describes the flash layout all three AB1571AM
    // models share, and no S705 capture exists. Trajectory: the
    // index builds (built=1, count=11, six registered keys — the
    // S865 shape; the descriptor's index pointer is this image's
    // own sysram address 0x1420B9A0), search(3) is found, and
    // bring-up performs 584 registry searches in total before
    // the wall (the S865 mapped run performs 16 — a genuine
    // model difference in bring-up volume, all 584 before the
    // crash, none after). Host-init is entered once and arms
    // log level 4. The wall is the siblings' wall: the factory
    // calibration chain's line-501 assert on the blank security
    // registers — the single fault event is the handler's
    // deliberate store to 0xFFFFFFF1 (at 0x082640DA, entered at
    // instruction 17,240,040). One end-state difference from
    // S865's mapped run, recorded not smoothed over: where the
    // S865 handler parks on its WFI at 9.9M instructions, this
    // image's handler completes into the status poll loop
    // (0x081CBC7C) in the UsageFault context (ipsr 6) and the
    // run is budget-bound. Same wall, same fault signature;
    // the handler's tail differs between the images. (Task DA
    // supersedes the poll-loop sentence: under model 5b the
    // handler cycles its full body — see the
    // re-characterisation at the pins below.)
    const pkg = new Uint8Array(readFileSync(PKG_705));
    const raw = new Uint8Array(readFileSync(RAW_705));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.setBootRegion(new Uint8Array(readFileSync(BUILT_705)));
    m.boot();
    m.addBreak(0x081e5a60, 4096); // registry search entries
    m.addBreak(0x04000120, 4); // sysram host-init entry
    m.addBreak(0x082640da, 4); // the assert handler's deliberate crash store
    while (!m.core.halted && m.core.cycles < 120_000_000) m.runCycles(5_000_000);
    expect(m.core.lockup).toBeFalsy();
    // Index built over the mapped registry.
    expect(m.read(0x04024694, 4).value).toBe(1);
    expect(m.read(0x04024698, 4).value).toBe(11);
    expect(m.read(0x0402469c, 4).value).toBe(0x1420b9a0);
    expect(m.read(0x040246a4, 4).value).toBe(6);
    // search(3) ran 584 times; the first two are the
    // get_base/get_size pair (callers offset -8 from S865's,
    // the image shift).
    const searches = m.breakHits.filter((h) => h.pc === 0x081e5a60);
    expect(searches.length).toBe(584);
    expect(searches[0].instructions).toBe(3_374_937);
    expect(searches[0].regs[0]).toBe(3);
    expect(searches[0].regs[14]).toBe(0x081e5bfb);
    expect(searches[1].instructions).toBe(3_374_984);
    expect(searches[1].regs[14]).toBe(0x081e5c23);
    // Host-init entered once; log level armed to 4.
    expect(m.breakCount(0x04000120)).toBe(1);
    expect(m.read(0x0428fcdc, 1).value).toBe(4);
    // The single fault is the assert handler's deliberate crash.
    expect(m.faultEvents.length).toBe(1);
    expect(m.faultEvents[0].info).toContain("0xfffffff1");
    const crash = m.breakHits.filter((h) => h.pc === 0x082640da);
    expect(crash.length).toBe(1);
    // RE-PINNED by Task CM (was 17,240,040): model 9's A208
    // busy-bit posting makes each of the ~62 commit polls spin
    // for the modelled 10 µs instead of exiting on stored 0.
    expect(crash[0].instructions).toBe(17_294_982);
    // RE-CHARACTERISED by Task DA (was 63,813,143, pc
    // 0x081CBC80): under model 5b the UsageFault handler's
    // own +0x20 poll completes and the end state is its
    // full cyclic body, not the poll loop — characterised
    // over 620M cycles: the single deliberate fault is
    // unchanged, ipsr stays 6, and the trajectory is
    // exactly periodic at 100M-cycle sampling (pc
    // 0x040005B8 at every sample, 47,168,188 instructions
    // per 100M cycles; docs/fault-model.md, Task DA).
    // Every qualitative pin above (584 searches and their
    // first indices, host-init count, level byte,
    // descriptor, crash index 17,294,982) is unchanged
    // under model 5b — the +0x20 read pair is not on this
    // image's pre-crash path. The total and pc below are
    // the deterministic phase at the budget cut; the
    // continuation proves the cycle is live.
    expect(m.core.instructions).toBe(56_103_860);
    expect(m.core.halted).toBeNull();
    expect(m.core.ipsr).toBe(6);
    expect(m.core.pc).toBe(0x08266e34);
    const phases = new Set<number>();
    for (let i = 0; i < 10; i++) {
      m.runCycles(1_000_000);
      phases.add(m.core.pc);
    }
    expect(phases.size).toBeGreaterThanOrEqual(3);
    expect([...phases].every((p) => p >= 0x081cbc74 && p <= 0x081cbc8c)).toBe(false);
    expect(m.faultEvents.length).toBe(1);
    expect(m.core.ipsr).toBe(6);
    expect(m.core.halted).toBeNull();
  }, 300_000);
});

describe.skipIf(!haveCorpus || !existsSync(SEG_V150))("MagicPairing SIV (v1.5.0 image)", () => {
  it("AES-SIV encrypt of a 32-byte input matches the Python reference exactly", () => {
    const raw = new Uint8Array(readFileSync(RAW_865));
    const seg = new Uint8Array(readFileSync(SEG_V150));
    const flat = new Uint8Array(raw.length);
    flat.set(raw);
    flat.set(seg, 0xa8000);
    const r = benchSiv(flat);
    expect(r.verified).toBe(true);
    expect(r.cycles).toBe(10858);
  });
});

describe("integrated SoC: DSP endpoint contract", () => {
  it("mailbox round-trip: doorbell releases the DSP, service completes with both cycle stamps", () => {
    const soc = new Ab1571Soc();
    const m = soc.machine;
    // CM4 side posts a message: msg slots + doorbell, inside the DSP window.
    m.write(MB_MSG0, 4, 0x1234);
    m.write(MB_MSG1, 4, 0x5678);
    m.write(MB_DOORBELL_TO_DSP, 4, 1);
    soc.pumpDsp(1);
    expect(soc.dsp.released).toBe(true);
    expect(soc.dsp.events.length).toBe(1);
    const ev = soc.dsp.events[0];
    expect(ev.msg0).toBe(0x1234);
    // Service completes after the modelled latency in DSP cycles.
    soc.pumpDsp(4);
    expect(ev.dspCycleServiced).not.toBeNull();
    expect(m.read(MB_DOORBELL_TO_DSP, 4).value).toBe(0);
  });

  it("audio-frame deadline accounting: on-time vs overrun", () => {
    const soc = new Ab1571Soc();
    const m = soc.machine;
    const post = (deadlineCycles: number) => {
      m.write(MB_MSG0, 4, 0xa0 << 24); // MSG_AUDIO_FRAME in the top byte
      m.write(MB_MSG1, 4, deadlineCycles);
      m.write(MB_DOORBELL_TO_DSP, 4, 1);
      soc.pumpDsp(8);
    };
    post(100000); // generous deadline vs 200-cycle service latency
    expect(soc.dsp.framesOnTime).toBe(1);
    post(10); // impossible deadline: service latency alone exceeds it
    expect(soc.dsp.framesOverrun).toBe(1);
  });
});
