/**
 * Task IL runner: the A7 candidates of Task IK re-run under the
 * CORRECTED gate set declared in decomp/cwork/RESULTS-IL.md
 * §gates before any run of this round.
 *
 * ASSUMPTION TRACK ONLY — every number here is assumption-relative
 * (dsp-emu/docs/assumption-track.md); nothing in the outputs is
 * audit evidence or a D-claim. The Rust execution backend is
 * resolved through decomp/tools/xtensa-rs/xtensa_rs_host.py
 * (fail-closed admission, Task IA): any resolution/admission
 * failure throws; there is no fallback. Candidate implementations
 * are unchanged from Task IK (the binary's `ik-process` mode).
 * A7e is NOT re-run: its Task IK gate (i) conviction is final.
 *
 * Corrected gates, applied exactly as written in RESULTS-IL:
 *   (i)   the process entry runs past 232 instructions and
 *         completes a full frame period (the drive returns);
 *   (ii') every store of the run (all 8 periods) lands in
 *         (a) the REGIONS below (Task IK's list, reused exactly),
 *         or (b) the framework bookkeeping set: PC in BK_PCS and
 *         target inside BK_AREA (the module-table area Task IK
 *         measured, stated in RESULTS-IL before running);
 *         no (c) region was declared;
 *   (iii) 8 periods: instruction counts, store counts and store
 *         target sets identical in every period;
 *   (iv)  every captured port sample of the standard run and the
 *         silence run is finite and |x| <= 4.0 (bound stated in
 *         RESULTS-IL before running).
 *
 * Usage (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-il.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-il.mjs
 *   node /tmp/run-il.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/il-a7-gates.json.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";
import { REGIONS } from "./run-ik";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("il: crate dir not found");

/** Framework bookkeeping set (gate ii'b), from ik-a7-gates.json:
 * the four PCs' measured targets are exactly 0x045479E4 and
 * 0x04550D9C, i.e. the area [BK_LO, BK_HI). */
const BK_PCS = new Set([0x0803f4a8, 0x0803f4aa, 0x0803f558, 0x0803f55c]);
const BK_LO = 0x045479e4;
const BK_HI = 0x04550da0;
const OUT_BOUND = 4.0;
const KERNEL_PC = 0x08067658;

function regionOf(addr: number, size: number): string | null {
  for (const [name, lo, hi] of REGIONS) if (addr >= lo && addr + size <= hi) return name;
  return null;
}

function allowed(pc: number, addr: number, size: number): "region" | "bookkeeping" | null {
  if (regionOf(addr, size) !== null) return "region";
  if (BK_PCS.has(pc) && addr >= BK_LO && addr + size <= BK_HI) return "bookkeeping";
  return null;
}

interface Period {
  period: number;
  status: string;
  instructions: number;
  cycles: number;
  faultPc: number | null;
  faultAddr: number | null;
  feExecs: number;
  storeCount: number;
  stores: Array<[number, number, number, number]>;
  ports: number[][];
}

interface ProcessRun {
  experiment: string;
  fe: string;
  silence: boolean;
  periods: Period[];
  storeLogTruncated: boolean;
}

function runBinary(binary: string, args: string[]): unknown {
  const out = execFileSync(binary, args, { encoding: "utf8", maxBuffer: 1 << 28 });
  return JSON.parse(out);
}

function portStats(run: ProcessRun) {
  let maxAbs = 0;
  let finite = true;
  const nonzeroPerPort: number[][] = [];
  for (const p of run.periods) {
    const row: number[] = [];
    for (const port of p.ports) {
      let nz = 0;
      for (const v of port) {
        if (!Number.isFinite(v)) finite = false;
        if (v !== 0) nz++;
        maxAbs = Math.max(maxAbs, Math.abs(v));
      }
      row.push(nz);
    }
    nonzeroPerPort.push(row);
  }
  return { maxAbs, finite, nonzeroPerPort };
}

/** Metrics evidence: does any signal-bearing processed output
 * exist in this drive? The kernel's own stores (KERNEL_PC) and
 * the captured ports, per period. */
function kernelEvidence(run: ProcessRun) {
  return run.periods.map((p) => {
    const kv = p.stores.filter(([pc]) => pc === KERNEL_PC).map(([, , , v]) => v);
    return {
      period: p.period,
      kernelStoreCount: kv.length,
      kernelDistinctValues: [...new Set(kv)],
      kernelTargets: [...new Set(p.stores.filter(([pc]) => pc === KERNEL_PC).map(([, a]) => a))].sort((x, y) => x - y),
    };
  });
}

