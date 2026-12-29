#!/usr/bin/env node
/**
 * nb_soc_harvest — Task NB-A entry-state harvester on the
 * genuine integrated SoC boot (the trace-prof trajectory:
 * emulator/d1Closure.test.ts configuration, exactly as
 * decomp/tools/trace-prof/cm4-boot-hist.ts builds it).
 *
 * Why not fn_diff_harvest.ts: that harvester boots the bare
 * Ab1571Machine (no boot region, no NVDM evidence areas, no
 * security registers). On that trajectory neither NB target
 * is entered in 50M cycles (measured, NB-A). The boot trace
 * that enters them (trace-prof-cm4-ranking.json) is the
 * genuine SoC boot, so the harvest must run there.
 *
 * Phase 1 (detect): genuine SoC, machine breakpoints on the
 * target flash entries (serviced inside runCycles, batched
 * trajectory — the LX §1 requirement), pcHist on. Records
 * per hit: cycle + full register snapshot (the machine's
 * own BreakHit), plus span PC counts from pcHist.
 *
 * Phase 2 (capture), one replay per target: deterministic
 * re-run (trace-prof pass 2 proved this trajectory
 * deterministic); chunked soc.run up to each selected hit,
 * then a machine.runCycles(1) single-step tail; at the
 * exact hit cycle with PC at the entry, the memory windows
 * are read (same window set as nb_harvest: stack window,
 * arg-pointer windows, stack-deref windows, --follow
 * cells). A capture is kept only if the register file at
 * capture equals the phase-1 BreakHit regs exactly;
 * unverified captures are dropped and counted.
 *
 * Output JSON shape matches fn_diff_harvest.ts
 * ({stop, cycles, instructions, snapshots}) so the LZ
 * corpus-(c) replay machinery consumes it unchanged; each
 * snapshot additionally carries `verified: true`.
 *
 *   vite-node emulator/nb_soc_harvest.ts \
 *       --targets 0x081e672c,0x081e7e66 --follow 0x14230370 \
 *       --max-per-target 3 --out harvest.json
 */
import { readFileSync, writeFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Soc } from "./soc";
import { parseNvdmArea, liveItem } from "./nvdmParse";
import { reconstructSecurityRegisters } from "./securityReconstruction";

function arg(name: string): string | null {
  const i = process.argv.indexOf(`--${name}`);
  return i >= 0 && i + 1 < process.argv.length ? process.argv[i + 1] : null;
}

