/**
 * ow_harvest.ts — OW-ENUM dynamic harvest of computed-reference targets.
 *
 * Runs the genuine integrated SoC boot — the exact configuration of
 * decomp/tools/trace-prof/cm4-boot-hist.ts (evidence NVDM area1 + area0
 * from the redacted full dump, built boot region, reconstructed
 * security registers with 0x1A3 = 0x00) — with the CM4 core's
 * ring-buffer trace (Cm4Core.startTrace, Task BI) drained after every
 * 250k-cycle chunk, and records, for every static computed-reference
 * site (ow_sites.json from ow_static_scan.py):
 *   - hit count (executions of the site PC)
 *   - the set of distinct targets actually taken, with counts
 *
 * Target determination:
 *   - BX_REG / BLX_REG: the operand register's value in the trace
 *     entry's pre-instruction register file (authoritative; immune to
 *     an exception landing between the branch and its target).
 *   - TBB / TBH / LDR_PC / MOV_PC: the PC of the next executed
 *     instruction in the drained trace (the actual successor).
 *     A pending site at a chunk boundary is resolved against the
 *     first entry of the next chunk.
 *
 * Fail-closed like cm4-boot-hist: any fault event, a halt, or a
 * trace ring that filled up (entries == capacity, i.e. drained data
 * may be incomplete) aborts with nonzero exit and NO output file.
 * Determinism: pcHist is also kept; the run must reproduce
 * trace-prof-cm4-hist.json's boot-path instruction total exactly
 * (checked by ow_merge.py against the pinned artefact, not here).
 *
 * Usage (bundle with esbuild, run from a repo-shaped root):
 *   node ow_harvest.mjs <ow_sites.json> <out.json>
 */
import { existsSync, readFileSync, writeFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Soc } from "../../../../emulator/soc";
import { parseNvdmArea, liveItem } from "../../../../emulator/nvdmParse";
import { reconstructSecurityRegisters } from "../../../../emulator/securityReconstruction";

