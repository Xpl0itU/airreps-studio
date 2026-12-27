/**
 * cm4-boot-hist.ts — CM4 boot-path PC histogram generator
 * (Task ID, trace-prof). Runs the honest integrated SoC boot
 * — the exact genuine configuration of emulator/d1Closure
 * .test.ts (evidence NVDM area 1 + area 0 from the redacted
 * full dump, the built boot region, reconstructed security
 * registers with 0x1A3 = 0x00) — with the CM4 core's pcHist
 * facility on, and writes the boot-path histogram as JSON.
 *
 * Boot-path boundary: the run proceeds in fixed cycle
 * chunks for a fixed chunk count. The boot path ends at
 * the last chunk that discovers a previously-unseen PC;
 * everything after it must be a trailing suffix of
 * zero-discovery chunks (the periodic service loop only
 * revisits code — measured: discovery ends near chunk
 * 185, and the suffix to chunk 260 is ~7M instructions of
 * pure revisiting). A suffix shorter than the stated
 * minimum, any fault event, or a halt aborts with a
 * nonzero exit and NO output file (fail-closed:
 * trace-prof never sees an unverified trace).
 *
 * Pass 2 replays the identical chunk sequence on a fresh
 * SoC with machine breakpoints on the three hottest ledger
 * function entries from pass 1. The replay must land on
 * exactly the same instruction count (determinism proof),
 * and the break counts — an independent counter in the
 * same run — are written into the output for trace-prof
 * to check against the histogram.
 *
 * Usage (from the repo root, bundled with esbuild):
 *   node cm4-boot-hist.mjs <out.json>
 */
import { existsSync, readFileSync, writeFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Soc } from "../../../emulator/soc";
import { parseNvdmArea, liveItem } from "../../../emulator/nvdmParse";
import { reconstructSecurityRegisters } from "../../../emulator/securityReconstruction";

const ROOT = process.cwd();
const CORPUS = resolve(ROOT, "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG = resolve(ROOT, "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(ROOT, "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");
const LEDGER = resolve(ROOT, "decomp", "ledger.json");

const CHUNK_CYCLES = 250_000;
const RUN_CHUNKS = 260; // fixed pass-1 length (65M cycles)
const MIN_SUFFIX_CHUNKS = 40; // trailing zero-discovery chunks required
const MIN_SUFFIX_INSNS = 5_000_000;

function fail(msg: string): never {
  console.error(`cm4-boot-hist: ABORT: ${msg}`);
  process.exit(1);
}

for (const f of [PKG, RAW, BUILT, AREA1_FILE, FULL_IMAGE, LEDGER]) {
  if (!existsSync(f)) fail(`missing input ${f}`);
}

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
  soc.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  soc.machine.setBootRegion(new Uint8Array(readFileSync(BUILT)));
  soc.machine.setNvdmArea(area1);
  soc.machine.setNvdmArea0(full.slice(0x7f0000, 0x800000));
  soc.machine.setSecurityRegisters(regs);
  return soc;
}

interface ChunkInfo {
  insns: number;
  newPcs: number;
  distinctPcs: number;
}

/** Run pass 1; returns the boundary snapshot + metadata. */
function pass1(): {
  boundaryHist: Map<number, number>;
  boundaryInsns: number;
  boundaryChunk: number; // number of chunks in the boot path
  idlePcs: number[];
  chunks: ChunkInfo[];
} {
  const soc = genuineSoc();
  const core = soc.machine.core;
  core.pcHist = new Map();
  soc.boot();
  let prev = new Map<number, number>();
  let prevInsns = 0;
  const chunks: ChunkInfo[] = [];
  const snaps: Map<number, number>[] = [];
  let lastDiscovery = -1;
  for (let c = 0; c < RUN_CHUNKS; c++) {
    soc.run(CHUNK_CYCLES);
    if (soc.machine.faultEvents.length > 0) {
      fail(`fault event during boot: ${JSON.stringify(soc.machine.faultEvents[0])}`);
    }
    if (core.halted) fail(`core halted during boot: ${core.halted}`);
    const cur = core.pcHist;
    let newPcs = 0;
    for (const pc of cur.keys()) if (!prev.has(pc)) newPcs++;
    chunks.push({ insns: core.instructions - prevInsns, newPcs, distinctPcs: cur.size });
    if (newPcs > 0) lastDiscovery = c;
    snaps.push(new Map(cur));
    prev = snaps[c];
    prevInsns = core.instructions;
    if (c % 40 === 0) {
      console.error(
        `chunk ${c}: insns total ${core.instructions}, distinct PCs ${cur.size}, new ${newPcs}`
      );
    }
  }
  if (lastDiscovery < 0) fail("no discovery at all — boot did not run");
  const suffixChunks = RUN_CHUNKS - 1 - lastDiscovery;
  const suffixInsns = chunks.slice(lastDiscovery + 1).reduce((a, ch) => a + ch.insns, 0);
  if (suffixChunks < MIN_SUFFIX_CHUNKS || suffixInsns < MIN_SUFFIX_INSNS) {
    fail(
      `zero-discovery suffix too short (${suffixChunks} chunks, ${suffixInsns} insns) — boot may not have settled; refusing to emit`
    );
  }
  const boundaryInsns = chunks.slice(0, lastDiscovery + 1).reduce((a, ch) => a + ch.insns, 0);
  return {
    boundaryHist: snaps[lastDiscovery],
    boundaryInsns,
    boundaryChunk: lastDiscovery + 1,
    idlePcs: [...snaps[RUN_CHUNKS - 1].keys()],
    chunks,
  };
}