const ROOT = process.cwd();
const CORPUS = resolve(ROOT, "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG = resolve(ROOT, "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(ROOT, "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");

const targets = (arg("targets") ?? "").split(",").filter(Boolean)
  .map((s) => parseInt(s, 16) >>> 0);
const spans = (arg("spans") ?? "").split(",").filter(Boolean)
  .map((s) => parseInt(s, 10));
const maxPer = arg("max-per-target") ? Number(arg("max-per-target")) : 3;
const followCells = (arg("follow") ?? "").split(",").filter(Boolean)
  .map((s) => parseInt(s, 16) >>> 0);
const outPath = arg("out")!;
const CHUNK = 250000;
const RUN_CHUNKS = 260;

function genuineSoc(): Ab1571Soc {
  const area1 = new Uint8Array(readFileSync(AREA1_FILE));
  const full = new Uint8Array(readFileSync(FULL_IMAGE));
  const recs = parseNvdmArea(area1);
  const items = new Map<string, Uint8Array>();
  for (const id of ["2000", "2016", "2017", "2018", "201C", "201D", "201E"]) {
    items.set(id, liveItem(recs, "AB15", id)!);
  }
  const regs = reconstructSecurityRegisters(items);
  regs[0x1a3] = 0x00;
  const soc = new Ab1571Soc();
  soc.loadImage(new Uint8Array(readFileSync(PKG)),
                new Uint8Array(readFileSync(RAW)));
  soc.machine.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  soc.machine.setNvdmArea(area1);
  soc.machine.setNvdmArea0(full.slice(0x7f0000, 0x800000));
  soc.machine.setSecurityRegisters(regs);
  return soc;
}

type Window = { base: string; bytes: (number | null)[] };

function snapshotWindows(soc: Ab1571Soc, regs: number[]): Window[] {
  const m = soc.machine;
  const windows: Window[] = [];
  const seenBase = new Set<number>();
  const readWindow = (base: number, len: number): Window => {
    const bytes: (number | null)[] = [];
    for (let i = 0; i < len; i++) {
      try { bytes.push(m.read((base + i) >>> 0, 1).value & 0xff); }
      catch { bytes.push(null); }
    }
    return { base: `0x${base.toString(16)}`, bytes };
  };
  const addWindow = (base: number, len: number) => {
    base = base >>> 0;
    if (seenBase.has(base)) return;
    seenBase.add(base);
    windows.push(readWindow(base, len));
  };
  const sp = regs[13] >>> 0;
  addWindow((sp - 1024) >>> 0, 1280);
  for (let k = 0; k < 4; k++) {
    const v = regs[k] >>> 0;
    if (v >= 0x10000 && v < 0xf0000000) addWindow((v - 32) >>> 0, 320);
  }
  const plausible = (v: number) =>
    (v >= 0x14000000 && v < 0x15000000) ||
    (v >= 0x20000000 && v < 0x20100000) ||
    (v >= 0x08000000 && v < 0x09000000) ||
    (v >= 0x30000000 && v < 0x30100000);
  for (let off = 0; off < 96; off += 4) {
    try {
      const v = m.read((sp + off) >>> 0, 4).value >>> 0;
      if (plausible(v)) addWindow((v - 32) >>> 0, 320);
    } catch { /* unreadable slot */ }
  }
  for (const cell of followCells) {
    addWindow((cell - 32) >>> 0, 320);
    try {
      const v = m.read(cell, 4).value >>> 0;
      if (plausible(v)) addWindow((v - 32) >>> 0, 1024);
    } catch { /* unreadable cell */ }
  }
  // NB-A deref closure (2 rounds): the targets chase
  // pointer chains two levels deep (global cell -> table ->
  // per-index struct -> count field). One-level windows
  // leave the second level to the pair model's demand fill,
  // whose pseudo-random count makes the original walk
  // forever (measured, RESULTS-NB1). Scan captured bytes
  // for aligned plausible-RAM words and window their
  // targets, bounded.
  const ramPlausible = (v: number) =>
    (v >= 0x14000000 && v < 0x14400000) ||
    (v >= 0x04000000 && v < 0x04800000) ||
    (v >= 0x40000000 && v < 0x40800000) ||
    (v >= 0x20000000 && v < 0x20100000) ||
    (v >= 0x30000000 && v < 0x30100000);
  const covered = (v: number) => windows.some((w) => {
    const b = parseInt(w.base, 16);
    return v >= b && v < b + w.bytes.length;
  });
  for (let round = 0; round < 2 && windows.length < 64; round++) {
    // smallest windows first: the follow-target and
    // deref windows carry the pointer chains; the big
    // stack window's incidental words come last.
    const ordered = [...windows].sort(
      (a, b) => a.bytes.length - b.bytes.length);
    const words: number[] = [];
    for (const w of ordered) {
      for (let off = 0; off + 4 <= w.bytes.length; off += 4) {
        const b = w.bytes.slice(off, off + 4);
        if (b.some((x) => x === null)) continue;
        const v = (b[0]! | (b[1]! << 8) | (b[2]! << 16) |
                   (b[3]! << 24)) >>> 0;
        if (ramPlausible(v) && !covered(v)) words.push(v);
      }
    }
    let added = 0;
    for (const v of words) {
      if (windows.length >= 64) break;
      const before = windows.length;
      addWindow((v - 32) >>> 0, 320);
      if (windows.length > before) added++;
    }
    if (!added) break;
  }
  return windows;
}

// ---------- phase 1: detect ----------
const soc1 = genuineSoc();
const core1 = soc1.machine.core;
core1.pcHist = new Map();
for (const t of targets) soc1.machine.addBreak(t, 100000);
soc1.boot();
let stop = "budget";
for (let c = 0; c < RUN_CHUNKS; c++) {
  soc1.run(CHUNK);
  if (soc1.machine.faultEvents.length > 0) { stop = "fault"; break; }
  if (core1.halted) { stop = `halted:${core1.halted}`; break; }
}
const hitsByTarget = new Map<number, typeof soc1.machine.breakHits>();
for (const t of targets) hitsByTarget.set(t, []);
for (const h of soc1.machine.breakHits) {
  hitsByTarget.get(h.pc >>> 0)?.push(h);
}
const spanCounts: Record<string, number> = {};
targets.forEach((t, i) => {
  const size = spans[i] ?? 0;
  let n = 0;
  for (const [pc, cnt] of core1.pcHist!) {
    if (pc >= t && pc < t + size) n += cnt;
  }
  spanCounts[`0x${t.toString(16)}`] = n;
});
console.log(`phase1: stop=${stop} cycles=${core1.cycles} insns=${core1.instructions} ` +
  targets.map((t) => `0x${t.toString(16)}:hits=${hitsByTarget.get(t)!.length},span=${spanCounts[`0x${t.toString(16)}`]}`).join(" "));

// ---------- phase 2: capture ----------
type Snap = {
  target: string; cycle: number; count: number; verified: boolean;
  regs: string[]; sp: string; lr: string; windows: Window[];
};
const out: Record<string, Snap[]> = {};
let droppedUnverified = 0;
for (const t of targets) {
  out[`0x${t.toString(16)}`] = [];
  const hits = hitsByTarget.get(t)!;
  // select first hit per distinct r0..r3 signature, up to maxPer
  const seenSig = new Set<string>();
  const selected: typeof hits = [];
  const counts = new Map<string, number>();
  for (const h of hits) {
    const sig = h.regs.slice(0, 4).join(",");
    counts.set(sig, (counts.get(sig) ?? 0) + 1);
    if (!seenSig.has(sig) && selected.length < maxPer) {
      seenSig.add(sig);
      selected.push(h);
    }
  }
  if (!selected.length) continue;
  const soc = genuineSoc();
  const core = soc.machine.core;
  soc.boot();
  let ok = true;
  for (const hit of selected) {
    // chunked run until within one chunk of the hit cycle
    while (core.cycles + CHUNK <= hit.cycle && ok) {
      soc.run(CHUNK);
      if (soc.machine.faultEvents.length > 0 || core.halted) ok = false;
    }
    while (core.cycles + 1024 <= hit.cycle && ok) soc.run(1024);
    // single-step tail: check PC before each instruction
    let captured: Snap | null = null;
    let guard = 0;
    while (ok && guard++ < 5000) {
      if ((core.pc >>> 0) === t && core.cycles >= hit.cycle - 2) {
        const regsNow = [...core.r, core.sp, core.lr];
        const match = regsNow.every((v, i) => (v >>> 0) === (hit.regs[i] >>> 0));
        if (match && core.cycles === hit.cycle) {
          captured = {
            target: `0x${t.toString(16)}`, cycle: core.cycles,
            count: counts.get(hit.regs.slice(0, 4).join(",")) ?? 1,
            verified: true,
            regs: [...core.r].map((r) => `0x${(r >>> 0).toString(16)}`),
            sp: `0x${(core.sp >>> 0).toString(16)}`,
            lr: `0x${(core.lr >>> 0).toString(16)}`,
            windows: snapshotWindows(soc, regsNow),
          };
        } else {
          droppedUnverified++;
          console.log(`phase2: 0x${t.toString(16)} hit cycle=${hit.cycle}: capture mismatch (cycle=${core.cycles}, regsMatch=${match}) — dropped`);
        }
        break;
      }
      if (core.cycles > hit.cycle + 2) {
        droppedUnverified++;
        console.log(`phase2: 0x${t.toString(16)} hit cycle=${hit.cycle}: overshot (cycle=${core.cycles}, pc=0x${(core.pc >>> 0).toString(16)}) — dropped`);
        break;
      }
      soc.machine.runCycles(1);
      if (core.halted || soc.machine.resetRequested) { ok = false; break; }
    }
    if (captured) {
      out[`0x${t.toString(16)}`].push(captured);
      console.log(`phase2: 0x${t.toString(16)} captured cycle=${captured.cycle} windows=${captured.windows.length}`);
    }
    if (!ok) break;
  }
}
writeFileSync(outPath, JSON.stringify({
  stop, cycles: core1.cycles, instructions: core1.instructions,
  phase1_hits: Object.fromEntries(targets.map((t) => [
    `0x${t.toString(16)}`, hitsByTarget.get(t)!.length])),
  span_pc_insns: spanCounts,
  dropped_unverified: droppedUnverified,
  snapshots: out,
}, null, 1));
console.log(`done: ` + targets.map((t) =>
  `0x${t.toString(16)}:${out[`0x${t.toString(16)}`].length}`).join(" "));
