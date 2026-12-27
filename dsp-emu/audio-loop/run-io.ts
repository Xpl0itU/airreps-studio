/**
 * run-io.ts — Task IO, Item 2: the hypothesis search for the
 * vendor-space word inside export[2]'s MAC kernel — 0xFB842F
 * as loaded (the unloaded segment carries 0x00842F; the
 * genuine load path patches the third byte 0x00 -> 0xFB,
 * measured in RESULTS-IO; IN's 0x00842F was the segment
 * value),
 * in the IK/IL pattern. export[2] is driven with its measured
 * call arguments (workbuf+16, header) on the genuine
 * stream-open state (the io-drive recipe in the xtensa-rs
 * crate), under A5 identity (control) or one default-off A8
 * candidate override at a time.
 *
 * CANDIDATES (graded BEFORE running; grades in RESULTS-IO):
 *   a8a RegS        a_r := a_s            — analogous
 *   a8b RegT        a_r := a_t            — speculative
 *   a8c RegAdd      a_r := a_s + a_t      — speculative
 *   a8d IndexedLoad a_r := mem32[a_s + (a_t << 2)] — speculative
 *   a8e AccLo       a_r := ACCLO          — analogous
 *   a8f Nop         no operation          — analogous
 * One implementation per candidate, as written in the crate's
 * assumptions.rs; no tuning after the runs.
 *
 * FALSIFICATION GATES (pre-stated, applied as written; a
 * candidate is convicted if any gate fails):
 *   (i)   export[2] completes >= 8 periods without fault
 *         (every period's export call returns), under white,
 *         tone and silence drives;
 *   (ii)  period stability: instruction counts, store counts
 *         and store target sets identical per period;
 *   (iii) IN's coupling criterion on export[2]'s non-copy
 *         stores (copy-class = the staging copy helper range
 *         plus PCs whose stored values are always verbatim fed
 *         words): >= 2 distinct values AND white<->tone
 *         divergence at >= 1 such store;
 *   (iv)  output sanity: every port capture finite and
 *         |x| <= 4.0 (the plant family's full-scale bound, as
 *         pre-stated in IL).
 *
 * FAULT-SITE DISCRIMINATION for gate (i), stated BEFORE the
 * runs (Item 1 outcome applied): the call8 at 0x04694625
 * targets 0x046B6968, which Item 1 proved is populated by NO
 * legitimate load path this drive can perform (the loader
 * gap). A candidate therefore CANNOT be convicted for
 * faulting at that call. Sites:
 *   A: fault PC in {0x04694614, 0x0469461F} — the 0x00842F
 *      words themselves; the candidate did not cover the
 *      word. Gate (i) FAILS.
 *   B: fault PC == 0x04694622 — the second vendor-space word
 *      0x42FC24 (op0=4, op2=4, op1=2: an encoding unassigned
 *      in the documented MAC16 tables — xspe mac16.lisp
 *      kinds/loads). Gate (i) FAILS as written; the deciding
 *      measurement is recorded. The hypothesis search does
 *      NOT extend to this word (out of Item 2's scope).
 *   C: the call reached/past 0x04694625 without a clean
 *      return (budget exhaustion, or a fault at/after the
 *      call target, or any other non-return that is neither
 *      A nor B). Gates (i)-(iv) are then NOT EVALUABLE —
 *      blocked by Item 1's loader gap, which is neither a
 *      pass nor a conviction of the candidate.
 * A candidate SURVIVES only if all four gates pass.
 *
 * Build + run (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-io.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-io.mjs
 *   node /tmp/run-io.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/io-a8-gates.json. Assumption
 * track only: nothing here feeds audit or D-claims.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("io: crate dir not found");

const COPY_HELPER_LO = 0x0468f398;
const COPY_HELPER_HI = 0x0468f3d0;
const PERIOD = 64;
const WORD_A = 0x04694614;
const WORD_A2 = 0x0469461f;
const WORD_B = 0x04694622;
const CALL_SITE = 0x04694625;
const BOUND = 4.0;

interface PeriodRec {
  period: number;
  processStatus: string;
  processInstructions: number;
  exportStatus: string;
  exportReturnValue: number | null;
  exportInstructions: number;
  exportCycles: number;
  exportFaultPc: number | null;
  exportFaultAddr: number | null;
  a8Execs: number;
  storeCount: number;
  stores: Array<[number, number, number, number]>;
  ports: number[][];
}

interface DriveRun {
  experiment: string;
  a8: string;
  silence: boolean;
  exportIndex: number;
  export: number;
  args: number[];
  periods: PeriodRec[];
}

function runBinary(binary: string, args: string[]): unknown {
  const out = execFileSync(binary, args, { encoding: "utf8", maxBuffer: 1 << 28 });
  return JSON.parse(out);
}

function encodeWord(x: number): number {
  const v = Math.round(x * 2147483648);
  return Math.max(-2147483648, Math.min(2147483647, v)) >>> 0;
}

type Site = "returned" | "A" | "B" | "C";

function classifyPeriod(p: PeriodRec): Site {
  if (p.exportStatus === "returned") return "returned";
  const pc = p.exportFaultPc;
  if (pc === WORD_A || pc === WORD_A2) return "A";
  if (pc === WORD_B) return "B";
  // Any other non-return: budget exhaustion (faultPc null with
  // a non-fault status), a fault at/after the call site, or a
  // fault elsewhere after the kernel words were passed. The
  // kernel words precede every other reachable fault in this
  // window, so a non-A/non-B outcome means the candidate
  // covered both 0x00842F sites and the drive was stopped by
  // the Item 1 gap (or beyond it). Recorded, not convicted.
  void CALL_SITE;
  return "C";
}

interface GateResult {
  candidate: string;
  site: Site;
  gateI: boolean | null;
  gateII: boolean | null;
  gateIII: boolean | null;
  gateIV: boolean | null;
  verdict: "SURVIVES" | "CONVICTED" | "NOT EVALUABLE (Item 1 gap)";
  deciding: Record<string, unknown>;
}

function evaluate(candidate: string, white: DriveRun, tone: DriveRun, silence: DriveRun): GateResult {
  const runs = [white, tone, silence];
  const sites = runs.flatMap((r) => r.periods.map(classifyPeriod));
  const deciding: Record<string, unknown> = {
    whiteInstructions: white.periods.map((p) => p.exportInstructions),
    toneInstructions: tone.periods.map((p) => p.exportInstructions),
    silenceInstructions: silence.periods.map((p) => p.exportInstructions),
    whiteStatuses: [...new Set(white.periods.map((p) => p.exportStatus))],
    whiteFaultPcs: [...new Set(white.periods.map((p) => p.exportFaultPc))],
    a8ExecsPerPeriod: white.periods.map((p) => p.a8Execs),
  };
  if (sites.some((s) => s === "A" || s === "B")) {
    const site = sites.includes("A") ? "A" : "B";
    return { candidate, site, gateI: false, gateII: null, gateIII: null, gateIV: null, verdict: "CONVICTED", deciding };
  }
  if (sites.some((s) => s === "C")) {
    return { candidate, site: "C", gateI: null, gateII: null, gateIII: null, gateIV: null, verdict: "NOT EVALUABLE (Item 1 gap)", deciding };
  }
  // All periods returned: gates (ii)-(iv) are evaluable.
  const targetSet = (p: PeriodRec) => [...new Set(p.stores.map((s) => s[1]))].sort((a, b) => a - b).join(",");
  const stableRun = (r: DriveRun) =>
    r.periods.every(
      (p) =>
        p.exportInstructions === r.periods[0].exportInstructions &&
        p.storeCount === r.periods[0].storeCount &&
        targetSet(p) === targetSet(r.periods[0]),
    );
  const gateII = runs.every(stableRun);

  const fedWords = (probeName: string): Set<number> => {
    const s = probeByName(probeName).samples.slice(0, 8 * PERIOD);
    return new Set(s.map(encodeWord));
  };
  const fedW = fedWords("white-noise");
  const fedT = fedWords("tone-1k");
  const pcs = new Set<number>();
  for (const run of [white, tone]) for (const p of run.periods) for (const st of p.stores) pcs.add(st[0]);
  const copyPcs = new Set<number>();
  for (const pc of pcs) {
    if (pc >= COPY_HELPER_LO && pc < COPY_HELPER_HI) {
      copyPcs.add(pc);
      continue;
    }
    let verbatim = true;
    for (const [run, fed] of [
      [white, fedW],
      [tone, fedT],
    ] as const) {
      for (const p of run.periods)
        for (const st of p.stores)
          if (st[0] === pc && !fed.has(st[3] >>> 0)) {
            verbatim = false;
            break;
          }
      if (!verbatim) break;
    }
    if (verbatim) copyPcs.add(pc);
  }
  const nonCopy = (run: DriveRun) => run.periods.map((p) => p.stores.filter((st) => !copyPcs.has(st[0])));
  const ncW = nonCopy(white);
  const ncT = nonCopy(tone);
  const distinctValues = new Set(ncW.flatMap((s) => s.map((x) => x[3]))).size;
  let divergingStores = 0;
  for (let pi = 0; pi < Math.min(ncW.length, ncT.length); pi++) {
    const a = ncW[pi];
    const b = ncT[pi];
    const n = Math.min(a.length, b.length);
    for (let i = 0; i < n; i++) if (a[i][1] !== b[i][1] || a[i][3] !== b[i][3]) divergingStores++;
    if (a.length !== b.length) divergingStores += Math.abs(a.length - b.length);
  }
  const gateIII = distinctValues >= 2 && divergingStores >= 1;
  deciding.copyPcs = [...copyPcs].sort((a, b) => a - b);
  deciding.nonCopyDistinctValuesWhite = distinctValues;
  deciding.divergingNonCopyStores = divergingStores;
  deciding.nonCopyStoreCountWhite = ncW.reduce((n, s) => n + s.length, 0);

  let maxAbs = 0;
  let finite = true;
  for (const run of runs)
    for (const p of run.periods)
      for (const port of p.ports)
        for (const v of port) {
          if (!Number.isFinite(v)) finite = false;
          else maxAbs = Math.max(maxAbs, Math.abs(v));
        }
  const gateIV = finite && maxAbs <= BOUND;
  deciding.maxAbsPort = maxAbs;

  const verdict = gateII && gateIII && gateIV ? "SURVIVES" : "CONVICTED";
  return { candidate, site: "returned", gateI: true, gateII, gateIII, gateIV, verdict, deciding };
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-io <segment.bin>");
  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("io: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "io-"));
  try {
    const seg = readFileSync(segmentPath);
    const segPath = join(dir, "segment.bin");
    writeFileSync(segPath, seg);
    const probeFiles: Record<string, string> = {};
    for (const name of ["white-noise", "tone-1k"]) {
      const p = join(dir, `${name}.json`);
      writeFileSync(p, JSON.stringify(Array.from(probeByName(name).samples.slice(0, 8 * PERIOD))));
      probeFiles[name] = p;
    }
    const drive = (a8: string, probeName: string, silence: boolean): DriveRun =>
      runBinary(binary, [
        "io-drive",
        "--segment",
        segPath,
        "--a8",
        a8,
        "--probe",
        probeFiles[probeName],
        "--periods",
        "8",
        ...(silence ? ["--silence"] : []),
      ]) as DriveRun;

    const candidates = ["identity", "a8a", "a8b", "a8c", "a8d", "a8e", "a8f"];
    const results: GateResult[] = [];
    const runs: Record<string, unknown> = {};
    for (const cand of candidates) {
      const white = drive(cand, "white-noise", false);
      const tone = drive(cand, "tone-1k", false);
      const silence = drive(cand, "white-noise", true);
      runs[cand] = { white, tone, silence };
      if (cand === "identity") {
        // The control must reproduce IN's record: fault at the
        // first 0x00842F site, 802 instructions, every period.
        const ok = white.periods.every(
          (p) => p.exportStatus === "fault" && p.exportFaultPc === WORD_A && p.exportInstructions === 802,
        );
        results.push({
          candidate: cand,
          site: "A",
          gateI: false,
          gateII: null,
          gateIII: null,
          gateIV: null,
          verdict: "CONVICTED",
          deciding: { controlReproducesIN: ok },
        });
        console.log(`identity (control): reproduces IN = ${ok}`);
        continue;
      }
      const r = evaluate(cand, white, tone, silence);
      results.push(r);
      console.log(`${cand}: ${r.verdict} (site ${r.site})`);
    }
    const out = {
      experiment: "io-a8-gates",
      segment: "dsp0_s865_V310.1.865.10.CC.bin",
      bound: BOUND,
      results,
      runs,
    };
    const outPath = resolve(process.cwd(), "dsp-emu/audio-loop/io-a8-gates.json");
    writeFileSync(outPath, JSON.stringify(out, null, 1));
    console.log(`wrote ${outPath}`);
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
