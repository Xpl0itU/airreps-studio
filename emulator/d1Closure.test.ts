/**
 * Task DB — D1's two remaining items closed without new
 * hardware evidence (the maintainer ruled he will not obtain
 * either from real hardware):
 *
 * WS2 — the 0x1A3 byte is PROVABLY INERT in the D1
 * configuration. Static census (fault-model.md, Task DB
 * addendum): the byte's high nibble is stored to RAM
 * 0x1420994E, which no instruction in any image (CM4 app,
 * sysram load image, boot region, DSP0) ever reads; the low
 * nibble is stored to the state byte 0x14209954, whose only
 * reader besides its writer is reader 16 (0x081D5808),
 * where it gates one parameter apply (0x102) — an apply
 * reader 16 reaches only after the security record at
 * offset 0x11D reads back valid, and 0x11D is blank in the
 * evidence-backed register image, so the gate is never
 * exercised. The sweep below pins the dynamic half: for
 * eight values spanning every behaviour class the consumer
 * analysis identifies, the full machine state at
 * instruction 25,000,000 differs from the 0x00 run in
 * EXACTLY the two field cells and nothing else (sysram,
 * both RAM windows and both NVDM areas hashed/diffed), the
 * security-register read sequence is identical, and a
 * representative of the opposite extreme (0xF2) reproduces
 * the 0x00 run's entire 503,927,597-instruction trajectory
 * to the fatal bit-for-bit.
 *
 * WS1(b) — the DUMMYEND MemManage fault is an artefact of
 * the emulator's former corpus gap, not a real-boot event.
 * The registry search (0x081E5A68) is entered from the same
 * caller (init routine 0x08261B58 via the wrapper at
 * 0x081E5BF8, key 3) in both configurations. With the boot
 * region absent (the AH4 configuration) build_index counts
 * 85 erased slots and the search's probes read
 * {42, 20, 9, 4, 1, 0} — all 0xFFFFFFFF — before the
 * unsigned hi collapses to −1, mid explodes to 0x7FFFFFFF
 * and the probe address wraps to index-base − 8 =
 * 0x1C20B608: the MemManage fault that ran host-init on
 * that trajectory. With the genuine table (11 records,
 * keys {0, 8, 1, 3, 4, 6, 7, 15, 9, 10, 16}) the same
 * search probes idx 5 (key 7) then idx 2 (key 3 — found).
 * On any intact table the collapse is unreachable for any
 * sought key: the sorted minimum key is 0, so the probe at
 * mid 0 can never take the hi = mid − 1 branch. The fault
 * branch requires the boot region to read back erased —
 * an unprogrammed part, or an emulator without the region.
 *
 * WS1(a) — the integrated SoC run. When DB ran, soc.boot()
 * posted a CCNI channel-8 "DSP-up" message; the genuine
 * boot's first exception was that message's IRQ 19 (ISR
 * 0x081D0074 entered at instruction 3,488,847, ipsr 35),
 * and the firmware's channel-8 callback (0x081D014C) is a
 * fatal stub — it sets the flag byte at 0x14209798 and
 * tail-calls the fatal funnel (line 82) — so the modelled
 * post funnelled the boot at instruction 3,488,943 and
 * host-init ran inside that funnel's handler, the same
 * prologue-driven pattern as every other trajectory. A
 * channel-8 message is fatal-by-design in this firmware:
 * the real DSP never sends one. Task DD removed the post
 * from soc.boot(); the first WS1(a) test below now applies
 * the post by hand to keep the firmware's verdict pinned,
 * and the second runs soc.boot() exactly as shipped. With
 * the ROM release but WITHOUT the post, the DSP's presence changes the CM4
 * trajectory through the CCNI completion path alone: the
 * funnel's sends complete (105,543 against the CM4-only
 * plateau of 105,532), the link-state word advances
 * 1 → 2, the second completion wait and the health-check
 * fatal never happen, and the boot idles in its periodic
 * service loop for 620M instructions with no fault, no
 * funnel, no prologue entry and no host-init. The DSP core
 * itself stops at instruction 462,343 on an unidentified
 * density encoding at 0x0804A7D2 (a new instance of the
 * I-1 evidence wall; the standalone boot stops at the r=8
 * word ~693 instructions later).
 */
