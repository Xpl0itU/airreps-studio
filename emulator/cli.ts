#!/usr/bin/env node
/**
 * Local AB1571AM firmware emulator — command line.
 *
 *   node emulator/cli.ts --pkg <fota.bin> --raw <unpacked.raw> [--cycles N]
 *                        [--break 0xADDR] [--clock HZ] [--json]
 *                        [--synthetic-factory-state] [--erased-boot-region]
 *
 * Boot mode runs the MAPPED boot configuration by default: the
 * source-built boot region (decomp/tools/bootregion_build.py
 * output, decomp/build/bootregion/bootregion.bin) is mapped at
 * flash phys [0, 0x14000) via setBootRegion(), and every report
 * declares this as `bootRegion`. --erased-boot-region is the
 * explicit opt-in to the erased configuration (flash phys
 * [0, 0x14000) reads as erased flash), the reference
 * configuration of the pre-wiring endpoint.
 *   node emulator/cli.ts --bench crc8|nvdm_cksum|scatter_copy|siv|all
 *                        [--pkg ... --raw ...] [--raw150 ...]
 *
 * Boot mode loads a verified package+image (bad header SHA, bad segment
 * SHA, wrong chip and size mismatches are rejected before any execution —
 * the same rejections the verified loader path performs), resets the core
 * at the firmware-proven CM4 entry (0x081CA000, SP 0x04030000) and runs
 * until the cycle budget, a breakpoint, a reset request, a fault, or a
 * detected spin. The report includes cycle/time accounting, fault events,
 * and the first-touch MMIO list — the honest "peripheral wall" when boot
 * stalls on hardware this build does not model yet.
 *
 * Bench mode runs the sample benchmarks from bench/bench.ts on THIS
 * emulator (function-level, faults throw).
 *
 * Node >= 22 runs this .ts directly (type stripping); only erasable
 * TypeScript syntax is used in the CLI/bench path.
 */
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine, BootRejected } from "./machine";
import { Ab1571Soc } from "./soc";
import { benchCrc8, benchNvdmCksum, benchScatterCopy, benchSiv, formatBench, DEFAULT_CLOCK_HZ } from "./bench/bench";

function arg(name: string): string | null {
  const i = process.argv.indexOf(`--${name}`);
  return i >= 0 && i + 1 < process.argv.length ? process.argv[i + 1] : null;
}
function flag(name: string): boolean {
  return process.argv.includes(`--${name}`);
}

function corpusDefault(file: string): string {
  return resolve(process.cwd(), "..", "firmware", file);
}

