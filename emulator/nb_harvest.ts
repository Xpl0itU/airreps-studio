#!/usr/bin/env node
/**
 * nb_harvest — Task NB-A variant of fn_diff_harvest (Task LZ).
 * Identical entry/snapshot semantics, plus two extra window
 * classes the two NB records need (their inputs live behind
 * pointer-valued stack words and one RAM global cell, which
 * the stock harvester's arg-pointer windows never capture):
 *   - stack-deref windows: for each aligned word in
 *     [sp, sp+96] holding a plausible RAM/flash pointer, a
 *     320 B window at that pointer;
 *   - follow cells (--follow 0xADDR,...): a window at the
 *     cell and a 1024 B window at the pointer it holds at
 *     snapshot time.
 * Windows are deduplicated by base. Everything else (entry
 * rule, dedup by r0..r3 signature, byte-wise reads with null
 * for unreadable) is the LZ harvester's, unchanged.
 *
 * fn_diff_harvest — Task LZ companion to
 * decomp/cwork/tools/fn_diff_test.py.
 *
 * Boots a package and records entry-state snapshots for a
 * list of target function addresses: every time the PC
 * arrives at a target entry from outside that function,
 * the register file (r0..r12, sp, lr) and the readable
 * memory windows around the stack pointer and the
 * pointer-valued argument registers are captured. The
 * snapshots are the trace-seeded corpus (corpus (c)) for
 * the differential tester: real entry states the formed
 * gate corpora never presented.
 *
 *   vite-node emulator/fn_diff_harvest.ts --pkg P --raw R \
 *       --targets 0x083439e0,0x0834615c --out harvest.json \
 *       [--cycles N] [--max-per-target 3]
 *
 * Memory windows are read byte-wise through the machine's
 * own read path (the lo_trace pattern); unreadable bytes
 * are recorded as null in the window's mask, never invented.
 */
import { readFileSync, writeFileSync } from "node:fs";
import { Ab1571Machine } from "./machine";

function arg(name: string): string | null {
  const i = process.argv.indexOf(`--${name}`);
  return i >= 0 && i + 1 < process.argv.length ? process.argv[i + 1] : null;
}

const pkgPath = arg("pkg")!;
const rawPath = arg("raw")!;
const targets = (arg("targets") ?? "").split(",").filter(Boolean)
  .map((s) => parseInt(s, 16) >>> 0);
const cyclesBudget = arg("cycles") ? Number(arg("cycles")) : 50000001;
const maxPer = arg("max-per-target") ? Number(arg("max-per-target")) : 3;
const followCells = (arg("follow") ?? "").split(",").filter(Boolean)
  .map((s) => parseInt(s, 16) >>> 0);
const outPath = arg("out")!;

const m = new Ab1571Machine();
m.loadImage(new Uint8Array(readFileSync(pkgPath)),
            new Uint8Array(readFileSync(rawPath)));
m.boot();

type Window = { base: string; bytes: (number | null)[] };
type Snap = {
  target: string; cycle: number; count: number;
  regs: string[]; sp: string; lr: string; windows: Window[];
};
const snaps = new Map<number, Snap[]>();
const seenSig = new Map<number, Set<string>>();
for (const t of targets) { snaps.set(t, []); seenSig.set(t, new Set()); }

function readWindow(base: number, len: number): Window {
  const bytes: (number | null)[] = [];
  for (let i = 0; i < len; i++) {
    try { bytes.push(m.read((base + i) >>> 0, 1).value & 0xff); }
    catch { bytes.push(null); }
  }
  return { base: `0x${base.toString(16)}`, bytes };
}

function snapshot(t: number): void {
  const c = m.core;
  const regs = [...c.r];
  const sig = regs.slice(0, 4).join(",");
  const seen = seenSig.get(t)!;
  const list = snaps.get(t)!;
  const prev = list.find((s) => s.regs.slice(0, 4).join(",") === sig);
  if (prev) { prev.count++; return; }
  if (list.length >= maxPer || seen.has(sig)) return;
  seen.add(sig);
  const windows: Window[] = [];
  const seenBase = new Set<number>();
  const addWindow = (base: number, len: number) => {
    base = base >>> 0;
    if (seenBase.has(base)) return;
    seenBase.add(base);
    windows.push(readWindow(base, len));
  };
  const sp = c.sp >>> 0;
  addWindow((sp - 1024) >>> 0, 1280);
  for (let k = 0; k < 4; k++) {
    const v = regs[k] >>> 0;
    if (v >= 0x10000 && v < 0xf0000000) {
      addWindow((v - 32) >>> 0, 320);
    }
  }
  // NB: stack-deref windows — pointer-valued words in the
  // caller's frame slots [sp, sp+96].
  const plausible = (v: number) =>
    (v >= 0x14000000 && v < 0x15000000) ||
    (v >= 0x20000000 && v < 0x20100000) ||
    (v >= 0x08000000 && v < 0x09000000) ||
    (v >= 0x30000000 && v < 0x30100000);
  for (let off = 0; off < 96; off += 4) {
    try {
      const v = m.read((sp + off) >>> 0, 4).value >>> 0;
      if (plausible(v)) addWindow((v - 32) >>> 0, 320);
    } catch { /* unreadable slot: no window */ }
  }
  // NB: follow cells — window at the cell, and at the
  // pointer the cell holds right now.
  for (const cell of followCells) {
    addWindow((cell - 32) >>> 0, 320);
    try {
      const v = m.read(cell, 4).value >>> 0;
      if (plausible(v)) addWindow((v - 32) >>> 0, 1024);
    } catch { /* unreadable cell: no follow window */ }
  }
  list.push({
    target: `0x${t.toString(16)}`, cycle: c.cycles, count: 1,
    regs: regs.map((r) => `0x${(r >>> 0).toString(16)}`),
    sp: `0x${sp.toString(16)}`,
    lr: `0x${(c.lr >>> 0).toString(16)}`,
    windows,
  });
}

const targetSet = new Set(targets);
let prevPc = 0;
let stop = "budget";
while (m.core.cycles < cyclesBudget) {
  const pc = m.core.pc >>> 0;
  // Entry = PC exactly at the target, arrived from any
  // other PC (a self-loop at the entry itself is the only
  // non-entry). Callers sit at nearby addresses, so no
  // neighbourhood exclusion is applied; snapshots are
  // deduplicated by argument-register signature inside
  // snapshot(), and an internal branch back to the entry
  // is a genuine entry state anyway.
  if (targetSet.has(pc) && prevPc !== pc) snapshot(pc);
  prevPc = pc;
  m.core.step();
  if (m.core.lockup) { stop = "lockup"; break; }
  if (m.resetRequested) { stop = "reset"; break; }
}
const out: Record<string, Snap[]> = {};
for (const t of targets) out[`0x${t.toString(16)}`] = snaps.get(t)!;
writeFileSync(outPath, JSON.stringify({
  stop, cycles: m.core.cycles, instructions: m.core.instructions,
  snapshots: out,
}, null, 1));
console.log(`stop=${stop} cycles=${m.core.cycles} ` +
  targets.map((t) => `0x${t.toString(16)}:${snaps.get(t)!.length}`)
    .join(" "));
