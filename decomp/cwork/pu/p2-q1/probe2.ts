#!/usr/bin/env node
/**
 * PU Phase 2 Q1 probe 2: who writes the walker table entry 0 at
 * 0x1420963C, and who calls the caller function at 0x14200CE4 with
 * what arguments — stock .10 vs v7 Artefact A, mapped boot.
 * Usage: vite-node --config decomp/cwork/pu/p2-q1/vite.config.ts \
 *   decomp/cwork/pu/p2-q1/probe2.ts <stock|v7> <cycles>
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "../../../../emulator/machine.ts";

const which = process.argv[2];
const cycles = Number(process.argv[3] ?? 28_000_000);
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

const CE4 = 0x14200ce4;
m.addBreak(CE4, 100000);
const tblWatch = m.addWatch(0x1420963c, 0x14209644, { reads: false, writes: true, limit: 256 });
// Also watch the whole first 0x40 bytes of the table for any writer.
const tblWatch2 = m.addWatch(0x1420963c, 0x1420967c, { reads: false, writes: true, limit: 256 });

m.boot();
const reason = m.runCycles(cycles);

const ce4 = m.breakHits.filter((h) => h.pc === CE4).map((h) => ({
  cycle: h.cycle, insns: h.instructions,
  r0: h.regs[0] >>> 0, r1: h.regs[1] >>> 0, r2: h.regs[2] >>> 0,
  lr: h.regs[14] >>> 0, sp: h.regs[13] >>> 0,
}));
console.log(JSON.stringify({
  which, reason, cycles: m.core.cycles, instructions: m.core.instructions,
  faultEvents: m.faultEvents.slice(0, 5),
  ce4Count: m.breakCount(CE4), ce4,
  tblEntry0Writes: tblWatch.count,
  tblWrites: tblWatch2.count,
  watchHits: m.watchHits,
}, null, 1));
