/**
 * Evidence arrival (Task CR) — the CK on-arrival protocol run
 * on the first genuine evidence bundle, and the genuine S865
 * boot pushed as far as that evidence allows:
 *
 *   real S865 right bud (ULTRA v1.5.0, one full 8 MB flash
 *   read, redacted per its manifest)
 *     → parse (emulator/nvdmParse.ts): two NVDM areas, every
 *       record checksum verified
 *     → the Task CK §5 security-register reconstruction
 *       (emulator/securityReconstruction.ts)
 *     → Ab1571Machine.setNvdmArea() + setNvdmArea0() +
 *       setSecurityRegisters() → the stock boot.
 *
 * What this proves, exactly:
 *   - the inventory: exactly two NVDM areas exist in the
 *     image; AB15 "20F5" (321 B) and "20F6" (161 B) — the
 *     state-restore loader's missing pair (Task BV) — are
 *     present, live and genuine in area 0 (phys 0x7F0000),
 *     the area the emulator previously modelled as blank;
 *     the loader's other seven items are in area 1. Item
 *     2000's pass counter is 3, so the CK reconstruction
 *     precondition holds on real data and its 2016/2017
 *     cross-check passes; the reconstructed store carries
 *     exactly 35 non-0xFF bytes and leaves 0x1A3 blank, as
 *     the spec prescribes.
 *   - the merge fixed point (the reconstruction's unit-level
 *     validation): in a harness boot whose area is a COPY of
 *     the genuine area 1 with the pass counter set to 0,
 *     all six merge readers write back; items 2016/2017/
 *     2018/201C/201E rebuild byte-identically to the genuine
 *     items, every item's record-derived entry 0 is
 *     byte-exact, and item 201D differs in exactly one
 *     derived byte (offset 11) — a characterised refinement
 *     of CK §6's pure-function premise, not a reconstruction
 *     error (see docs/evidence-arrival-report.md §2).
 *   - run A (genuine areas, blank registers): both areas are
 *     accepted as formatted (no area-0 format), the chain is
 *     entered, the only register reads before the park are
 *     the lazy getter's 0x08, reader 3's 0x33 record and
 *     reader 4's 0x1A3 byte, and the boot parks at the
 *     line-501 assert (instruction 16,098,515).
 *   - run B (genuine areas + reconstructed registers):
 *     bit-identical to run A — CK §6's prediction that a full
 *     boot cannot exercise the reconstruction, and that the
 *     completion residue is exactly one byte.
 *   - run C (run B + offset 0x1A3 set to 0x00, the minimal
 *     value satisfying the proven ≠ 0xFF property — the one
 *     invented byte in the run, labelled as such wherever
 *     its trajectory is cited): no assert in 600M cycles;
 *     the calibration chain completes on genuine items; the
 *     state-restore loader completes all nine restores,
 *     20F5/20F6 included; host-init completes; the boot runs
 *     into runtime and the channel sends plateau at 105,532.
 *     Task CS dissected the wall this run first stopped at
 *     (a BusFault at instruction 248,925,385 on a read at
 *     phys 0x800000): the printf core's %s measure of an
 *     alias-addressed argument (0x0000012C) ran the length
 *     of the array because the flash masked-alias byte path
 *     served 0xFF for segment content. The alias now serves
 *     the same bytes as the XIP form; the measure returns at
 *     once (the byte at phys 0x12C is 0x00) and the run ends
 *     in the thread-mode poll (pc 0x081CBC86, ipsr 0, no
 *     fault event) — a characterised quiescent state, though
 *     D1's steady-state wording is the audit's to settle.
 *     The fully genuine completing boot still waits on the
 *     exact 0x1A3 byte.
 *
 * The evidence itself lives outside the repo (corpus
 * evidence directory) and is never a build input; this file
 * reads it read-only. Skip-if-absent: needs the evidence,
 * the corpus (package + raw) and the source-built boot
 * region. Full record: docs/evidence-arrival-report.md and
 * the Task CR addendum in docs/fault-model.md.
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { createHash } from "node:crypto";
import { resolve } from "node:path";
import {
  Ab1571Machine,
  FLASH_XIP_BASE,
  NVDM_AREA_PHYS,
  NVDM_AREA0_PHYS,
  NVDM_AREA0_LENGTH,
} from "./machine";
import { parseNvdmArea, liveItem, nvdmRecordChecksum, NVDM_RECORD_LIVE, NVDM_RECORD_SUPERSEDED, type NvdmRecord } from "./nvdmParse";
import { reconstructSecurityRegisters, RECONSTRUCTED_OFFSETS } from "./securityReconstruction";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG_865 = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW_865 = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");
const haveAll = existsSync(RAW_865) && existsSync(PKG_865) && existsSync(BUILT) && existsSync(AREA1_FILE) && existsSync(FULL_IMAGE);

const ASSERT_ENTRY = 0x08267e20;
const CHAIN_ENTRY = 0x081d6a90;
const LOADER_ENTRY = 0x081d1d74;
const VERIFY_A = 0x081d4cd8;
const SEND = 0x081d10bc;
const HOST_INIT = 0x04000120;
const PHASE3 = [0x081fa390, 0x082966b8, 0x082954dc];
const MERGE_ITEMS = ["2016", "2017", "2018", "201C", "201D", "201E"];

function evidenceAreas(): { area1: Uint8Array; area0: Uint8Array } {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  return { area1, area0: full.slice(NVDM_AREA0_PHYS, NVDM_AREA0_PHYS + NVDM_AREA0_LENGTH) };
}

function genuineItems(recs: NvdmRecord[]): Map<string, Uint8Array> {
  const items = new Map<string, Uint8Array>();
  for (const id of ["2000", ...MERGE_ITEMS]) items.set(id, liveItem(recs, "AB15", id)!);
  return items;
}

/** Run in 10M-cycle chunks, yielding to the event loop between
 * chunks so the vitest worker stays responsive on long boots. */
