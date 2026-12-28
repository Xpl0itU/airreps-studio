/**
 * run-ip.ts — Task IP: measure the vendor wall's full extent
 * in export[2], then — only if it is small — one stacked
 * hypothesis search under the coupling gate.
 *
 * PART 1 (always runs): the census (crate mode `ip-census`).
 * Every undecodable/vendor word in export[2]'s 797-byte body
 * and in the whole vivid DSO text, decoded by the core's own
 * decoder on the genuine stream-open state (loaded bytes,
 * never the unloaded segment), plus the executed path measured
 * from the IN/IO drive traces' recipe (identity + A8a drives,
 * per-period PC histograms unioned with the fault PCs).
 *
 * PART 2 (runs ONLY if the census finds <= 4 distinct
 * undecodable words on export[2]'s executed path before the
 * Item-1 call site): a stacked search. Word 1 (0xFB842F) keeps
 * its chartered A8 candidate set (RESULTS-IO, graded there).
 * Word 2 (0x42FC24) gets the A9 set, graded BEFORE running in
 * the crate's assumptions.rs: a9a UMUL.DA.LH.LDINC (analogous —
 * the documented MAC16 row completed with its own kind for
 * the op1 slot), a9b Nop (analogous — vendor-word precedent).
 * Classes eliminated before running, on the documented slot
 * assignments: signed MUL in the op1 slot (MUL is op1 4..=7),
 * MULS in the slot (op1 12..=15), LDINC-only (no documented op
 * performs the load without the multiply), register-move (the
 * op0=4 row has no move member). Stacks = 6 A8 x 2 A9 = 12,
 * at the pre-stated cap; word 2's candidates are evaluated
 * only on top of word 1's survivors (all six A8 candidates
 * pass both word-1 sites and reach word 2 — RESULTS-IO).
 *
 * ITEM-1 HANDLING (stated BEFORE the runs): the call8 at
 * 0x04694625 targets vivid base + 0x149C8, which no legitimate
 * load places (RESULTS-IO Item 1). The drive therefore stops
 * each period AT the call site (crate stop_pc; the call is
 * never executed). A period that reaches the call site has
 * passed every vendor word on the path; faulting AT the call
 * cannot occur and cannot convict. The gates are evaluated on
 * the call-truncated period, which is the whole of export[2]
 * that any legitimately constructed drive can execute.
 *
 * FALSIFICATION GATES (pre-stated, applied as written; a stack
 * is convicted if any evaluable gate fails):
 *   (i)   >= 8 periods complete without fault at any vendor
 *         word, under white, tone and silence: every period
 *         ends stopped at the call site (or returned);
 *   (ii)  period stability: instruction counts, store counts
 *         and store target sets identical per period;
 *   (iii) IN's coupling criterion on export[2]'s non-copy
 *         stores (copy-class = the staging copy helper range
 *         plus PCs whose stored values are always verbatim fed
 *         words): >= 2 distinct values AND white<->tone
 *         divergence at >= 1 such store;
 *   (iv)  output sanity: every port capture finite and
 *         |x| <= 4.0 (the plant family's full-scale bound, as
 *         pre-stated in IL/IO).
 * One implementation per candidate; no tuning; no partial
 * credit.
 *
 * Build + run (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-ip.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-ip.mjs
 *   node /tmp/run-ip.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/ip-census.json and (when Part 2
 * runs) ip-stacked-gates.json. Assumption track only: nothing
 * here feeds audit or D-claims.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("ip: crate dir not found");

const COPY_HELPER_LO = 0x0468f398;
const COPY_HELPER_HI = 0x0468f3d0;
const PERIOD = 64;
const WORD_A = 0x04694614;
const WORD_A2 = 0x0469461f;
const WORD_B = 0x04694622;
const BOUND = 4.0;
const BRANCH_LIMIT = 4;
const STACK_LIMIT = 12;

interface CensusSite {
  addr: number;
  raw: number;
  size: number;
  name: string;
  class: string;
}
interface CensusScope {
  visitedInsns: number;
  sites: CensusSite[];
  distinctValues: number[];
  distinctUndecodableValues: number[];
  undecodableSites: number;
  decodeErrors: number[];
}
interface Census {
  experiment: string;
  exports: number[];
  textBase: number;
  textLen: number;
  export2: CensusScope;
  export2Sweep: CensusScope;
  dso: CensusScope;
  dsoSweep: CensusScope;
  path: {
    identity: { status: string; faultPc: number | null; instructions: number; pcCount: number; textStores: number };
    a8a: { status: string; faultPc: number | null; instructions: number; pcCount: number; textStores: number };
    pcCount: number;
    sites: CensusSite[];
    distinctUndecodableValues: number[];
    undecodableSites: number;
  };
}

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
  a9Execs: number;
  storeCount: number;
  stores: Array<[number, number, number, number]>;
  ports: number[][];
}

interface DriveRun {
  experiment: string;
  a8: string;
  a9: string;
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
  // The fed set must contain the words the drive actually fed.
  // Two construction defects in this runner's first evaluation
  // (inherited verbatim from run-io.ts, where gate (iii) was
  // never reached) broke that, and are corrected here:
  // (1) probeByName(...).samples is a Float32Array, and
  //     TypedArray.map coerces the callback's return values to
  //     float32 — encoded words above 2^24 lost their low bits,
  //     so almost no stored word could ever match the set.
  //     fedWords below therefore maps over Array.from(...).
  // (2) the crate's feeder (ik::encode_sample) rounds half away
  //     from zero, where Math.round rounds half toward
  //     +infinity; the two differ on exact .5 ties — exactly
  //     one white-noise sample in 512 hits one (fed word
  //     0xFFB85802), and with Math.round here that one word
  //     alone kept the staging-copy PC out of the copy class.
  // With Math.round + TypedArray.map the staging-copy PC
  // escaped the copy class entirely and gate (iii) reported a
  // spurious pass (512 "diverging" staging stores); the
  // corrected evaluation is disclosed in RESULTS-IP beside the
  // first one. No verdict changes: gate (ii) convicts every
  // stack under either evaluation.
  const v = Math.sign(x) * Math.round(Math.abs(x * 2147483648));
  return Math.max(-2147483648, Math.min(2147483647, v)) >>> 0;
}

type Site = "call" | "returned" | "A" | "B" | "other" | "limit";

function classifyPeriod(p: PeriodRec): Site {
  if (p.exportStatus === "stopped") return "call";
  if (p.exportStatus === "returned") return "returned";
  if (p.exportStatus === "instruction-limit") return "limit";
  const pc = p.exportFaultPc;
  if (pc === WORD_A || pc === WORD_A2) return "A";
  if (pc === WORD_B) return "B";
  return "other";
}

interface GateResult {
  stack: string;
  a8: string;
  a9: string;
  sites: Site[];
  gateI: boolean | null;
  gateII: boolean | null;
  gateIII: boolean | null;
  gateIV: boolean | null;
  verdict: "SURVIVES" | "CONVICTED";
  deciding: Record<string, unknown>;
}

function evaluate(stack: string, a8: string, a9: string, white: DriveRun, tone: DriveRun, silence: DriveRun): GateResult {
  const runs = [white, tone, silence];
  const sites = runs.flatMap((r) => r.periods.map(classifyPeriod));
  const deciding: Record<string, unknown> = {
    whiteInstructions: white.periods.map((p) => p.exportInstructions),
    whiteStatuses: [...new Set(white.periods.map((p) => p.exportStatus))],
    whiteFaultPcs: [...new Set(white.periods.map((p) => p.exportFaultPc))],
    a8ExecsPerPeriod: white.periods.map((p) => p.a8Execs),
    a9ExecsPerPeriod: white.periods.map((p) => p.a9Execs),
  };
  const gateI = sites.every((s) => s === "call" || s === "returned");
  if (!gateI) {
    return { stack, a8, a9, sites, gateI, gateII: null, gateIII: null, gateIV: null, verdict: "CONVICTED", deciding };
  }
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
    return new Set(Array.from(s).map(encodeWord));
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
  // The diverging stores themselves, for the report.
  const divDetail: Array<[number, number, number, number]> = [];
  for (let pi = 0; pi < Math.min(ncW.length, ncT.length); pi++) {
    const a = ncW[pi];
    const b = ncT[pi];
    const n = Math.min(a.length, b.length);
    for (let i = 0; i < n; i++)
      if ((a[i][1] !== b[i][1] || a[i][3] !== b[i][3]) && divDetail.length < 16)
        divDetail.push([a[i][0], a[i][1], a[i][3], b[i][3]]);
  }
  deciding.divergingDetail = divDetail;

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
  return { stack, a8, a9, sites, gateI, gateII, gateIII, gateIV, verdict, deciding };
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-ip <segment.bin>");
  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("ip: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "ip-"));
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

    // ---- Part 1: census (always runs)
    const census = runBinary(binary, ["ip-census", "--segment", segPath, "--probe", probeFiles["white-noise"]]) as Census;
    const censusPath = resolve(process.cwd(), "dsp-emu/audio-loop/ip-census.json");
    writeFileSync(censusPath, JSON.stringify(census, null, 1));
    const pathDistinct = census.path.distinctUndecodableValues.length;
    console.log(
      `census: export2 undecodable distinct=${census.export2.distinctUndecodableValues.length} (sites ${census.export2.undecodableSites}), ` +
        `dso undecodable distinct=${census.dso.distinctUndecodableValues.length} (sites ${census.dso.undecodableSites}), ` +
        `path undecodable distinct=${pathDistinct} (sites ${census.path.undecodableSites})`,
    );
    console.log(`wrote ${censusPath}`);

    // ---- Part 2 branch decision, from the census number
    if (pathDistinct > BRANCH_LIMIT) {
      console.log(`part 2 does NOT run: ${pathDistinct} distinct undecodable words on the executed path > ${BRANCH_LIMIT}`);
      return;
    }
    const a8Set = ["a8a", "a8b", "a8c", "a8d", "a8e", "a8f"];
    const a9Set = ["a9a", "a9b"];
    const stacks: Array<[string, string]> = [];
    for (const a8 of a8Set) for (const a9 of a9Set) stacks.push([a8, a9]);
    if (stacks.length > STACK_LIMIT) {
      console.log(`part 2 does NOT run: stack space ${stacks.length} > ${STACK_LIMIT}`);
      const out = { experiment: "ip-stacked-gates", branch: "stack-explosion", stackCount: stacks.length, stacks, results: [] };
      writeFileSync(resolve(process.cwd(), "dsp-emu/audio-loop/ip-stacked-gates.json"), JSON.stringify(out, null, 1));
      return;
    }
    console.log(`part 2 runs: ${pathDistinct} <= ${BRANCH_LIMIT} distinct on path; ${stacks.length} stacks`);

    const drive = (a8: string, a9: string, probeName: string, silence: boolean): DriveRun =>
      runBinary(binary, [
        "ip-drive",
        "--segment",
        segPath,
        "--a8",
        a8,
        "--a9",
        a9,
        "--probe",
        probeFiles[probeName],
        "--periods",
        "8",
        ...(silence ? ["--silence"] : []),
      ]) as DriveRun;

    // Identity control: must reproduce IN/IO exactly (fault at
    // word 1, 802 instructions, every period).
    const control = drive("identity", "identity", "white-noise", false);
    const controlOk = control.periods.every(
      (p) => p.exportStatus === "fault" && p.exportFaultPc === WORD_A && p.exportInstructions === 802,
    );
    console.log(`identity control reproduces IN/IO: ${controlOk}`);
    if (!controlOk) throw new Error("ip: identity control failed — drive recipe broken, stacks not run");

    const results: GateResult[] = [];
    const runs: Record<string, unknown> = { control };
    for (const [a8, a9] of stacks) {
      const white = drive(a8, a9, "white-noise", false);
      const tone = drive(a8, a9, "tone-1k", false);
      const silence = drive(a8, a9, "white-noise", true);
      const name = `${a8}+${a9}`;
      runs[name] = { white, tone, silence };
      const r = evaluate(name, a8, a9, white, tone, silence);
      results.push(r);
      console.log(`${name}: ${r.verdict} (I=${r.gateI} II=${r.gateII} III=${r.gateIII} IV=${r.gateIV})`);
    }
    const out = {
      experiment: "ip-stacked-gates",
      segment: "dsp0_s865_V310.1.865.10.CC.bin",
      bound: BOUND,
      branchDistinctOnPath: pathDistinct,
      controlReproducesIN: controlOk,
      results,
      runs,
    };
    const outPath = resolve(process.cwd(), "dsp-emu/audio-loop/ip-stacked-gates.json");
    writeFileSync(outPath, JSON.stringify(out, null, 1));
    console.log(`wrote ${outPath}`);
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
