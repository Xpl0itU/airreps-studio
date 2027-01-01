#!/usr/bin/env node
/**
 * P2-Q2 trace driver: run the mapped boot leg in chunks, stop at the
 * first fault event, and dump the ring-buffer trace tail (the last
 * instructions before the fault, with pre-execution register state),
 * plus breakpoint hits at 0x240 and a watch on reads of [0, 0x14000)
 * in the XIP alias [0x08000000, 0x08014000).
 *
 * Usage (from the pu-wt repo root, via vite-node):
 *   vite-node decomp/cwork/pu/p2-q2/trace_transfer.ts <pkg> <raw> <out.json> [chunkCycles] [maxCycles]
 */
import { readFileSync, writeFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "../../../../emulator/machine";

const [pkgPath, rawPath, outPath, chunkArg, maxArg, warmArg] = process.argv.slice(2);
const chunk = chunkArg ? Number(chunkArg) : 1000;
const maxCycles = maxArg ? Number(maxArg) : 8_000_000;
const warmCycles = warmArg ? Number(warmArg) : 0;

const m = new Ab1571Machine();
m.loadImage(new Uint8Array(readFileSync(pkgPath)), new Uint8Array(readFileSync(rawPath)));
const brPath = process.env.BOOTREGION_BIN ?? resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
m.setBootRegion(new Uint8Array(readFileSync(brPath)));
m.boot();
// Every execution at 0x240 (a transfer literally targeting 0x240 lands
// here as core.pc 0x240; serviced by runCycles before the step).
m.addBreak(0x240, 16);
for (const s of (process.env.EXTRA_BREAKS ?? "").split(",")) {
  if (s.trim()) m.addBreak(Number(s.trim()), 64);
}

let reason = "budget";
if (warmCycles > 0) {
  // Untraced warm-up to just before the fault window.
  reason = m.runCycles(warmCycles);
  console.log(`warmup done: cycles=${m.core.cycles} insns=${m.core.instructions} faults=${m.faultEvents.length} breaks@0x240=${m.breakHits.length}`);
}
m.core.startTrace(65536);
while (m.core.cycles < maxCycles) {
  reason = m.runCycles(chunk);
  if (m.faultEvents.length > 0) break;
  if (m.core.halted) break;
}

const entries = m.core.traceEntries();
const tail = entries.slice(-8192).map((e) => ({
  insn: e.insn,
  pc: `0x${e.pc.toString(16)}`,
  hw: `0x${e.hw.toString(16).padStart(8, "0")}`,
  regs: e.regs.map((r) => `0x${(r >>> 0).toString(16)}`),
}));
const out = {
  pkg: pkgPath,
  faultEvents: m.faultEvents,
  stopReason: reason,
  cycles: m.core.cycles,
  instructions: m.core.instructions,
  endPc: `0x${m.core.pc.toString(16)}`,
  ipsr: m.core.ipsr,
  breakHits240: m.breakHits,
  breakCounts: Object.fromEntries(
    [0x240, ...(process.env.EXTRA_BREAKS ?? "").split(",").filter((s) => s.trim()).map((s) => Number(s.trim()))]
      .map((a) => [`0x${a.toString(16)}`, m.breakCount(a)]),
  ),
  watchHitsBootRegionReads: m.watchHits.length,
  watchCountBootRegionReads: m.watchCount(0x08000000, 0x08014000),
  traceTail: tail,
};
writeFileSync(outPath, JSON.stringify(out, null, 1));
console.log(`faults=${m.faultEvents.length} cycles=${m.core.cycles} insns=${m.core.instructions} endPc=${out.endPc} ipsr=${m.core.ipsr} breaks@0x240=${m.breakHits.length} bootRegionReads=${out.watchCountBootRegionReads}`);
for (const f of m.faultEvents) console.log(`  fault: cycle=${f.cycle} exc=${f.exc} addr=0x${f.addr.toString(16)} pc=0x${(f.pc ?? 0).toString(16)} ${f.info}`);