function evalGates(run: ProcessRun, silenceRun: ProcessRun) {
  const p0 = run.periods[0];
  const gateI = p0.status === "returned" && p0.instructions > 232;
  const gates: Record<string, unknown> = {
    i: { pass: gateI, status: p0.status, instructions: p0.instructions, faultAddr: p0.faultAddr },
  };
  if (!gateI) {
    gates.ii = { pass: false, state: "NOT_EVALUATED" };
    gates.iii = { pass: false, state: "NOT_EVALUATED" };
    gates.iv = { pass: false, state: "NOT_EVALUATED" };
    return { gates, verdict: "CONVICTED" };
  }
  // (ii') every store of every period in (a) or (b).
  const outOfSet: Array<[number, number, number, number]> = [];
  let bookkeepingCount = 0;
  for (const p of run.periods) {
    for (const s of p.stores) {
      const a = allowed(s[0], s[1], s[2]);
      if (a === null) outOfSet.push(s);
      else if (a === "bookkeeping") bookkeepingCount++;
    }
  }
  gates.ii = {
    pass: outOfSet.length === 0,
    periodsEvaluated: run.periods.length,
    totalStores: run.periods.reduce((n, p) => n + p.storeCount, 0),
    bookkeepingStores: bookkeepingCount,
    outOfSetCount: outOfSet.length,
    outOfSet: outOfSet.slice(0, 32),
  };
  // (iii) stability across the 8 periods.
  const insns = run.periods.map((p) => p.instructions);
  const counts = run.periods.map((p) => p.storeCount);
  const targetSets = run.periods.map((p) => [...new Set(p.stores.map(([, a]) => a))].sort((x, y) => x - y).join(","));
  const seqShape = run.periods.map((p) => p.stores.map(([pc, a, sz]) => `${pc}:${a}:${sz}`).join(","));
  const iiiPass =
    insns.every((v) => v === insns[0]) &&
    counts.every((v) => v === counts[0]) &&
    targetSets.every((s) => s === targetSets[0]);
  gates.iii = {
    pass: iiiPass,
    instructionsPerPeriod: insns,
    storeCountsPerPeriod: counts,
    targetSetsIdentical: targetSets.every((s) => s === targetSets[0]),
    targetSetSize: new Set(run.periods[0].stores.map(([, a]) => a)).size,
    orderedPcTargetSizeSequenceIdentical: seqShape.every((s) => s === seqShape[0]),
    allReturned: run.periods.every((p) => p.status === "returned"),
  };
  // (iv) bounded + finite port captures, standard and silence runs.
  const std = portStats(run);
  const sil = portStats(silenceRun);
  gates.iv = {
    pass: std.finite && sil.finite && std.maxAbs <= OUT_BOUND && sil.maxAbs <= OUT_BOUND,
    bound: OUT_BOUND,
    standardMaxAbsPortSample: std.maxAbs,
    standardFinite: std.finite,
    silenceStatus: silenceRun.periods[0].status,
    silenceMaxAbsPortSample: sil.maxAbs,
    silenceFinite: sil.finite,
  };
  const verdict = gates.ii.pass && gates.iii.pass && gates.iv.pass ? "SURVIVES" : "CONVICTED";
  return { gates, verdict };
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-il <segment.bin>");
  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("il: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "il-"));
  try {
    const probe = probeByName("white-noise").samples;
    const probePath = join(dir, "probe.json");
    writeFileSync(probePath, JSON.stringify(Array.from(probe.slice(0, 8 * 64))));
    const seg = readFileSync(segmentPath);
    const segPath = join(dir, "segment.bin");
    writeFileSync(segPath, seg);

    const candidates: Record<string, unknown> = {};
    for (const fe of ["a7a", "a7b", "a7c", "a7d"]) {
      const run = runBinary(binary, [
        "ik-process", "--segment", segPath, "--fe", fe, "--probe", probePath, "--periods", "8",
      ]) as ProcessRun;
      const silence = runBinary(binary, [
        "ik-process", "--segment", segPath, "--fe", fe, "--probe", probePath, "--periods", "1", "--silence",
      ]) as ProcessRun;
      const { gates, verdict } = evalGates(run, silence);
      candidates[fe] = {
        verdict,
        gates,
        kernelEvidence: kernelEvidence(run),
        portNonzero: portStats(run).nonzeroPerPort,
        run,
        silenceRun: silence,
      };
      console.log(`${fe}: ${verdict} gates=${JSON.stringify(gates)}`);
    }
    writeFileSync(
      resolve(process.cwd(), "dsp-emu/audio-loop/il-a7-gates.json"),
      JSON.stringify(
        {
          label:
            "ASSUMPTION TRACK — A7 candidates re-run under the Task IL corrected gate set (declared in decomp/cwork/RESULTS-IL.md §gates before running); assumption-relative only; not audit evidence; no D-claims",
          regions: REGIONS.map(([name, lo, hi]) => ({ name, lo, hi })),
          bookkeepingSet: { pcs: [...BK_PCS], targetArea: [BK_LO, BK_HI] },
          outBound: OUT_BOUND,
          candidates,
        },
        null,
        2,
      ) + "\n",
    );
    console.log("il outputs written");
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
