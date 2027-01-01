#!/usr/bin/env node
/**
 * PU Phase 2 Q1 probe: capture every entry to the RAM2 table-walk
 * function at 0x14200CB8 (and the final walk iterations at its load
 * 0x14200CDC) on a mapped boot, for stock .10 and v7 Artefact A.
 * Usage: vite-node decomp/cwork/pu/p2-q1/probe.ts <stock|v7> <cycles>
 * Output: JSON on stdout (summary + entry hits + tail hits).
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "../../../../emulator/machine.ts";

const which = process.argv[2];
const cycles = Number(process.argv[3] ?? 50_000_000);
const ROOT = resolve(process.cwd());
const PKGS: Record<string, [string, string]> = {
  stock: [
    resolve(ROOT, "..", "firmware", "V310.1.865.10_fota.bin"),
    resolve(ROOT, "..", "firmware", "unpacked_V310.1.865.10_fota.bin.raw"),
  ],
  v7: [
    resolve(ROOT, "..", "jv4-wt", "public", "firmware", "custom", "V310.1.865.10_custom_fota.bin"),
    resolve(ROOT, "decomp", "cwork", "pu", "p2-q1", "v7a.raw"),
  ],
};
const [pkgPath, rawPath] = PKGS[which];
const m = new Ab1571Machine();
m.loadImage(new Uint8Array(readFileSync(pkgPath)), new Uint8Array(readFileSync(rawPath)));
m.setBootRegion(new Uint8Array(readFileSync(resolve(ROOT, "decomp", "build", "bootregion", "bootregion.bin"))));

const ENTRY = 0x14200cb8, LOAD = 0x14200cdc;
m.addBreak(ENTRY, 100000);
// Final iterations only: walker pointer r3 within the last 0x1000 of RAM2.
m.addBreak(LOAD, 100000, (c) => (c.r[3] >>> 0) >= 0x142bf000);
// Any read touching the top page of modelled RAM2 (mapped reads only;
// the faulting read itself is unmapped and lands in faultEvents).
const topWatch = m.addWatch(0x142bf000, 0x142c0000, { reads: true, writes: false, limit: 64 });

m.boot();
const reason = m.runCycles(cycles);

function word(addr: number): number {
  try { return m.read(addr, 4).value >>> 0; } catch { return -1; }
}
const entries = m.breakHits.filter((h) => h.pc === ENTRY).map((h) => {
  const r0 = h.regs[0] >>> 0, r1 = h.regs[1] >>> 0;
  const tbl = word(r0 + 20);
  const table: number[] = [];
  if (tbl > 0) for (let i = 0; i < 16; i++) table.push(word(tbl + i * 4));
  return {
    cycle: h.cycle, insns: h.instructions, r0, r1, lr: h.regs[14] >>> 0, sp: h.regs[13] >>> 0,
    struct: [word(r0), word(r0 + 4), word(r0 + 8), word(r0 + 12), word(r0 + 16), tbl],
    table,
  };
});
const tails = m.breakHits.filter((h) => h.pc === LOAD).map((h) => ({
  cycle: h.cycle, insns: h.instructions,
  r0: h.regs[0] >>> 0, r1: h.regs[1] >>> 0, r2: h.regs[2] >>> 0, r3: h.regs[3] >>> 0,
  r4: h.regs[4] >>> 0, r5: h.regs[5] >>> 0, r6: h.regs[6] >>> 0, lr: h.regs[14] >>> 0,
}));
console.log(JSON.stringify({
  which, reason, cycles: m.core.cycles, instructions: m.core.instructions,
  pc: "0x" + m.core.pc.toString(16), ipsr: m.core.ipsr,
  faultEvents: m.faultEvents.slice(0, 5),
  entryCount: m.breakCount(ENTRY), tailCount: m.breakCount(LOAD),
  topWatchCount: topWatch.count,
  topWatchHits: m.watchHits.slice(0, 10),
  entries, tails,
}, null, 1));
