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

  it("boot passes the former peripheral wall: 70M cycles fault-free, engine block in use", () => {
    // Task AH: the boot used to die at ~60.5M cycles / 26.2M instructions
    // (strlen(NULL) after the B.W misdecode, walking to unmapped
    // 0x00800000). With the decode fixes and the functional peripheral
    // models (peripherals.ts) it runs the full budget fault-free, well
    // into RTOS operation, with the 0xA21E0000 engine block in periodic
    // use (its +0x38 busy register polled by the firmware's wait).
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    while (!m.core.halted && m.core.cycles < 70_000_000) m.runCycles(1_000_000);
    expect(m.faultEvents.length).toBe(0);
    expect(m.core.lockup).toBeFalsy();
    expect(m.core.instructions).toBeGreaterThan(30_000_000);
    const eng = m.mmioLog.get(0xa21e0038);
    expect(eng && eng.count).toBeGreaterThan(10_000);
  }, 180_000);

  it("furthest point (pinned): boot halts at ~104.7M cycles on a BX through an overwritten veneer", () => {
    // Task AH wall 3, pinned so any change is deliberate: at instruction
    // 50,725,665 (~503 ms modelled) the boot dies on a BX to 0xEBDF6864
    // through the RAM veneer at 0x04024260. Task AH2 resolved the
    // provenance (docs/fault-model.md): the "record" over the veneer is
    // the PUSH {r4,r5,r6,lr} of the RAM send function at 0x04003880,
    // executing on a main stack driven ~0xBC38 bytes down by an
    // unbounded recursion of the firmware's fatal-assert handler
    // (0x08267E20, entered exactly 343 times, +140 bytes per level)
    // after an assert from the RAM2 BT host-interface module at
    // ~1.075M instructions. The assert handler count is pinned here so
    // the whole causal chain is regression-locked, not just the crash.
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    m.addBreak(0x08267e20, 400);
    while (!m.core.halted && m.core.cycles < 120_000_000) m.runCycles(1_000_000);
    expect(m.core.faultInfo).toContain("0xebdf6864");
    expect(m.core.instructions).toBe(50_725_665);
    expect(m.breakCount(0x08267e20)).toBe(343);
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

  it("debug tooling: conditional breakpoints pin the first fatal-assert entry (AH2 provenance)", () => {
    // Task AH2: the first entry into the fatal-assert handler
    // 0x08267E20 comes from the RAM2 BT host-interface module
    // (lr = 0x14205A1D) with line argument 1098 (r2), at instruction
    // 1,075,079. A predicate breakpoint on the RAM send entry
    // 0x04003880 (fire only once the stack has descended below
    // 0x0402FF00, i.e. inside the handler's nesting) must also hit.
    const pkg = new Uint8Array(readFileSync(PKG_865));
    const raw = new Uint8Array(readFileSync(RAW_865));
    const m = new Ab1571Machine();
    m.loadImage(pkg, raw);
    m.boot();
    m.addBreak(0x08267e20, 4);
    m.addBreak(0x04003880, 4, (c) => c.sp < 0x0402ff00);
    while (m.core.cycles < 10_000_000 && m.breakCount(0x08267e20) < 2) m.runCycles(100_000);
    const first = m.breakHits.find((h) => h.pc === 0x08267e20);
    expect(first).toBeDefined();
    expect(first!.instructions).toBe(1_075_079);
    expect(first!.regs[14]).toBe(0x14205a1d);
    expect(first!.regs[2]).toBe(1098);
    const low = m.breakHits.find((h) => h.pc === 0x04003880);
    expect(low).toBeDefined();
    expect(low!.regs[13]).toBeLessThan(0x0402ff00);
    expect(m.breakCount(0x08267e20)).toBeGreaterThanOrEqual(2);
  }, 60_000);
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
