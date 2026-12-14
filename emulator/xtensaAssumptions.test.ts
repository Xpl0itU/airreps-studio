/**
 * ASSUMPTION TRACK tests (Task DH) — for the labelled, default-off
 * assumption switch in emulator/xtensaAssumptions.ts. These tests
 * pin two things and nothing more:
 *
 *  (a) SWITCH-OFF PURITY: a default XtensaCore is the verified core —
 *      `assumptions === null`, the four evidence-walled encodings
 *      decode and fault exactly as the verified track pins elsewhere
 *      (emulator/xtensa.test.ts), and the boot still stops at the
 *      r=8 word at instruction 463,036.
 *  (b) ASSUMPTION-MODE PROGRESS: with the switch on, the assumed
 *      semantics execute (synthetic pins per item) and the real
 *      drives advance to the distances recorded here. Every number
 *      in this file is ASSUMPTION-TRACK data: it must never be cited
 *      as audit evidence or as support for a D-claim. See
 *      dsp-emu/docs/assumption-track.md.
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { XtensaCore, SR } from "./xtensa";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const SEG = resolve(CORPUS, "dsp0_s865_V310.1.865.10.CC.bin");
const haveSeg = existsSync(SEG);

function segCore(assumptions?: Parameters<typeof XtensaCore>[2]): { core: XtensaCore; bytes: Uint8Array } {
  const bytes = new Uint8Array(readFileSync(SEG));
  const core = new XtensaCore(416_000_000, undefined, assumptions);
  core.loadSegment(bytes);
  return { core, bytes };
}

// entry a1,32 (36 41 00) is prefixed to the synthetic functions;
// retw.n is 1D F0. Density word for (r, s, t): (r<<12)|(s<<8)|(t<<4)|0xD.
const ENTRY = [0x36, 0x41, 0x00];
const RETW_N = [0x1d, 0xf0];
function densWord(r: number, s: number, t: number): [number, number] {
  const w = (r << 12) | (s << 8) | (t << 4) | 0xd;
  return [w & 0xff, (w >> 8) & 0xff];
}
function movN(s: number, t: number): [number, number] {
  const w = (s << 8) | (t << 4) | 0xd;
  return [w & 0xff, (w >> 8) & 0xff];
}

describe("xtensa assumption track — switch-off purity", () => {
  it("default core has the track off and zero assumption executions", () => {
    const core = new XtensaCore();
    expect(core.assumptions).toBeNull();
    core.memory.loadBytes(0x1000, new Uint8Array([...ENTRY, ...densWord(2, 2, 2), ...RETW_N]));
    core.memory.loadBytes(0x2000, new Uint8Array([0x01, 0x80]));
    const res = core.runFunction(0x1000, [0x2000]);
    expect(res.status).toBe("returned"); // r=2 is verified l16si.n territory
    expect(core.assumptionExecCounts).toEqual({ densR8: 0, densR9: 0, maddnS: 0, divnS: 0, macTieLdinc: 0 });
  });

  it("r=8 word 0x824D still decodes dens? and faults with the switch off", () => {
    const core = new XtensaCore();
    core.memory.loadBytes(0x1000, new Uint8Array([...ENTRY, 0x4d, 0x82, ...RETW_N]));
    const ins = core.decodeAt(0x1003);
    expect(ins.mnemonic).toBe("dens?");
    const res = core.runFunction(0x1000, [0]);
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("unidentified density");
  });

  it("r=9 word 0x922D still decodes dens? and faults with the switch off", () => {
    const core = new XtensaCore();
    core.memory.loadBytes(0x1000, new Uint8Array([...ENTRY, 0x2d, 0x92, ...RETW_N]));
    expect(core.decodeAt(0x1003).mnemonic).toBe("dens?");
    const res = core.runFunction(0x1000, [0]);
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("unidentified density");
  });

  it("maddn.s word 0x6A7540 still decodes and faults with the switch off", () => {
    const core = new XtensaCore();
    core.memory.loadBytes(0x1000, new Uint8Array([...ENTRY, 0x40, 0x75, 0x6a, ...RETW_N]));
    expect(core.decodeAt(0x1003).mnemonic).toBe("maddn.s");
    const res = core.runFunction(0x1000, [0]);
    expect(res.status).toBe("fault");
    expect(res.faultInfo).toContain("maddn.s");
  });

  it("MAC word 0x601514 still decodes unknown and faults with the switch off", () => {
    const core = new XtensaCore();
    core.memory.loadBytes(0x1000, new Uint8Array([...ENTRY, 0x14, 0x15, 0x60, ...RETW_N]));
    expect(core.decodeAt(0x1003).mnemonic).toBe("unknown");
    const res = core.runFunction(0x1000, [0]);
    expect(res.status).toBe("fault");
  });
});

describe("xtensa assumption track — assumed semantics (synthetic)", () => {
  // f(a2) through density sub-opcode r (s=2 -> t=4), result moved to a2.
  function densFn(r: 8 | 9, kind: string): number {
    const core = new XtensaCore(416_000_000, undefined, { [r === 8 ? "densR8" : "densR9"]: kind } as never);
    core.memory.loadBytes(0x1000, new Uint8Array([...ENTRY, ...densWord(r, 2, 4), ...movN(4, 2), ...RETW_N]));
    return core.runFunction(0x1000, [0x00008001]).returnValue ?? -1;
  }

  it("dens r=8/r=9 execute the assumed extension of a_s into a_t", () => {
    // input a_s = 0x00008001 (bit 15 set)
    expect(densFn(8, "sext16")).toBe(0xffff8001);
    expect(densFn(8, "zext16")).toBe(0x00008001);
    expect(densFn(8, "clamps16")).toBe(32767);
    expect(densFn(8, "clampu16")).toBe(32769);
    expect(densFn(9, "sext16")).toBe(0xffff8001);
    expect(densFn(9, "zext16")).toBe(0x00008001);
  });

  it("dens decode is distinct in assumption mode and counts executions", () => {
    const core = new XtensaCore(416_000_000, undefined, true);
    core.memory.loadBytes(0x1000, new Uint8Array([...ENTRY, 0x4d, 0x82, ...movN(4, 2), ...RETW_N]));
    expect(core.decodeAt(0x1003).mnemonic).toBe("dens.r8");
    const res = core.runFunction(0x1000, [0x00008001]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0xffff8001); // default r=8 assumption: sext16
    expect(core.assumptionExecCounts.densR8).toBe(1);
  });

  // FP step ops via wfr/rfr: wfr fr,as word = (15<<20)|(10<<16)|(fr<<12)|(as<<8)|(5<<4);
  // rfr ar,fs word = (15<<20)|(10<<16)|(ar<<12)|(fs<<8)|(4<<4);
  // maddn.s fr,fs,ft word = (6<<20)|(10<<16)|(fr<<12)|(fs<<8)|(ft<<4).
  function w24(w: number): [number, number, number] {
    return [w & 0xff, (w >> 8) & 0xff, (w >> 16) & 0xff];
  }
  function maddnFn(formula: string): number {
    const core = new XtensaCore(416_000_000, undefined, { maddnS: formula } as never);
    const code = [
      ...ENTRY,
      ...w24((15 << 20) | (10 << 16) | (5 << 12) | (2 << 8) | (5 << 4)), // wfr f5, a2
      ...w24((15 << 20) | (10 << 16) | (4 << 12) | (3 << 8) | (5 << 4)), // wfr f4, a3
      ...w24((15 << 20) | (10 << 16) | (7 << 12) | (4 << 8) | (5 << 4)), // wfr f7, a4
      ...w24((6 << 20) | (10 << 16) | (7 << 12) | (5 << 8) | (4 << 4)), // maddn.s f7, f5, f4
      ...w24((15 << 20) | (10 << 16) | (2 << 12) | (7 << 8) | (4 << 4)), // rfr a2, f7
      ...RETW_N,
    ];
    core.memory.loadBytes(0x1000, new Uint8Array(code));
    // fr = 1.0, fs = 2.0, ft = 3.0 (bit patterns as integer args)
    const res = core.runFunction(0x1000, [0x40000000, 0x40400000, 0x3f800000]);
    expect(res.status).toBe("returned");
    expect(core.assumptionExecCounts.maddnS).toBe(1);
    return res.returnValue ?? -1;
  }

  it("maddn.s executes the assumed formula (all three candidates)", () => {
    expect(maddnFn("residual")).toBe(0xc0a00000); // 1.0 − 2.0·3.0 = −5.0
    expect(maddnFn("negsum")).toBe(0xc0e00000); // −(1.0 + 2.0·3.0) = −7.0
    expect(maddnFn("diff")).toBe(0x40a00000); // 2.0·3.0 − 1.0 = 5.0
  });

  it("MAC TIE word 0x601514 executes the assumed LDINC role", () => {
    const core = new XtensaCore(416_000_000, undefined, true);
    const buf = 0x2000;
    core.memory.loadBytes(buf, new Uint8Array([0x44, 0x33, 0x22, 0x11, 0x88, 0x77, 0x66, 0x55]));
    // entry; mov.n a5, a2 (pointer, pre-biased −4 as the kernel does);
    // 0x601514 (s=5, t=1); mov.n a2, a5; retw.n
    core.memory.loadBytes(0x1000, new Uint8Array([
      ...ENTRY, ...movN(2, 5), 0x14, 0x15, 0x60, ...movN(5, 2), ...RETW_N,
    ]));
    expect(core.decodeAt(0x1005).mnemonic).toBe("mactie.ldinc");
    const res = core.runFunction(0x1000, [buf - 4]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(buf); // pointer advanced by exactly 4
    expect(core.sr[SR.M0 + 1]).toBe(0x11223344); // M[t=1] loaded from [a_s + 4]
    expect(core.assumptionExecCounts.macTieLdinc).toBe(1);
  });
});

describe.skipIf(!haveSeg)("xtensa assumption track — real-image distances (ASSUMPTION-TRACK data)", () => {
  it("switch-off boot still stops at the r=8 word (463,036) with zero assumption executions", () => {
    const { core } = segCore();
    const res = core.boot(3_000_000);
    expect(res.status).toBe("fault");
    expect(res.instructions).toBe(463_036);
    expect(core.lastFault?.pc).toBe(0x0804a7d2);
    expect(core.assumptionExecCounts).toEqual({ densR8: 0, densR9: 0, maddnS: 0, divnS: 0, macTieLdinc: 0 });
  }, 120_000);

  it("assumption boot passes r=8 and stops at the trace-hook word (529,997), identical under every candidate", () => {
    const variants: [string, Parameters<typeof XtensaCore>[2]][] = [
      ["defaults", true],
      ["r8=zext16", { densR8: "zext16" }],
      ["r8=clamps16", { densR8: "clamps16" }],
      ["r8=clampu16", { densR8: "clampu16" }],
      ["r9=sext16", { densR9: "sext16" }],
      ["r9=clamps16", { densR9: "clamps16" }],
      ["both-saturate", { densR8: "clamps16", densR9: "clampu16" }],
    ];
    for (const [, v] of variants) {
      const { core } = segCore(v);
      const res = core.boot(3_000_000);
      // The boot passes the r=8 wall (2 executions) and advances
      // 66,961 instructions past the verified stop, ending at the
      // RTOS trace-hook word at RAM 0x046829E8 (word 0x0B74A0) —
      // a fifth unidentified encoding, NOT one of the four assumed
      // items; it stays fail-loud and the boot does NOT reach a
      // steady state on the assumption track either.
      expect(res.status).toBe("fault");
      expect(res.instructions).toBe(529_997);
      expect(res.cycles).toBe(727_848);
      expect(core.lastFault?.pc).toBe(0x046829e8);
      expect(core.assumptionExecCounts.densR8).toBe(2);
      expect(core.assumptionExecCounts.densR9).toBe(0); // r=9 never fires in the boot
      expect(core.windowOverflows).toBe(24);
      expect(core.windowUnderflows).toBe(23);
    }
  }, 300_000);

  it("the /100 helper (file 0x367BC) is where the r=8 candidates first diverge", () => {
    const out: Record<string, (number | null)[]> = {};
    for (const kind of ["sext16", "zext16"] as const) {
      const { core } = segCore({ densR8: kind });
      core.boot(3_000_000);
      out[kind] = [[100, -1], [250, 2], [-100, -1], [100, 1], [99, 0], [1000, 10]]
        .map((args) => core.callLive(0x0804a7bc, args, { maxInstructions: 1_000_000 }).returnValue);
    }
    // Identical except where the helper's r=8 result is consumed
    // with a negative second argument: sign-extension returns the
    // signed values (−2, −1), zero-extension returns 65535. This is
    // exactly the settling-observation shape Task BG named; the
    // assumption track exposes the divergence, it cannot settle it.
    expect(out.sext16).toEqual([0xfffffffe, 5, 1, 0, 0xffffffff, 100]);
    expect(out.zext16).toEqual([65535, 5, 1, 0, 65535, 100]);
  }, 300_000);

  it("PEQ handler body passes its r=9 word on a constructed frame", () => {
    const { core } = segCore(true);
    core.boot(3_000_000);
    const M = core.memory;
    expect(core.callLive(0x08065130, [], { maxInstructions: 2_000_000 }).returnValue).toBe(6);
    // Constructed descriptor (labelled as such; layout per
    // dsp-emu/docs/dsp-control-parameters.md §9.5), phase 0.
    const DESC = 0x04562000;
    for (let i = 0; i < 64; i += 4) M.write(DESC + i, 4, 0);
    M.write(DESC + 0, 4, 0x04573000);
    M.write(DESC + 4, 2, 0xe401);
    M.write(DESC + 6, 1, 3);
    M.write(DESC + 7, 1, 0);
    M.write(DESC + 12, 1, 1);
    M.write(DESC + 13, 1, 2);
    const ins0 = core.instructions;
    const r = core.callLive(0x08044068, [DESC], { maxInstructions: 5_000_000 });
    // The r=9 word at 0x08044073 (the handler body's first
    // instruction) executes under the assumption; the handler then
    // runs 241 instructions and stops on an unaligned load of
    // 0x80000001 — framework state the constructed frame does not
    // supply (a harness-state gap past the r=9 gate, not an
    // instruction wall).
    expect(core.assumptionExecCounts.densR9).toBe(1);
    expect(r.status).toBe("fault");
    expect(r.instructions - ins0).toBe(241);
    expect(r.faultInfo).toContain("0x80000001");
  }, 120_000);

  it("process entry passes the MAC word and stops at the sibling word 0xFE860F", () => {
    const { core } = segCore(true);
    core.boot(3_000_000);
    const M = core.memory;
    expect(core.callLive(0x08065130, [], { maxInstructions: 2_000_000 }).returnValue).toBe(6);
    // Same labelled constructed ctx as the verified 228-instruction pin.
    const CTX = 0x04562000;
    for (let i = 0; i < 256; i += 4) M.write(CTX + i, 4, 0);
    M.write(CTX + 76, 4, 0x04570000);
    M.write(CTX + 80, 4, 0x04571000);
    M.write(CTX + 84, 4, 0x04572000);
    M.write(CTX + 126, 2, 0);
    const insP = core.instructions;
    const rp = core.callLive(0x08067608, [CTX], { maxInstructions: 5_000_000 });
    // The MAC word executes once under the assumption; two
    // instructions later the kernel reaches the sibling word
    // 0xFE860F at 0x08067650 — the word Task AV recorded as not
    // understood (its effect on the body's store addressing is
    // unpinned). It is NOT one of the four assumed items and stays
    // fail-loud: no real audio frame runs on the assumption track
    // until it is dealt with, and none is claimed.
    expect(core.assumptionExecCounts.macTieLdinc).toBe(1);
    expect(rp.status).toBe("fault");
    expect(rp.instructions - insP).toBe(230);
    expect(core.lastFault?.pc).toBe(0x08067650);
    expect(M.read(0x08067650, 4) & 0xffffff).toBe(0xfe860f);
  }, 120_000);

  it("stream_init passes maddn.s and runs 278,600 instructions into the loaded module", () => {
    const { core, bytes } = segCore(true);
    void bytes;
    core.boot(3_000_000);
    const M = core.memory;
    expect(core.callLive(0x08065130, [], { maxInstructions: 2_000_000 }).returnValue).toBe(6);
    expect(core.callLive(0x0803fd50, [], { maxInstructions: 20_000_000 }).returnValue).toBe(0);
    expect(core.callLive(0x08059574, [], { maxInstructions: 20_000_000 }).status).toBe("returned");
    const snap = {
      ar: new Uint32Array(core.arPhys), fr: new Uint32Array(core.fr), br: new Uint8Array(core.br),
      sr: new Uint32Array(core.sr), ur: new Uint32Array(core.ur), pc: core.pc,
      loopArmed: core.loopArmed, loopFallNext: core.loopFallNext,
    };
    const STATE = 0x0456dc80;
    const rl = core.callLive(0x08067ae0, [], { maxInstructions: 100_000_000 });
    expect(rl.status).toBe("fault");
    expect(core.lastFault?.pc).toBe(0x046829e8); // library_load still waits at the trace-hook word
    const H = M.read(STATE + 8, 4);
    const QB = 0x04545f60;
    for (let i = 0; i < 3; i++) {
      const b = QB + i * 0x20;
      const src = M.read(b, 4), dst = M.read(b + 4, 4), len = M.read(b + 8, 4) & 0xffffff;
      for (let o = 0; o < len; o += 4) M.write(dst + o, 4, M.read(src + o, 4));
    }
    for (let i = 0; i < 3; i++) core.callLive(0x0427c190, [0x04545f40], { maxInstructions: 20_000_000 });
    expect(M.read(H + 0x64, 4)).toBe(7);
    core.arPhys.set(snap.ar); core.fr.set(snap.fr); core.br.set(snap.br);
    core.sr.set(snap.sr); core.ur.set(snap.ur); core.pc = snap.pc;
    core.loopArmed = snap.loopArmed; core.loopFallNext = snap.loopFallNext;
    const insS = core.instructions;
    const rs = core.callLive(0x08067368, [], { maxInstructions: 20_000_000 });
    // Verified stop: 78,586 instructions at maddn.s (0x0805D946).
    // Assumption track: maddn.s executes once (its result is dead
    // at this site, so the formula choice cannot matter here) and
    // stream_init runs 278,600 instructions — through the getter,
    // deep into the loaded vivid module — stopping at an `ill`
    // decode at RAM 0x04698E1B inside module IRAM. stream_init
    // does NOT complete on the assumption track; the next wall is
    // module-internal, not one of the four assumed items.
    expect(core.assumptionExecCounts.maddnS).toBe(1);
    expect(rs.status).toBe("fault");
    expect(rs.instructions - insS).toBe(278_600);
    expect(core.lastFault?.pc).toBe(0x04698e1b);
    expect(core.lastFault?.mnemonic).toBe("ill");
    expect(M.read(0x0456c9dc, 4)).toBe(0x04563020); // work-buffer guard installed
  }, 300_000);
});