import { describe, expect, it } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "./machine";
import { Ab1571Soc } from "./soc";
import { parseNvdmArea, liveItem } from "./nvdmParse";
import { reconstructSecurityRegisters } from "./securityReconstruction";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");
const haveAll = existsSync(RAW) && existsSync(PKG) && existsSync(BUILT) && existsSync(AREA1_FILE) && existsSync(FULL_IMAGE);

const FIELD_HI = 0x1420994e;
const FIELD_LO = 0x14209954;
const SEND = 0x081d10bc;
const SEARCH = 0x081e5a68;
const DESC = 0x04024694;
const HOST_INIT = 0x04000120;
const FATAL2 = 0x08267e20;
const WAITER = 0x081cbc74;
const TABLE = 0x0428fcdc;

function genuineRegs(v: number): Uint8Array {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const recs = parseNvdmArea(area1);
  const items = new Map<string, Uint8Array>();
  for (const id of ["2000", "2016", "2017", "2018", "201C", "201D", "201E"]) items.set(id, liveItem(recs, "AB15", id)!);
  const regs = reconstructSecurityRegisters(items);
  regs[0x1a3] = v;
  return regs;
}

function genuineMachine(v: number): Ab1571Machine {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  const m = new Ab1571Machine();
  m.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  m.setNvdmArea(area1);
  m.setNvdmArea0(full.slice(0x7f0000, 0x800000));
  m.setSecurityRegisters(genuineRegs(v));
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
  soc.machine.setSecurityRegisters(genuineRegs(0x00));
  return soc;
}

const WINDOWS: [number, number][] = [
  [0x04000000, 0x04030000],
  [0x04200000, 0x042c0000],
  [0x14200000, 0x142c0000],
  [0x08408000, 0x08428000],
  [0x087f0000, 0x08800000],
];

function snapshot(m: Ab1571Machine): Map<string, Uint8Array> {
  const out = new Map<string, Uint8Array>();
  for (const [lo, hi] of WINDOWS) {
    const b = new Uint8Array(hi - lo);
    for (let a = lo; a < hi; a += 4) {
      const val = m.read(a, 4).value >>> 0;
      b[a - lo] = val & 0xff; b[a - lo + 1] = (val >>> 8) & 0xff; b[a - lo + 2] = (val >>> 16) & 0xff; b[a - lo + 3] = (val >>> 24) & 0xff;
    }
    out.set(lo.toString(16), b);
  }
  return out;
}

function diffAddrs(a: Uint8Array, b: Uint8Array, base: number): number[] {
  const out: number[] = [];
  for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) out.push(base + i);
  return out;
}

