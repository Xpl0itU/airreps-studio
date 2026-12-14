import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "./machine";
import { Ab1571Soc } from "./soc";
import { parseNvdmArea, liveItem } from "./nvdmParse";
import { reconstructSecurityRegisters } from "./securityReconstruction";

/**
 * Task DG — close the last two named source classes in the
 * first-exception hunt (fault-model.md, Task DG addendum):
 *
 *  1. The §4.2 store-only status words Task DE named but did
 *     not bit-trace: A208 +0x94/+0x98 and A20A +0x414.
 *     Static bit-trace (app segment, capstone census — see
 *     the addendum for the full site list):
 *       - A20A +0x414: exactly one reader (flash 0x081DEC90);
 *         only bits [2:0] are consumed (`and #7`), merged
 *         into bits [7:5] of the A208 channel-0 config word
 *         +0x50 by the setter 0x081DEC34. A 3-bit strap field
 *         landing in a flash-controller config register.
 *       - A208 +0x94: a firmware-programmed halfword of the
 *         flash-controller block. Writers: the block init
 *         0x081DEBAC zeroes it; the thunk 0x081DE8FC stores
 *         driver values (1 from 0x081DD85C; (status<<8) &
 *         0xFF00 from 0x081DDDA8). Consumers of the value:
 *         bit 0 -> driver ctx mode byte bit 2 (0x081DDDA8);
 *         bit 15 -> inverted boolean query 0x081DD908;
 *         bits [15:8] -> byte query 0x081DD92C (gated by ctx
 *         bits 1/3). The register dump 0x081DEDF8 reads it
 *         log-only. Bits [7:1] have no consumer.
 *       - A208 +0x98: base of a 6-word table the block init
 *         zeroes and the engine 0x081DEAC0 read-modify-writes
 *         from its arguments; the only other reader is the
 *         log-only dump. Its contents steer no branch — the
 *         engine's control flow depends on its arguments.
 *     The model holds all three store-and-return (reset 0).
 *     The dynamic census below pins every access in the
 *     genuine trajectory: +0x94 is read by the getter at
 *     insn 3,511,111 — before the block init zeroes it at
 *     7,035,056 — so its reset value IS sampled; +0x414 is
 *     read exactly once (insn 8,275,816) into the +0x50
 *     config write at 8,275,841. The sweeps force each word
 *     to all-ones (DE's discipline: a harness read override,
 *     not a model change) over the full trajectory: +0x414
 *     leaves the trajectory bit-identical; +0x94 retimes the
 *     flash-driver config path (fault cycle -8,486,817) but
 *     the only fault remains the firmware's deliberate one,
 *     entered once, with host-init still only in its
 *     handler. Neither word can be the first exception's
 *     source.
 *
 *  2. DSP-side inputs invisible to the CM4 census: what the
 *     DSP touches in the integrated SoC (census bound
 *     1,020,918 DSP insns, ~2.2x the standalone r=8 stop),
 *     what it writes into CM4-visible state (nothing of its
 *     own — the only cross-core write is the SoC-modelled
 *     CCNI link-state advance), and its own MMIO touches
 *     (four, all DSP-private config space).
 */

const CORPUS = resolve(process.cwd(), "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");
const haveAll = existsSync(RAW) && existsSync(PKG) && existsSync(BUILT) && existsSync(AREA1_FILE) && existsSync(FULL_IMAGE);

const A208_50 = 0xa2080050;
const A208_94 = 0xa2080094;
const A208_98 = 0xa2080098;
const A20A_414 = 0xa20a0414;
const HOST_INIT = 0x04000120;
const FATAL = 0x08267e20;

function genuineRegs(): Uint8Array {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const recs = parseNvdmArea(area1);
  const items = new Map<string, Uint8Array>();
  for (const id of ["2000", "2016", "2017", "2018", "201C", "201D", "201E"]) items.set(id, liveItem(recs, "AB15", id)!);
  const regs = reconstructSecurityRegisters(items);
  regs[0x1a3] = 0;
  return regs;
}

function genuine(): Ab1571Machine {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  const m = new Ab1571Machine();
  m.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  m.setNvdmArea(area1);
  m.setNvdmArea0(full.slice(0x7f0000, 0x800000));
  m.setSecurityRegisters(genuineRegs());
  return m;
}

