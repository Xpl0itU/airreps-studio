#!/usr/bin/env node
/**
 * PU Phase 2 Q1 probe 3: execution counts + first-hit registers for
 * the registration cluster around flash 0x081CEE8C (the placed
 * record), 0x081CEEA4 (register-range function whose prologue the
 * placed form overruns), 0x081CEF04 (its wrapper), 0x081CEE50
 * (chunk helper), stock .10 vs v7 Artefact A, mapped boot.
 * Usage: vite-node --config decomp/cwork/pu/p2-q1/vite.config.ts \
 *   decomp/cwork/pu/p2-q1/probe3.ts <stock|v7> <cycles>
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "../../../../emulator/machine.ts";

const which = process.argv[2];
const cycles = Number(process.argv[3] ?? 8_000_000);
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

const PCS = [0x081cee8c, 0x081ceea4, 0x081cef04, 0x081cee50, 0x081ceed4, 0x081ceeea];
for (const pc of PCS) m.addBreak(pc, 16);
m.boot();
const reason = m.runCycles(cycles);
const out: Record<string, unknown> = {
  which, reason, cycles: m.core.cycles, instructions: m.core.instructions,
  faultEvents: m.faultEvents.slice(0, 5), counts: {}, firstHits: {},
};
for (const pc of PCS) {
  (out.counts as Record<string, number>)["0x" + pc.toString(16)] = m.breakCount(pc);
  (out.firstHits as Record<string, unknown>)["0x" + pc.toString(16)] =
    m.breakHits.filter((h) => h.pc === pc).slice(0, 4).map((h) => ({
      cycle: h.cycle, insns: h.instructions,
      r0: h.regs[0] >>> 0, r1: h.regs[1] >>> 0, r2: h.regs[2] >>> 0, r3: h.regs[3] >>> 0,
      lr: h.regs[14] >>> 0, sp: h.regs[13] >>> 0,
    }));
}
console.log(JSON.stringify(out, null, 1));