async function runUntil(m: Ab1571Machine, maxCycles: number, stop: () => boolean): Promise<void> {
  while (!m.core.halted && m.core.cycles < maxCycles) {
    m.runCycles(10_000_000);
    if (stop()) return;
    await new Promise((r) => setTimeout(r, 0));
  }
}

interface Instrumented {
  m: Ab1571Machine;
  regReads: { reg: number; off: number; insn: number }[];
  area0Programs: number;
}

function bootedMachine(area1: Uint8Array, area0: Uint8Array, regs: Uint8Array | null): Instrumented {
  const m = new Ab1571Machine();
  m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
  m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  m.setNvdmArea(area1);
  m.setNvdmArea0(area0);
  if (regs) m.setSecurityRegisters(regs);
  const regReads: { reg: number; off: number; insn: number }[] = [];
  let area0Programs = 0;
  const dev = m.peripherals.flashDevice!;
  const origProgram = dev.program.bind(dev);
  m.peripherals.flashDevice = {
    size: dev.size,
    program: (phys, data) => {
      if (phys >= NVDM_AREA0_PHYS && phys < NVDM_AREA0_PHYS + NVDM_AREA0_LENGTH) area0Programs++;
      origProgram(phys, data);
    },
    erase: dev.erase.bind(dev),
    readSecurityRegister: (reg, off) => {
      regReads.push({ reg, off, insn: m.core.instructions });
      return dev.readSecurityRegister!(reg, off);
    },
  };
  m.boot();
  return { m, regReads, area0Programs };
}

function directoryMarkers(m: Ab1571Machine): number {
  let n = 0;
  for (let e = 0; e < 600; e++) if (m.read(0x1420c468 + e * 5, 1).value === 0xfc) n++;
  return n;
}

