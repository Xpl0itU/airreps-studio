#!/usr/bin/env node
/**
 * nb_real_trace — Task NB-A diagnostic: on the genuine
 * SoC trajectory, at a selected entry hit of a target,
 * keep running the REAL emulator and measure how many
 * instructions the function actually takes to return
 * (PC == entry LR), and the exit register state. Tells a
 * pair-model spin (model artefact) apart from a genuinely
 * long execution (cap question).
 *
 *   vite-node emulator/nb_real_trace.ts \
 *       --target 0x081e672c --hit-cycle 34280006
 */
import { readFileSync } from "node:fs";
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
const target = parseInt(arg("target")!, 16) >>> 0;
const hitCycle = Number(arg("hit-cycle")!);
const maxExtra = arg("max-extra") ? Number(arg("max-extra")) : 5000000;

const area1 = new Uint8Array(readFileSync(resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin")));
const full = new Uint8Array(readFileSync(resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin")));
const recs = parseNvdmArea(area1);
const items = new Map<string, Uint8Array>();
for (const id of ["2000", "2016", "2017", "2018", "201C", "201D", "201E"]) {
  items.set(id, liveItem(recs, "AB15", id)!);
}
const regs = reconstructSecurityRegisters(items);
regs[0x1a3] = 0x00;
const soc = new Ab1571Soc();
soc.loadImage(new Uint8Array(readFileSync(resolve(ROOT, "public", "firmware", "V310.1.865.10_fota.bin"))),
              new Uint8Array(readFileSync(resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw"))));
soc.machine.setBootRegion(new Uint8Array(readFileSync(resolve(ROOT, "decomp", "build", "bootregion", "bootregion.bin"))));
soc.machine.setNvdmArea(area1);
soc.machine.setNvdmArea0(full.slice(0x7f0000, 0x800000));
soc.machine.setSecurityRegisters(regs);
soc.boot();
const core = soc.machine.core;
const CHUNK = 250000;
while (core.cycles + CHUNK <= hitCycle) soc.run(CHUNK);
while (core.cycles + 1024 <= hitCycle) soc.run(1024);
while (!((core.pc >>> 0) === target && core.cycles >= hitCycle - 2)) {
  soc.machine.runCycles(1);
  if (core.cycles > hitCycle + 4) { console.log("replay missed the hit"); process.exit(1); }
}
const lr = core.lr >>> 0;
const insns0 = core.instructions;
const cycles0 = core.cycles;
console.log(`at entry: cycle=${cycles0} lr=0x${lr.toString(16)} sp=0x${(core.sp >>> 0).toString(16)}`);
let extra = 0;
const path: string[] = [];
let lastPc = -1;
while (extra < maxExtra) {
  const pc = core.pc >>> 0;
  if (pc !== lastPc) { path.push(`0x${pc.toString(16)}`); lastPc = pc; }
  soc.machine.runCycles(1);
  extra = core.instructions - insns0;
  if ((core.pc >>> 0) === (lr & ~1) || (core.pc >>> 0) === lr) {
    console.log(`RETURNED after ${extra} insns: r0=0x${(core.r[0] >>> 0).toString(16)}`);
    console.log("path:", path.join(" "));
    process.exit(0);
  }
  if (core.halted || soc.machine.resetRequested) {
    console.log(`stopped after ${extra} insns`);
    console.log("path:", path.join(" "));
    process.exit(0);
  }
}
console.log(`did NOT return within ${maxExtra} insns; pc=0x${(core.pc >>> 0).toString(16)}`);