function topEntries(hist: Map<number, number>, n: number): number[] {
  const led = JSON.parse(readFileSync(LEDGER, "utf8")) as Record<
    string,
    { address: number; size: number }
  >;
  const ranges = Object.values(led)
    .filter((r) => r.size > 0)
    .map((r) => [r.address, r.address + r.size] as [number, number])
    .sort((a, b) => a[0] - b[0]);
  const per = new Map<number, number>();
  for (const [pc, cnt] of hist) {
    let lo = 0,
      hi = ranges.length - 1,
      hit = -1;
    while (lo <= hi) {
      const mid = (lo + hi) >> 1;
      if (ranges[mid][0] <= pc) {
        hit = mid;
        lo = mid + 1;
      } else hi = mid - 1;
    }
    if (hit >= 0 && pc < ranges[hit][1]) {
      per.set(ranges[hit][0], (per.get(ranges[hit][0]) ?? 0) + cnt);
    }
  }
  return [...per.entries()]
    .sort((a, b) => b[1] - a[1])
    .slice(0, n)
    .map(([a]) => a);
}

function main(): void {
  const outPath = process.argv[2];
  if (!outPath) fail("usage: cm4-boot-hist.mjs <out.json>");
  const t0 = Date.now();
  const p1 = pass1();
  console.error(
    `pass1: boot path ${p1.boundaryInsns} insns over ${p1.boundaryChunk} chunks (${((Date.now() - t0) / 1000).toFixed(1)}s)`
  );
  const entries = topEntries(p1.boundaryHist, 3);
  console.error(`pass1: top ledger entries ${entries.map((a) => "0x" + a.toString(16)).join(", ")}`);

  // Pass 2: deterministic replay with breakpoints.
  const soc = genuineSoc();
  const core = soc.machine.core;
  core.pcHist = new Map();
  for (const e of entries) soc.machine.addBreak(e, Number.MAX_SAFE_INTEGER);
  soc.boot();
  for (let c = 0; c < p1.boundaryChunk; c++) {
    soc.run(CHUNK_CYCLES);
    if (soc.machine.faultEvents.length > 0) fail("pass2: fault event during replay");
    if (core.halted) fail(`pass2: core halted during replay: ${core.halted}`);
  }
  if (core.instructions !== p1.boundaryInsns) {
    fail(
      `pass2: replay landed on ${core.instructions} insns, pass1 boundary is ${p1.boundaryInsns} — non-deterministic trajectory, refusing to emit`
    );
  }
  const breakChecks = entries.map((e) => ({
    pc: "0x" + e.toString(16),
    break_count: soc.machine.breakCount(e),
  }));
  console.error(
    `pass2: replay exact; breaks ${breakChecks.map((b) => `${b.pc}=${b.break_count}`).join(", ")}`
  );

  const pcs: Record<string, number> = {};
  for (const [pc, n] of [...p1.boundaryHist.entries()].sort((a, b) => a[0] - b[0])) {
    pcs["0x" + pc.toString(16)] = n;
  }
  const out = {
    tool: "cm4-boot-hist (Task ID)",
    config:
      "Ab1571Soc genuine config of emulator/d1Closure.test.ts: evidence NVDM area1 + area0 (redacted full dump), built boot region, reconstructed security registers, 0x1A3=0x00; pcHist facility (cm4.ts, Task ID)",
    total_insns: p1.boundaryInsns,
    boot_path_insns: p1.boundaryInsns,
    idle: {
      boot_path_chunks: p1.boundaryChunk,
      chunk_cycles: CHUNK_CYCLES,
      settle_rule:
        "boot path = chunks up to and including the last chunk that discovers a previously-unseen PC; the remaining fixed run (260 chunks) must be a zero-discovery suffix of >=40 chunks and >=5M insns (the periodic service loop only revisits code)",
      run_distinct_pcs: p1.idlePcs.length,
    },
    break_checks: breakChecks,
    pcs,
  };
  writeFileSync(outPath, JSON.stringify(out));
  console.error(`wrote ${outPath} (${((Date.now() - t0) / 1000).toFixed(1)}s total)`);
}

main();