function main(): number {
  const clockHz = arg("clock") ? Number(arg("clock")) : DEFAULT_CLOCK_HZ;
  const bench = arg("bench");
  if (bench) {
    const rawPath = arg("raw") ?? corpusDefault("unpacked_V310.1.865.10_fota.bin.raw");
    const raw = new Uint8Array(readFileSync(rawPath));
    const results = [];
    if (bench === "crc8" || bench === "all") results.push(benchCrc8(raw, clockHz));
    if (bench === "nvdm_cksum" || bench === "all") results.push(benchNvdmCksum(raw, clockHz));
    if (bench === "scatter_copy" || bench === "all") results.push(benchScatterCopy(raw, clockHz));
    if (bench === "siv" || bench === "all") {
      const segPath = arg("raw150") ?? resolve(process.cwd(), "..", "mp-build", "cm4_865_v150.bin");
      const seg = new Uint8Array(readFileSync(segPath));
      const flat = new Uint8Array(raw.length);
      flat.set(raw);
      flat.set(seg, 0xa8000); // CM4 segment offset within the raw image
      results.push(benchSiv(flat, clockHz));
    }
    if (flag("json")) console.log(JSON.stringify(results, null, 2));
    else for (const r of results) console.log(formatBench(r));
    return results.every((r) => r.verified) ? 0 : 1;
  }

  const pkgPath = arg("pkg") ?? resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
  const rawPath = arg("raw") ?? corpusDefault("unpacked_V310.1.865.10_fota.bin.raw");
  const cycles = arg("cycles") ? Number(arg("cycles")) : 50_000_000;
  const breakAt = arg("break") ? Number(arg("break")) : null;

  if (flag("soc")) {
    // Integrated SoC mode: one image in, both cores up (timing-model §8).
    const soc = new Ab1571Soc();
    try {
      soc.loadImage(new Uint8Array(readFileSync(pkgPath)), new Uint8Array(readFileSync(rawPath)));
    } catch (e) {
      console.error(`LOAD FAILED: ${e instanceof Error ? e.message : String(e)}`);
      return 2;
    }
    soc.boot();
    const rep = soc.run(cycles);
    console.log(`soc stop reason : ${rep.reason} after ${rep.quanta} quanta`);
    console.log(`cm4             : cycles=${rep.cm4.cycles} instr=${rep.cm4.instructions} pc=0x${rep.cm4.pc.toString(16)} halted=${rep.cm4.halted}`);
    console.log(`dsp0            : cycles=${rep.dsp.cycles} released=${rep.dspReleased} halted=${rep.dsp.halted}`);
    console.log(`modelled time   : ${rep.modelledMicroseconds.toFixed(1)} µs (master base: CM4 @ ${soc.clockTree.cm4Hz / 1e6} MHz, DSP @ ${soc.clockTree.dspHz / 1e6} MHz)`);
    console.log(`ipc events      : ${rep.ipcEvents}`);
    for (const ev of soc.dsp.events.slice(0, 10)) {
      console.log(`  ipc: msg0=0x${ev.msg0.toString(16)} posted@cm4 ${ev.cm4Cycle} serviced@dsp ${ev.dspCycleServiced} deadlineMet=${ev.deadlineMet}`);
    }
    return 0;
  }

  const m = new Ab1571Machine();
  try {
    m.loadImage(new Uint8Array(readFileSync(pkgPath)), new Uint8Array(readFileSync(rawPath)));
  } catch (e) {
    if (e instanceof BootRejected) { console.error(`BOOT REJECTED: ${e.message}`); return 2; }
    console.error(`LOAD FAILED: ${e instanceof Error ? e.message : String(e)}`);
    return 2;
  }
  // Boot configuration (declared in the report as bootRegion):
  // mapped source-built registry by default; erased only as the
  // explicit opt-in. A missing build output is a hard stop, not
  // a silent fall back to the erased configuration.
  let bootRegion: string;
  if (flag("erased-boot-region")) {
    bootRegion = "erased (opt-in --erased-boot-region: flash phys [0, 0x14000) reads as erased flash)";
  } else {
    const brPath = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
    if (!existsSync(brPath)) {
      console.error(`BOOT REGION MISSING: ${brPath} — run decomp/tools/bootregion_build.py first (the mapped boot configuration is the declared default; use --erased-boot-region to opt into the erased configuration explicitly)`);
      return 2;
    }
    m.setBootRegion(new Uint8Array(readFileSync(brPath)));
    bootRegion = "mapped (source-built boot region at flash phys [0, 0x14000): decomp/build/bootregion/bootregion.bin)";
  }
  if (flag("synthetic-factory-state")) {
    // Exploration only: invented security-register contents so
    // the boot can pass the factory-config reader's wall. Any
    // trajectory from this run is NOT evidence about the
    // genuine boot (Task BO, docs/fault-model.md).
    m.useSyntheticFactoryState();
    console.error("WARNING: --synthetic-factory-state is ON: security registers hold invented bytes; this run's trajectory is exploratory, not evidence.");
  }
  m.boot();
  let reason: string;
  if (breakAt !== null) {
    const end = m.core.cycles + cycles;
    reason = "budget";
    while (m.core.cycles < end) {
      if (m.core.pc === breakAt) { reason = "breakpoint"; break; }
      if (m.core.halted) { reason = m.core.halted; break; }
      if (m.resetRequested) { reason = "reset"; break; }
      const before = m.core.cycles;
      m.core.step();
      void before;
      if (m.core.lockup) { reason = "fault"; break; }
    }
  } else {
    reason = m.runCycles(cycles);
  }
  const c = m.core;
  const report = {
    bootRegion,
    syntheticFactoryState: m.syntheticFactoryState,
    reason,
    cycles: c.cycles,
    instructions: c.instructions,
    microsecondsAtClock: (c.cycles / clockHz) * 1e6,
    clockHz,
    pc: `0x${c.pc.toString(16)}`,
    sp: `0x${c.sp.toString(16)}`,
    ipsr: c.ipsr,
    faultInfo: c.faultInfo,
    faultEvents: m.faultEvents.slice(0, 20),
    mmioFirstTouch: m.mmioSummary().slice(0, 60).map((e) => ({ addr: `0x${e.addr.toString(16)}`, count: e.count, write: e.write })),
    dspMailboxWrites: m.dspEvents.length,
  };
  if (flag("json")) console.log(JSON.stringify(report, null, 2));
  else {
    if (report.syntheticFactoryState) console.log(`factory state: SYNTHETIC (exploration only — not genuine, not evidence)`);
    console.log(`boot region : ${report.bootRegion}`);
    console.log(`stop reason : ${report.reason}`);
    console.log(`cycles      : ${report.cycles}  instructions: ${report.instructions}`);
    console.log(`modelled    : ${report.microsecondsAtClock.toFixed(1)} µs at ${clockHz / 1e6} MHz`);
    console.log(`pc/sp/ipsr  : ${report.pc} / ${report.sp} / ${report.ipsr}`);
    if (report.faultInfo) console.log(`fault       : ${report.faultInfo}`);
    for (const f of report.faultEvents.slice(0, 10)) console.log(`  fault ev  : exc=${f.exc} addr=0x${f.addr.toString(16)} pc=${f.pc !== undefined ? "0x" + f.pc.toString(16) : "?"} @cycle ${f.cycle}: ${f.info}`);
    console.log(`mmio touched: ${m.mmioSummary().length} distinct registers; first-touch order:`);
    for (const e of report.mmioFirstTouch.slice(0, 30)) console.log(`  ${e.addr} (${e.write ? "w" : "r"} x${e.count})`);
    console.log(`dsp mailbox writes: ${report.dspMailboxWrites}`);
  }
  return 0;
}

process.exit(main());