const ROOT = process.cwd();
const CORPUS = resolve(ROOT, "..", "firmware");
const EVIDENCE = resolve(CORPUS, "evidence", "2026-12-14-ultra150");
const PKG = resolve(ROOT, "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(ROOT, "decomp", "build", "bootregion", "bootregion.bin");
const AREA1_FILE = resolve(EVIDENCE, "flash-nvdm-area_0x408000-0x428000.bin");
const FULL_IMAGE = resolve(EVIDENCE, "v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin");

const CHUNK_CYCLES = 250_000;
const RUN_CHUNKS = 260; // identical to cm4-boot-hist pass 1
const TRACE_CAP = 1_000_000;

function fail(msg: string): never {
  console.error(`ow_harvest: ABORT: ${msg}`);
  process.exit(1);
}

const [sitesPath, outPath] = process.argv.slice(2);
if (!sitesPath || !outPath) fail("usage: ow_harvest.mjs <ow_sites.json> <out.json>");
for (const f of [PKG, RAW, BUILT, AREA1_FILE, FULL_IMAGE, sitesPath]) {
  if (!existsSync(f)) fail(`missing input ${f}`);
}

interface Site { pc: number; class: string; reg_name: string | null }
const sitesDoc = JSON.parse(readFileSync(sitesPath, "utf8")) as { sites: Site[] };
const siteByPc = new Map<number, Site>();
for (const s of sitesDoc.sites) {
  if (s.class === "POP_PC") continue; // excluded universe (return idiom)
  if (!siteByPc.has(s.pc)) siteByPc.set(s.pc, s);
}
const REGIDX: Record<string, number> = {};
for (let i = 0; i <= 12; i++) REGIDX[`r${i}`] = i;
REGIDX["sp"] = 13; REGIDX["lr"] = 14;
REGIDX["ip"] = 12; REGIDX["sl"] = 10; REGIDX["fp"] = 11; // capstone aliases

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

function main(): void {
  const soc = genuineSoc();
  const core = soc.machine.core;
  core.pcHist = new Map();
  soc.boot();
  // hits: pc -> {hits, targets: Map<target,count>, firstChunk}
  const hits = new Map<number, { hits: number; targets: Map<number, number>; firstChunk: number }>();
  const seenPcs = new Set<number>();
  let lastDiscovery = -1;
  let pending: Site | null = null; // site at previous chunk's last entry
  const t0 = Date.now();
  for (let c = 0; c < RUN_CHUNKS; c++) {
    core.startTrace(TRACE_CAP);
    soc.run(CHUNK_CYCLES);
    if (soc.machine.faultEvents.length > 0) fail(`fault event: ${JSON.stringify(soc.machine.faultEvents[0])}`);
    if (core.halted) fail(`core halted: ${core.halted}`);
    const entries = core.traceEntries();
    core.stopTrace();
    if (entries.length >= TRACE_CAP) fail(`trace ring filled at chunk ${c} — drained data incomplete`);
    let newPcs = 0;
    for (const pc of core.pcHist!.keys()) if (!seenPcs.has(pc)) { seenPcs.add(pc); newPcs++; }
    if (newPcs > 0) lastDiscovery = c;
    for (let i = 0; i < entries.length; i++) {
      const e = entries[i];
      if (pending) {
        const h = hits.get(pending.pc)!;
        h.targets.set(e.pc, (h.targets.get(e.pc) ?? 0) + 1);
        pending = null;
      }
      const site = siteByPc.get(e.pc);
      if (!site) continue;
      let h = hits.get(site.pc);
      if (!h) { h = { hits: 0, targets: new Map(), firstChunk: c }; hits.set(site.pc, h); }
      h.hits++;
      if (site.class === "BX_REG" || site.class === "BLX_REG") {
        const idx = REGIDX[site.reg_name ?? ""];
        if (idx === undefined) fail(`site 0x${site.pc.toString(16)}: bad reg ${site.reg_name}`);
        const tgt = e.regs[idx] >>> 0;
        h.targets.set(tgt, (h.targets.get(tgt) ?? 0) + 1);
      } else if (i + 1 < entries.length) {
        const tgt = entries[i + 1].pc >>> 0;
        h.targets.set(tgt, (h.targets.get(tgt) ?? 0) + 1);
      } else {
        pending = site;
      }
    }
    if (c % 40 === 0) console.error(`chunk ${c}: insns ${core.instructions}, sites hit ${hits.size}`);
  }
  if (pending) fail("run ended with an unresolved pending site");
  const boundaryInsnsExpected = 21122284; // trace-prof-cm4-hist.json pinned total
  console.error(`done: insns ${core.instructions}, lastDiscovery chunk ${lastDiscovery}, ` +
    `sites hit ${hits.size}/${siteByPc.size}, ${((Date.now() - t0) / 1000).toFixed(1)}s`);
  const out: Record<string, unknown> = {
    tool: "ow_harvest (Task OW phase 2)",
    config: "genuine Ab1571Soc config of cm4-boot-hist.ts; trace ring drained per 250k-cycle chunk; 260 chunks",
    total_insns: core.instructions,
    expected_boot_path_insns: boundaryInsnsExpected,
    last_discovery_chunk: lastDiscovery,
    distinct_pcs: seenPcs.size,
    sites: {} as Record<string, unknown>,
  };
  const sm: Record<string, unknown> = {};
  for (const [pc, h] of [...hits.entries()].sort((a, b) => a[0] - b[0])) {
    const tg: Record<string, number> = {};
    for (const [t, n] of [...h.targets.entries()].sort((a, b) => a[0] - b[0])) tg["0x" + t.toString(16)] = n;
    sm["0x" + pc.toString(16)] = { class: siteByPc.get(pc)!.class, hits: h.hits, first_chunk: h.firstChunk, targets: tg };
  }
  out.sites = sm;
  writeFileSync(outPath, JSON.stringify(out));
  console.error(`wrote ${outPath}`);
}

main();