describe.skipIf(!haveAll)("Task DB — D1 closure without new hardware evidence", () => {
  it("WS2: the 0x1A3 sweep — only the two field cells differ, ever", () => {
    const values = [0x00, 0x01, 0x02, 0x10, 0x21, 0xf1, 0xf2, 0xfe];
    let baseSnaps: Map<string, Uint8Array> | null = null;
    for (const v of values) {
      const m = genuineMachine(v);
      const regReads: { reg: number; off: number; insn: number }[] = [];
      const dev = m.peripherals.flashDevice!;
      const orig = dev.readSecurityRegister!.bind(dev);
      m.peripherals.flashDevice = {
        ...dev,
        readSecurityRegister: (reg: number, off: number) => {
          regReads.push({ reg, off, insn: m.core.instructions });
          return orig(reg, off);
        },
      };
      m.boot();
      while (m.core.instructions < 25_000_000 && m.faultEvents.length === 0) m.runCycles(1_000_000);
      expect(m.read(FIELD_HI, 1).value).toBe(v >> 4);
      expect(m.read(FIELD_LO, 1).value).toBe(v & 0xf);
      expect(regReads.length).toBe(289);
      expect(regReads.filter((r) => r.reg * 0x100 + r.off === 0x1a3).map((r) => r.insn)).toEqual([16_057_675, 17_446_374]);
      const snaps = snapshot(m);
      if (baseSnaps === null) { baseSnaps = snaps; continue; }
      for (const [k, b] of snaps) {
        const diffs = diffAddrs(baseSnaps.get(k)!, b, parseInt(k, 16));
        const allowed = diffs.filter((a) => a !== FIELD_HI && a !== FIELD_LO && a !== (FIELD_HI - 0x10000000) && a !== (FIELD_LO - 0x10000000));
        expect(allowed, `v=${v.toString(16)} window ${k}`).toEqual([]);
      }
    }
  }, 600_000);

  it("WS2: 0xF2 reproduces the 0x00 trajectory to the fatal bit-for-bit", () => {
    const m = genuineMachine(0xf2);
    m.addBreak(SEND, 300_000);
    m.boot();
    while (!m.core.halted && m.core.cycles < 1_150_000_000 && m.faultEvents.length === 0) m.runCycles(10_000_000);
    expect(m.breakCount(SEND)).toBe(105_532);
    expect(m.core.instructions).toBe(503_927_597);
    expect(m.faultEvents).toEqual([expect.objectContaining({ exc: 6, addr: 0xfffffff1, cycle: 1_075_968_801 })]);
    expect([0, 4, 8, 12].map((o) => m.read(0x14240558 + o, 4).value >>> 0)).toEqual([2, 0x0600db16, 0x0600dad5, 0x40c]);
    expect(m.read(FIELD_HI, 1).value).toBe(0xf);
    expect(m.read(FIELD_LO, 1).value).toBe(0x2);
  }, 900_000);

  it("WS1(b): the registry search — genuine table found, erased table diverges", () => {
    // Genuine: descriptor count 11; first search probes idx 5 (key 7), idx 2 (key 3, found).
    const g = genuineMachine(0x00);
    g.boot();
    while (g.core.instructions < 1_200_000) g.runCycles(100_000);
    expect(g.read(DESC + 4, 4).value).toBe(11);
    const gbase = g.read(DESC + 8, 4).value >>> 0;
    g.addWatch(gbase, gbase + 0x800, { reads: true, writes: false, limit: 64 });
    g.addWatch(0x1c20b610, 0x1c20b610 + 0x800, { reads: true, writes: false, limit: 64 });
    while (g.core.instructions < 4_000_000 && g.faultEvents.length === 0) g.runCycles(500_000);
    const probes = g.watchHits.filter((w) => w.pc === SEARCH + 0x1a || (w.pc >>> 0) === 0x081e5a86);
    expect(probes.slice(0, 2).map((w) => ({ idx: ((w.addr & 0xffffff) - (gbase & 0xffffff)) / 8, val: w.value }))).toEqual([
      { idx: 5, val: 7 },
      { idx: 2, val: 3 },
    ]);
    expect(g.faultEvents).toEqual([]);

    // Erased (no boot region — the AH4 configuration): count 85, probes all
    // 0xFFFFFFFF at idx {42, 20, 9, 4, 1, 0}, then the wrap fault.
    const e = new Ab1571Machine();
    e.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
    e.addBreak(HOST_INIT, 8);
    e.boot();
    while (e.core.instructions < 1_200_000) e.runCycles(100_000);
    expect(e.read(DESC + 4, 4).value).toBe(85);
    const ebase = e.read(DESC + 8, 4).value >>> 0;
    e.addWatch(ebase, ebase + 0x800, { reads: true, writes: false, limit: 64 });
    e.addWatch(0x1c20b610, 0x1c20b610 + 0x800, { reads: true, writes: false, limit: 64 });
    while (!e.core.halted && e.core.cycles < 30_000_000 && e.breakCount(HOST_INIT) === 0) e.runCycles(1_000_000);
    const eprobes = e.watchHits.filter((w) => (w.pc >>> 0) === 0x081e5a82);
    expect(eprobes.map((w) => ((w.addr & 0xffffff) - (ebase & 0xffffff)) / 8)).toEqual([42, 20, 9, 4, 1, 0]);
    expect(eprobes.every((w) => w.value === 0xffffffff)).toBe(true);
    expect(e.faultEvents).toEqual([expect.objectContaining({ exc: 5, addr: 0x1c20b608, pc: SEARCH + 0x1a })]);
    const hi = e.breakHits.filter((h) => h.pc === HOST_INIT);
    expect(hi.length).toBe(1);
    expect(hi[0].ipsr).toBe(5);
  }, 600_000);

  it("WS1(a): a channel-8 message funnels the integrated boot (fatal-by-design)", () => {
    const soc = genuineSoc();
    const m = soc.machine;
    const ISR = 0x081d0074;
    const STUB = 0x081d014c;
    for (const a of [ISR, STUB, FATAL2, HOST_INIT]) m.addBreak(a, 32);
    soc.boot();
    // soc.boot() no longer posts channel 8 (Task DD: the post
    // was the model's invention). This test posts the message
    // itself — a held pend, indistinguishable to the firmware
    // from DB's in-boot post — to pin the firmware's verdict
    // on a channel-8 arrival: the fatal stub, exactly as DB
    // measured it when the model still posted at boot.
    m.peripherals.ccniPostFromDsp(8, 0, 0);
    for (let i = 0; i < 40 && m.faultEvents.length === 0 && !m.core.halted; i++) soc.run(10_000_000);
    const isr = m.breakHits.filter((h) => h.pc === ISR);
    expect(isr.map((h) => ({ insn: h.instructions, ipsr: h.ipsr }))).toEqual([{ insn: 3_488_847, ipsr: 35 }]);
    const stub = m.breakHits.filter((h) => h.pc === STUB);
    expect(stub.map((h) => h.instructions)).toEqual([3_488_936]);
    const fatal = m.breakHits.filter((h) => h.pc === FATAL2);
    expect(fatal.map((h) => ({ insn: h.instructions, args: [h.regs[0], h.regs[1], h.regs[2]] }))).toEqual([
      { insn: 3_488_943, args: [0x06003314, 0x060032dc, 0x52] },
    ]);
    expect(m.read(0x14209798, 1).value).toBe(1);
    const hi = m.breakHits.filter((h) => h.pc === HOST_INIT);
    expect(hi.map((h) => ({ insn: h.instructions, ipsr: h.ipsr }))).toEqual([{ insn: 3_491_248, ipsr: 6 }]);
    const dsp = soc.dsp.status();
    expect(dsp.instructions).toBe(462_343);
    expect(dsp.faultInfo).toContain("density");
  }, 600_000);

  it("WS1(a): soc.boot() as shipped (no post), the co-run completes the link and idles — no fatal, no host-init", () => {
    const soc = genuineSoc();
    const m = soc.machine;
    for (const a of [FATAL2, WAITER, HOST_INIT]) m.addBreak(a, 32);
    m.addBreak(SEND, 400_000);
    // Task DD: soc.boot() itself is now the honest
    // configuration DB replicated by hand here (ROM release,
    // no channel-8 post) — no manual minus-post replication.
    soc.boot();
    for (let chunk = 0; chunk < 26; chunk++) soc.run(50_000_000);
    expect(m.faultEvents).toEqual([]);
    expect(m.breakCount(FATAL2)).toBe(0);
    expect(m.breakCount(HOST_INIT)).toBe(0);
    expect(m.breakHits.filter((h) => h.pc === WAITER).map((h) => h.instructions)).toEqual([207_570_885]);
    expect(m.breakCount(SEND)).toBe(105_543);
    expect(m.read(TABLE, 1).value).toBe(1);
    expect(m.read(TABLE + 4, 1).value).toBe(2);
    expect(m.core.instructions).toBeGreaterThan(620_000_000);
  }, 900_000);
});