function genuineSoc(): Ab1571Soc {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  const soc = new Ab1571Soc();
  soc.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  soc.machine.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  soc.machine.setNvdmArea(area1);
  soc.machine.setNvdmArea0(full.slice(0x7f0000, 0x800000));
  soc.machine.setSecurityRegisters(genuineRegs());
  return soc;
}

/** Force reads of the given aligned words to all-ones (harness probe, DE-style).
 *  The original read runs first so watchpoints and the MMIO log still fire;
 *  only the returned value is replaced. */
function forceOnes(m: Ab1571Machine, words: number[]): void {
  const orig = m.read.bind(m);
  m.read = (addr: number, size: 1 | 2 | 4) => {
    const a = (addr & ~3) >>> 0;
    const r = orig(addr, size);
    if (size === 4 && words.includes(a)) return { value: 0xffffffff, wait: r.wait };
    return r;
  };
}

describe.skipIf(!haveAll)("Task DG — the un-bit-traced status words and the DSP-side inputs", () => {
  it("order census: first reads/writes of +0x94, +0x98, +0x414 over the full genuine trajectory", () => {
    const m = genuine();
    for (const a of [A208_94, A208_98, A20A_414, A208_50]) m.addWatch(a, a + 4, { reads: true, writes: true, limit: 100000 });
    m.addBreak(HOST_INIT, 100);
    m.addBreak(FATAL, 100);
    m.boot();
    const core = m.core;
    while (core.cycles < 1_150_000_000) m.runCycles(20_000_000);
    for (const a of [A208_94, A208_98, A20A_414, A208_50]) {
      const hits = m.watchHits.filter(h => ((h.addr & ~3) >>> 0) === a);
      const fr = hits.find(h => !h.write);
      const fw = hits.find(h => h.write);
      const pcs = [...new Set(hits.map(h => h.pc.toString(16)))];
      console.log(
        `${a.toString(16)}: ${hits.length} hits; first read ${fr ? `insn ${fr.instructions} pc ${fr.pc.toString(16)} val ${fr.value.toString(16)}` : "none"}; ` +
        `first write ${fw ? `insn ${fw.instructions} pc ${fw.pc.toString(16)} val ${fw.value.toString(16)}` : "none"}; pcs ${pcs.join(",")}`,
      );
    }
    console.log(`trajectory: insns ${core.instructions} faults ${JSON.stringify(m.faultEvents)} hostInit hits ${JSON.stringify(m.breakHits.filter(h => h.pc === HOST_INIT).map(h => h.instructions))} fatal hits ${JSON.stringify(m.breakHits.filter(h => h.pc === FATAL).map(h => h.instructions))}`);
    // Pinned census (Task DG): every access to the three words
    // in the genuine trajectory, in order.
    const hits94 = m.watchHits.filter(h => ((h.addr & ~3) >>> 0) === A208_94);
    expect(hits94.length).toBe(6);
    expect(hits94[0]).toMatchObject({ write: false, instructions: 3_511_111, value: 0 });
    expect(hits94.find(h => h.write)).toMatchObject({ instructions: 7_035_056, value: 0 });
    const hits98 = m.watchHits.filter(h => ((h.addr & ~3) >>> 0) === A208_98);
    expect(hits98.length).toBe(16);
    expect(hits98[0]).toMatchObject({ write: true, instructions: 7_035_050, value: 0 });
    expect(hits98.find(h => !h.write)).toMatchObject({ instructions: 7_316_609, value: 0 });
    const hits414 = m.watchHits.filter(h => ((h.addr & ~3) >>> 0) === A20A_414);
    expect(hits414.length).toBe(1);
    expect(hits414[0]).toMatchObject({ write: false, instructions: 8_275_816, value: 0 });
    const hits50 = m.watchHits.filter(h => ((h.addr & ~3) >>> 0) === A208_50);
    expect(hits50.find(h => h.write)).toMatchObject({ instructions: 8_275_841, value: 0xd3f10000 });
    expect(core.instructions).toBe(541_469_231);
    expect(m.faultEvents[0].cycle).toBe(1_075_968_801);
  }, 600_000);

  for (const [name, words, wantInsns, wantFaultCycle] of [
    // +0x414: the trajectory is bit-identical to baseline —
    // the strap lands in a config register nothing branches
    // on. +0x94: the flash-driver config path retimes (fault
    // cycle -8,486,817) but the end state is the same single
    // deliberate fatal; "both" is identical to +0x94 alone, so
    // +0x414 contributes nothing even in combination.
    ["A20A +0x414 all-ones", [A20A_414], 541_469_231, 1_075_968_801],
    ["A208 +0x94 all-ones", [A208_94], 541_634_001, 1_067_481_984],
    ["both all-ones", [A20A_414, A208_94], 541_634_001, 1_067_481_984],
  ] as [string, number[], number, number][]) {
    it(`sweep: ${name} — full trajectory to the deliberate fatal, no new fault class`, () => {
      const m = genuine();
      forceOnes(m, words);
      if (words.includes(A20A_414)) m.addWatch(A208_50, A208_50 + 4, { reads: false, writes: true, limit: 100000 });
      m.addBreak(HOST_INIT, 100);
      m.addBreak(FATAL, 100);
      m.boot();
      const core = m.core;
      while (core.cycles < 1_150_000_000) m.runCycles(20_000_000);
      console.log(`${name}: insns ${core.instructions} cycles ${core.cycles} faults ${JSON.stringify(m.faultEvents)} hostInit ${m.breakCount(HOST_INIT)} fatal ${m.breakCount(FATAL)}`);
      if (words.includes(A20A_414)) {
        const w50 = m.watchHits.filter(h => ((h.addr & ~3) >>> 0) === A208_50).map(h => h.value);
        console.log(`  +0x50 writes: ${w50.map(v => v.toString(16)).join(",")}`);
      }
      // CM4-only ground truth (Tasks CW/CY): exactly one fault
      // — the firmware's deliberate fatal — and host-init is
      // entered exactly once, inside that fatal's own handler
      // (its first hit must postdate the fatal's).
      expect(m.breakCount(FATAL)).toBe(1);
      expect(m.breakCount(HOST_INIT)).toBe(1);
      const fatalInsn = m.breakHits.find(h => h.pc === FATAL)!.instructions;
      const hostInitInsn = m.breakHits.find(h => h.pc === HOST_INIT)!.instructions;
      expect(hostInitInsn).toBeGreaterThan(fatalInsn);
      expect(m.faultEvents.length).toBe(1);
      expect(m.faultEvents[0].exc).toBe(6);
      expect(m.faultEvents[0].addr).toBe(0xfffffff1);
      expect(core.instructions).toBe(wantInsns);
      expect(m.faultEvents[0].cycle).toBe(wantFaultCycle);
    }, 900_000);
  }

  it("DSP census: touches, CM4-visible writes and zero-answered inputs before the r=8 stop", () => {
    const soc = genuineSoc();
    const m = soc.machine;
    soc.boot();
    const WINDOWS: [number, number][] = [
      [0x04000000, 0x04030000],
      [0x04200000, 0x042c0000],
      [0x14200000, 0x142c0000],
    ];
    const snap = (): Map<string, Uint8Array> => {
      const out = new Map<string, Uint8Array>();
      for (const [lo, hi] of WINDOWS) {
        const buf = new Uint8Array(hi - lo);
        for (let a = lo; a < hi; a += 4) {
          const v = m.read(a, 4).value >>> 0;
          buf[a - lo] = v & 0xff; buf[a - lo + 1] = (v >>> 8) & 0xff; buf[a - lo + 2] = (v >>> 16) & 0xff; buf[a - lo + 3] = (v >>> 24) & 0xff;
        }
        out.set(lo.toString(16), buf);
      }
      return out;
    };
    let prev = snap();
    const mmioSeen = new Set<number>([...m.mmioLog.keys()]);
    const dspMmio: string[] = [];
    const dspWrites: string[] = [];
    let haltedAt = -1;
    // Bound: the DSP's standalone r=8 stop is at 462,343 insns
    // (~315 quanta); census to 1,000,000 DSP insns or the first
    // halt/fault, whichever comes first (50-quanta chunks, at
    // most 20). An earlier unbounded version of this loop ran
    // the worker out of memory: in the SoC the DSP does not
    // stop at the standalone point (see the addendum).
    for (let q = 0; q < 20; q++) {
      soc.pumpDsp(50);
      const now = snap();
      for (const [lo] of WINDOWS.map(w => [w[0]] as [number])) {
        const key = lo.toString(16);
        const a = prev.get(key)!, b = now.get(key)!;
        for (let i = 0; i < a.length; i += 4) {
          if (a[i] !== b[i] || a[i + 1] !== b[i + 1] || a[i + 2] !== b[i + 2] || a[i + 3] !== b[i + 3]) {
            const val = (b[i] | (b[i + 1] << 8) | (b[i + 2] << 16) | (b[i + 3] << 24)) >>> 0;
            if (dspWrites.length < 200) dspWrites.push(`@${(lo + i).toString(16)}=${val.toString(16)} (dsp insns ${soc.dsp.status().instructions})`);
          }
        }
      }
      prev = now;
      for (const [k, e] of m.mmioLog) {
        if (!mmioSeen.has(k)) {
          mmioSeen.add(k);
          if (dspMmio.length < 200) dspMmio.push(`${e.write ? "W" : "R"} ${k.toString(16)} (dsp insns ${soc.dsp.status().instructions})`);
        }
      }
      const st = soc.dsp.status();
      if (st.halted || st.faultInfo) { haltedAt = st.instructions; break; }
      if (st.instructions >= 1_000_000) break;
    }
    console.log(`DSP-attributed machine-MMIO first touches during pump: ${dspMmio.length}`);
    for (const s of dspMmio.slice(0, 60)) console.log(`  ${s}`);
    const st = soc.dsp.status();
    console.log(`DSP status: insns ${st.instructions} pc ${st.pc.toString(16)} halted ${st.halted} fault ${JSON.stringify(st.faultInfo)} haltedAt ${haltedAt}`);
    console.log(`DSP-attributed RAM writes during pump: ${dspWrites.length}`);
    for (const w of dspWrites.slice(0, 60)) console.log(`  ${w}`);
    const xt = soc.dsp.xtensa!;
    console.log(`DSP mmioFirstTouch: ${xt.mmioFirstTouch.size} addrs`);
    for (const e of xt.mmioFirstTouch.values()) {
      console.log(`  ${e.write ? "W" : "R"} ${e.addr.toString(16)} count ${e.count} firstInsn ${e.firstInstruction}`);
    }
    expect(soc.dsp.released).toBe(true);
    // Pinned census (Task DG): over the DSP's first 1,020,918
    // instructions in the SoC (CM4 frozen after boot, so every
    // diff is DSP-attributable):
    //  - the ONLY write into a CM4-visible RAM window is the
    //    SoC-modelled CCNI link-state advance (0x0428FCE0 = 2,
    //    seen at both RAM2 aliases) — serviceCcniLinkState is
    //    SoC code, not DSP code; DSP code writes nothing into
    //    sysram/RAM2 in the window.
    //  - DSP-attributed machine-MMIO first touches are exactly
    //    four, all DSP-private config space: W 0xA2030C50,
    //    W 0xA2130200, W 0xA2130208, R 0xA2130218.
    //  - the Xtensa core records no direct MMIO first touches
    //    of its own in the window, and the DSP neither halts
    //    nor faults: the standalone r=8 stop (462,343 insns)
    //    is a property of the isolated harness path, not of
    //    the doorbell-driven SoC path censused here.
    const physWrites = [...new Set(dspWrites.map(s => s.split(" (")[0]))].sort();
    expect(physWrites).toEqual(["@1428fce0=2", "@428fce0=2"]);
    expect(dspMmio.map(s => s.split(" (")[0]).sort()).toEqual(["R a2130218", "W a2030c50", "W a2130200", "W a2130208"]);
    expect(xt.mmioFirstTouch.size).toBe(0);
    expect(st.instructions).toBe(1_020_918);
    expect(st.halted).toBeNull();
    expect(st.faultInfo).toBeNull();
  }, 600_000);
});