describe.skipIf(!haveAll)("evidence arrival (Task CR)", () => {
  it("flash masked alias serves the same bytes as the XIP form (Task CS)", () => {
    const m = new Ab1571Machine();
    m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
    m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
    const { area1, area0 } = evidenceAreas();
    m.setNvdmArea(area1);
    m.setNvdmArea0(area0);
    // Segment content, the boot region, both NVDM areas and an
    // uncovered gap read identically through both address forms.
    for (const phys of [0x12c, 0x14000, 0x1ca000, 0x200000, 0x408000, 0x46f000, 0x7f0000, 0x100000]) {
      for (const size of [1, 2, 4] as const) {
        expect(m.read(phys, size).value).toBe(m.read(FLASH_XIP_BASE + phys, size).value);
      }
    }
    // The byte the genuine boot's %s measure reads first: the
    // boot region's zero word at phys 0x12C, so the measure of
    // the alias-addressed argument 0x0000012C ends immediately.
    expect(m.read(0x12c, 1).value).toBe(0x00);
    const r = m.core.callFunction(0x081cb1a0, [0x12c, 0, 0xffffffff], { sp: 0x04030000, maxCycles: 100000 });
    expect(r.r0).toBe(0x12c);
    // A program write through one form is visible in the other.
    m.write(FLASH_XIP_BASE + 0x408100, 1, 0x5a);
    expect(m.read(0x408100, 1).value).toBe(0x5a);
  });


  it("setNvdmArea0 mechanics: off by default, verbatim service, program overlay above it, length-checked", () => {
    const { area0 } = evidenceAreas();
    const m = new Ab1571Machine();
    m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
    const xip = FLASH_XIP_BASE + NVDM_AREA0_PHYS;
    expect(m.nvdmArea0Image).toBeNull();
    expect(m.read(xip, 4).value).toBe(0xffffffff); // erased: no segment backs the area
    expect(() => m.setNvdmArea0(new Uint8Array(0x1000))).toThrow(/0x10000/);
    m.setNvdmArea0(area0);
    expect(m.read(xip, 4).value).toBe(0x4d44564e); // "NVDM" sector magic, little-endian
    expect(m.read(xip + 0x5b6a, 1).value).toBe(area0[0x5b6a]); // AB15/20F5's record header byte
    const before = area0[0x2000];
    m.peripherals.flashDevice!.program(NVDM_AREA0_PHYS + 0x2000, 0x0f);
    expect(m.read(xip + 0x2000, 1).value).toBe(before & 0x0f);
    m.setNvdmArea0(null);
    expect(m.nvdmArea0Image).toBeNull();
    expect(m.read(xip, 4).value).toBe(0xffffffff);
  });

  it("inventory: two areas, all checksums valid, 20F5/20F6 present and genuine in area 0", () => {
    const { area1, area0 } = evidenceAreas();
    const full = new Uint8Array(readFileSync(FULL_IMAGE));
    // The shipped area-1 file is the full image's slice, byte for byte.
    expect(createHash("sha256").update(area1).digest("hex"))
      .toBe("476fdc18d6a838ab464c2139cd71165d4139462164b0f7f861d64a600c053a5a");
    expect(area1).toEqual(full.slice(NVDM_AREA_PHYS, NVDM_AREA_PHYS + 0x20000));
    // No other NVDM area exists in the image: exactly two sector-magic runs.
    let magicSectors = 0;
    for (let o = 0; o < full.length; o += 0x1000) {
      if (full[o] === 0x4e && full[o + 1] === 0x56 && full[o + 2] === 0x44 && full[o + 3] === 0x4d) magicSectors++;
    }
    expect(magicSectors).toBe(48); // 32 (area 1) + 16 (area 0)

    const recs1 = parseNvdmArea(area1);
    const recs0 = parseNvdmArea(area0);
    expect(recs1.length).toBe(317);
    expect(recs0.length).toBe(138);
    expect(recs1.every((r) => r.checksumOk)).toBe(true);
    expect(recs0.every((r) => r.checksumOk)).toBe(true);
    expect(recs1.every((r) => r.state === NVDM_RECORD_LIVE)).toBe(true);
    expect(recs0.filter((r) => r.state === NVDM_RECORD_SUPERSEDED).length).toBe(1);

    // The loader's pair: present, live, at the demanded sizes, in area 0 only.
    const f5 = recs0.find((r) => r.group === "AB15" && r.item === "20F5")!;
    const f6 = recs0.find((r) => r.group === "AB15" && r.item === "20F6")!;
    expect(f5.size).toBe(321);
    expect(f5.state).toBe(NVDM_RECORD_LIVE);
    expect(f5.offset).toBe(0x5b6a); // flash 0x7F5B6A
    expect(f6.size).toBe(161);
    expect(f6.state).toBe(NVDM_RECORD_LIVE);
    expect(f6.offset).toBe(0x5ccb); // flash 0x7F5CCB
    expect(liveItem(recs1, "AB15", "20F5")).toBeNull();
    expect(liveItem(recs1, "AB15", "20F6")).toBeNull();
    // The loader's other seven items are in area 1, at BV's sizes.
    const loaderSizes: Record<string, number> = { "20F1": 15, "20F2": 18, "20F3": 81, "20F4": 161, "2021": 85, "204A": 18, "2300": 11 };
    for (const [id, size] of Object.entries(loaderSizes)) {
      expect(liveItem(recs1, "AB15", id)!.length).toBe(size);
    }
    // The factory-pass precondition, from the parse: counter byte 3.
    expect(Array.from(liveItem(recs1, "AB15", "2000")!)).toEqual([0x01, 0xff, 0x00, 0x03, 0x68, 0x10]);
  });

  it("reconstruction (CK §5): exact store, precondition and cross-check enforced", () => {
    const { area1 } = evidenceAreas();
    const items = genuineItems(parseNvdmArea(area1));
    const store = reconstructSecurityRegisters(items);
    expect(store.length).toBe(0x300);
    let nonFf = 0;
    for (let i = 0; i < 0x300; i++) if (store[i] !== 0xff) nonFf++;
    expect(nonFf).toBe(35); // 30 byte-exact + 5 validity properties
    for (const o of RECONSTRUCTED_OFFSETS) expect(store[o]).not.toBe(0xff);
    for (const o of [0x131, 0x138, 0x13f, 0x146, 0x14d]) expect(store[o]).toBe(0x01);
    // The six byte-exact fields are the merge items' entry-0 bytes 1–6.
    const sources: Record<number, string> = { 0x132: "201C", 0x139: "2016", 0x140: "2018", 0x147: "201D", 0x14e: "201E" };
    for (const [off, id] of Object.entries(sources)) {
      const payload = items.get(id)!;
      for (let i = 0; i < 6; i++) expect(store[Number(off) + i]).toBe(payload[1 + i]);
    }
    // 0x1A3 stays blank deliberately — the one external-only byte.
    expect(store[0x1a3]).toBe(0xff);
    // Precondition: a counter-0 area (the pass never ran) is rejected.
    const counter0 = new Map(items);
    const bad2000 = items.get("2000")!.slice();
    bad2000[3] = 0;
    counter0.set("2000", bad2000);
    expect(() => reconstructSecurityRegisters(counter0)).toThrow(/precondition/);
    // Cross-check: 2016/2017 disagreement (both merged from record 0x138) is rejected.
    const disagree = new Map(items);
    const bad2017 = items.get("2017")!.slice();
    bad2017[3] ^= 0xff;
    disagree.set("2017", bad2017);
    expect(() => reconstructSecurityRegisters(disagree)).toThrow(/cross-check/);
  });

  it(
    "fixed point: the merge readers rebuild the genuine items from the reconstructed records",
    async () => {
      const { area1, area0 } = evidenceAreas();
      const genuine = parseNvdmArea(area1);
      const items = genuineItems(genuine);
      const regs = reconstructSecurityRegisters(items);
      regs[0x1a3] = 0x00; // the property byte, as in run C — the chain cannot pass reader 4 without it
      // A COPY of the genuine area with the pass counter at 0 (the
      // merge rebuild precondition), checksum repaired; the
      // genuine area itself is never mutated.
      const mut = area1.slice();
      const rec2000 = genuine.find((r) => r.group === "AB15" && r.item === "2000")!;
      mut[rec2000.offset + 30 + 3] = 0;
      const [c0, c1] = nvdmRecordChecksum(mut, rec2000.offset);
      mut[rec2000.offset + 30 + 6] = c0;
      mut[rec2000.offset + 30 + 7] = c1;
      expect(liveItem(parseNvdmArea(mut), "AB15", "2000")![3]).toBe(0);

      const VERIFY_B = 0x081d4d40;
      const { m } = bootedMachine(mut, area0, regs);
      m.addBreak(ASSERT_ENTRY, 8);
      m.addBreak(LOADER_ENTRY, 4);
      m.addBreak(VERIFY_B, 256);
      await runUntil(m, 200_000_000, () => m.breakCount(LOADER_ENTRY) > 0 || m.breakCount(ASSERT_ENTRY) > 0);
      expect(m.breakCount(ASSERT_ENTRY)).toBe(0);
      expect(m.breakCount(LOADER_ENTRY)).toBe(1); // the chain completed
      expect(m.breakCount(VERIFY_B)).toBe(9); // readers 8/10, the six merges, the tail

      const eff = new Uint8Array(0x20000);
      for (let o = 0; o < 0x20000; o += 4) {
        const v = m.read(FLASH_XIP_BASE + NVDM_AREA_PHYS + o, 4).value;
        eff[o] = v & 0xff; eff[o + 1] = (v >> 8) & 0xff; eff[o + 2] = (v >> 16) & 0xff; eff[o + 3] = (v >> 24) & 0xff;
      }
      const after = parseNvdmArea(eff);
      expect(after.length).toBe(321); // 317 + 4 appends (2000, 2001, 2021, 201D)
      for (const id of MERGE_ITEMS) {
        const copies = after.filter((r) => r.group === "AB15" && r.item === id);
        const live = copies.filter((r) => r.state === NVDM_RECORD_LIVE);
        const genuinePayload = liveItem(genuine, "AB15", id)!;
        expect(live.length).toBe(1);
        // The record-derived entry 0 (bytes 1–6) is byte-exact in every item.
        for (let i = 1; i <= 6; i++) expect(live[0].payload[i]).toBe(genuinePayload[i]);
        if (id !== "201D") {
          // Exact fixed points: the write layer left them in place.
          expect(copies.length).toBe(1);
          expect(live[0].payload).toEqual(genuinePayload);
        } else {
          // 201D: appended + superseded, differing in exactly the
          // one characterised derived byte (offset 11).
          expect(copies.filter((r) => r.state === NVDM_RECORD_SUPERSEDED).length).toBe(1);
          const diffs = [...live[0].payload.keys()].filter((i) => live[0].payload[i] !== genuinePayload[i]);
          expect(diffs).toEqual([11]);
          expect(live[0].payload[11]).toBe(0x1a);
          expect(genuinePayload[11]).toBe(0x1c);
        }
      }
      // The chain tail closed the pass on the copy, as on the bud.
      expect(liveItem(after, "AB15", "2000")![3]).toBe(3);
    },
    300_000,
  );

  it(
    "run A: genuine areas, blank registers — the line-501 park, exactly as CK predicts",
    async () => {
      const { area1, area0 } = evidenceAreas();
      const { m, regReads, area0Programs } = bootedMachine(area1, area0, null);
      m.addBreak(ASSERT_ENTRY, 8);
      m.addBreak(CHAIN_ENTRY, 4);
      m.addBreak(LOADER_ENTRY, 4);
      m.addBreak(SEND, 64);
      m.addBreak(HOST_INIT, 4);
      await runUntil(m, 200_000_000, () => m.breakCount(ASSERT_ENTRY) > 0);
      const hits = m.breakHits.filter((h) => h.pc === ASSERT_ENTRY);
      expect(hits.length).toBe(1);
      expect(hits[0].instructions).toBe(16_098_515);
      expect(hits[0].regs[2]).toBe(501);
      expect(hits[0].regs[14]).toBe(0x081d1f13); // inside reader 4 (0x081D1EE0)
      // 18,691,749 since Task CW (was 19,235,390): model 5b's
      // +0x20 completion read is on this path — block 0 is
      // armed (kind 1) in the early bring-up, and the assert
      // path's diagnostic-pattern +0x20 reads now return the
      // posted bit 16 instead of the old STORE-ONLY 0, which
      // changes the handler tail after the assert entry. The
      // entry, line and register reads above are unchanged;
      // mechanism in the Task CW addendum (fault-model.md).
      expect(m.core.instructions).toBe(18_691_749);
      // The chain was entered and the loader was not.
      expect(m.breakCount(CHAIN_ENTRY)).toBe(1);
      expect(m.breakCount(LOADER_ENTRY)).toBe(0);
      // Register reads before the park, in order: the lazy
      // getter's 0x08 (before the chain), reader 3's 0x33
      // record (3 B), reader 4's 0x1A3 byte. Nothing else.
      expect(regReads.map((r) => [r.reg, r.off])).toEqual([[0, 0x08], [0, 0x33], [0, 0x34], [0, 0x35], [1, 0xa3]]);
      const chainInsn = m.breakHits.find((h) => h.pc === CHAIN_ENTRY)!.instructions;
      expect(regReads[0].insn).toBeLessThan(chainInsn);
      expect(regReads[1].insn).toBeGreaterThan(chainInsn);
      // Both genuine areas were accepted as formatted.
      expect(area0Programs).toBe(0);
      expect(directoryMarkers(m)).toBe(317);
      expect(m.breakCount(SEND)).toBe(9);
      expect(m.breakCount(HOST_INIT)).toBe(1);
      expect(m.faultEvents.length).toBe(1);
      expect(m.faultEvents[0].exc).toBe(6);
      expect(m.faultEvents[0].addr).toBe(0xfffffff1);
      expect(m.syntheticFactoryState).toBe(false);
    },
    300_000,
  );

  it(
    "run B: genuine areas + reconstructed registers — bit-identical to run A",
    async () => {
      const { area1, area0 } = evidenceAreas();
      const regs = reconstructSecurityRegisters(genuineItems(parseNvdmArea(area1)));
      const { m, regReads } = bootedMachine(area1, area0, regs);
      m.addBreak(ASSERT_ENTRY, 8);
      await runUntil(m, 200_000_000, () => m.breakCount(ASSERT_ENTRY) > 0);
      const hits = m.breakHits.filter((h) => h.pc === ASSERT_ENTRY);
      expect(hits.length).toBe(1);
      expect(hits[0].instructions).toBe(16_098_515);
      // Bit-identical to run A, including the Task CW tail
      // (see run A's pin: 18,691,749 since model 5b).
      expect(m.core.instructions).toBe(18_691_749);
      expect(regReads.map((r) => [r.reg, r.off])).toEqual([[0, 0x08], [0, 0x33], [0, 0x34], [0, 0x35], [1, 0xa3]]);
      expect(m.syntheticFactoryState).toBe(false);
    },
    300_000,
  );

  it(
    "run C: + the 0x1A3 property byte — chain and loader complete; sends plateau, no fault (Tasks CS + CW)",
    async () => {
      const { area1, area0 } = evidenceAreas();
      const regs = reconstructSecurityRegisters(genuineItems(parseNvdmArea(area1)));
      regs[0x1a3] = 0x00; // the run's one invented byte (see header)
      const { m } = bootedMachine(area1, area0, regs);
      m.addBreak(ASSERT_ENTRY, 8);
      m.addBreak(LOADER_ENTRY, 4);
      m.addBreak(VERIFY_A, 64);
      m.addBreak(SEND, 200_000);
      for (const pc of PHASE3) m.addBreak(pc, 16);
      await runUntil(m, 600_000_000, () => false);
      // No assert anywhere; the loader ran and all nine restores verified.
      expect(m.breakCount(ASSERT_ENTRY)).toBe(0);
      const loaderHit = m.breakHits.find((h) => h.pc === LOADER_ENTRY)!;
      expect(loaderHit.instructions).toBe(18_641_914);
      expect(m.breakCount(VERIFY_A)).toBe(22);
      const restores = m.breakHits
        .filter((h) => h.pc === VERIFY_A && h.instructions > loaderHit.instructions)
        .map((h) => [h.regs[0], h.regs[2]]);
      expect(restores).toEqual([
        [0x20f1, 15], [0x20f2, 18], [0x20f3, 81], [0x20f4, 161],
        [0x20f5, 321], [0x20f6, 161], [0x2021, 85], [0x204a, 18], [0x2300, 11],
      ]);
      const f5 = m.breakHits.find((h) => h.pc === VERIFY_A && h.regs[0] === 0x20f5)!;
      expect(f5.instructions).toBe(18_771_317);
      // Host-init completed into runtime; no host, so Phase 3 stays silent.
      expect(m.breakCount(SEND)).toBe(105_532);
      for (const pc of PHASE3) expect(m.breakCount(pc)).toBe(0);
      // Task CS: the former wall (a BusFault on a read at phys
      // 0x800000, cycle 502,430,294, insn 248,925,385) is gone —
      // it was the flash masked-alias byte path serving 0xFF for
      // segment content, so the printf core's %s measure of the
      // alias-addressed argument 0x0000012C (the boot region's
      // zero word; the byte there is 0x00) scanned the array's
      // full length. With the alias serving the same bytes as
      // the XIP form, the measure returns at once and the sends
      // climb six past the old stop and plateau at 105,532.
      // Task CW: the trajectory no longer settles into the
      // subsystem completion wait at 0x081CBC74 either — model
      // 5b (the +0x20 completion contract derived from the
      // dispatcher's callers) lets the wait complete, subsystem
      // init finishes for indices 0 and 2, and at this budget
      // the core rests in the sysram timer-wait loop at
      // 0x04000A66 (ipsr 0, no fault), far past the old freeze
      // point of 207,570,885 instructions. The trajectory's
      // eventual end (the firmware's deliberate fatal at cycle
      // 1,075,968,801) is beyond this budget and is pinned in
      // d3Lifecycle.test.ts.
      expect(m.faultEvents.length).toBe(0);
      expect(m.core.instructions).toBeGreaterThan(250_000_000);
      expect(m.core.pc).toBeGreaterThanOrEqual(0x04000a00);
      expect(m.core.pc).toBeLessThan(0x04000b00);
      expect(m.core.ipsr).toBe(0);
      expect(m.syntheticFactoryState).toBe(false);
    },
    900_000,
  );
});
