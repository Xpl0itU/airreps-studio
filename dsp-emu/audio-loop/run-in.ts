/**
 * Task IN runner: find the real per-frame audio processing
 * path on the DSP.
 *
 * ASSUMPTION TRACK ONLY — every number here is
 * assumption-relative (dsp-emu/docs/assumption-track.md);
 * nothing in the outputs is audit evidence or a D-claim. The
 * Rust execution backend is resolved through
 * decomp/tools/xtensa-rs/xtensa_rs_host.py (fail-closed
 * admission, Task IA): any resolution/admission failure
 * throws; there is no fallback.
 *
 * The drive (xtensa-rs `in-drive`) builds IM's genuine
 * stream-open state on one core (drives::stream_path), then
 * per period runs the process entry first (all staging state
 * firmware-written, exactly as in IM) and then calls ONE
 * export with ONE argument pattern. Argument patterns are the
 * module's own observed conventions: p0 = (), p1 = (header
 * struct 0x0456C6C0), p2 = (work buffer + 16, header struct)
 * — p2 is export[2]'s observed call from the process entry.
 *
 * PLAUSIBILITY TEST (stated before driving; applied in
 * RESULTS-IN): an export is driven as a per-frame audio
 * candidate iff (a) its body or entry listing contains MAC16
 * or MAC-LDINC instructions, or (b) a zero-overhead loop
 * whose body both loads and stores, or (c) it is called from
 * the process entry's per-period path. From the `in-static`
 * characterisation: export2 meets (a)+(b)+(c), export3 meets
 * (a) (mactie.ldinc + mul.ad.hh inside a `loop` in its entry
 * listing), export5 meets (b). export0/export4/export6 meet
 * none (no MAC, no loops, <= 12 instructions); export1 meets
 * none (453 instructions, no MAC anywhere; its loops are
 * small struct fills with no loads). Driven set: {2, 3, 5}.
 *
 * COUPLING CRITERION (pre-stated in the Task IN brief,
 * operationalised here before any drive ran):
 *   copy-class store PCs = (i) PCs inside the known staging
 *     copy helper [0x0468F398, 0x0468F3D0) (IM's PCs
 *     0x0468F3B6..0x0468F3C3), or (ii) any PC whose stored
 *     values, in BOTH the white-noise and tone runs, are
 *     always verbatim members of the corresponding run's fed
 *     input word set (passthrough). All other PCs are
 *     non-copy.
 *   An (export, pattern, FE) drive is INPUT-COUPLED iff
 *   (1) its non-copy stores in the white run take >= 2
 *       distinct values, AND
 *   (2) the white-vs-tone store streams diverge at >= 1
 *       non-copy store, AND
 *   (3) stability: per-period (exportInstructions,
 *       storeCount) are identical across all 8 periods of
 *       both runs, and the divergence in (2) occurs in >= 2
 *       distinct periods.
 * The measurement is reported either way; nothing is tuned.
 *
 * Screening runs FE in {identity, a7a}; any (export, pattern)
 * coupling under a7a is extended to a7b/a7c/a7d in phase 2.
 *
 * Usage (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-in.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-in.mjs
 *   node /tmp/run-in.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/in-exports.json.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("in: crate dir not found");

const COPY_HELPER_LO = 0x0468f398;
const COPY_HELPER_HI = 0x0468f3d0;
const PERIOD = 64;

interface PeriodRec {
  period: number;
  processStatus: string;
  processInstructions: number;
  exportStatus: string;
  exportReturnValue: number | null;
  exportInstructions: number;
  feExecs: number;
  storeCount: number;
  stores: Array<[number, number, number, number]>;
  ports: number[][];
  headerAfter: number[];
  workbuf: { firstWords: number[]; nonzeroWords: number; extraNonzero: Array<[number, number]> };
}

interface DriveRun {
  experiment: string;
  fe: string;
  silence: boolean;
  exportIndex: number;
  export: number;
  pattern: string;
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

function evaluate(white: DriveRun, tone: DriveRun): Record<string, unknown> {
  const fedWords = (probeName: string): Set<number> => {
    const s = probeByName(probeName).samples.slice(0, 8 * PERIOD);
    return new Set(s.map(encodeWord));
  };
  const fedW = fedWords("white-noise");
  const fedT = fedWords("tone-1k");
  // Copy-class PCs by the verbatim-passthrough clause (ii).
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
  const nonCopy = (run: DriveRun) =>
    run.periods.map((p) => p.stores.filter((st) => !copyPcs.has(st[0])));
  const ncW = nonCopy(white);
  const ncT = nonCopy(tone);
  const distinctValues = new Set(ncW.flatMap((s) => s.map((x) => x[3]))).size;
  let divergingStores = 0;
  const divergingPeriods = new Set<number>();
  for (let pi = 0; pi < Math.min(ncW.length, ncT.length); pi++) {
    const a = ncW[pi];
    const b = ncT[pi];
    const n = Math.min(a.length, b.length);
    let div = 0;
    for (let i = 0; i < n; i++) {
      if (a[i][1] !== b[i][1] || a[i][3] !== b[i][3]) div++;
    }
    if (a.length !== b.length) div += Math.abs(a.length - b.length);
    if (div > 0) divergingPeriods.add(pi);
    divergingStores += div;
  }
  const stableShape = (run: DriveRun): boolean => {
    const k0 = `${run.periods[0].exportInstructions}/${run.periods[0].storeCount}`;
    return run.periods.every((p) => `${p.exportInstructions}/${p.storeCount}` === k0);
  };
  const stable = stableShape(white) && stableShape(tone);
  // A drive whose call does not RETURN in every period is not
  // a per-frame path measurement at all (the framework calls
  // the export once per period); disclosed in RESULTS-IN —
  // the e2/p0 smoke run (no-arg call, instruction-limit with
  // ~833k stores/period) is what forced this to be explicit.
  const allReturned = (run: DriveRun) => run.periods.every((p) => p.exportStatus === "returned");
  const coupled =
    allReturned(white) &&
    allReturned(tone) &&
    distinctValues >= 2 &&
    divergingStores >= 1 &&
    stable &&
    divergingPeriods.size >= 2;
  const statuses = (run: DriveRun) => [...new Set(run.periods.map((p) => p.exportStatus))];
  return {
    exportIndex: white.exportIndex,
    pattern: white.pattern,
    fe: white.fe,
    whiteStatus: statuses(white),
    toneStatus: statuses(tone),
    whiteInstructions: white.periods.map((p) => p.exportInstructions),
    whiteStoreCounts: white.periods.map((p) => p.storeCount),
    copyPcs: [...copyPcs].sort((a, b) => a - b),
    nonCopyStoreCountWhite: ncW.reduce((n, s) => n + s.length, 0),
    nonCopyDistinctValuesWhite: distinctValues,
    divergingNonCopyStores: divergingStores,
    divergingPeriods: [...divergingPeriods].sort((a, b) => a - b),
    stable,
    inputCoupled: coupled,
  };
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-in <segment.bin>");
  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("in: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "in-"));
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
    const statik = runBinary(binary, ["in-static", "--segment", segPath]);
    console.log("in-static done");

    const drive = (fe: string, exp: number, pattern: string, probeName: string, silence: boolean): DriveRun =>
      runBinary(binary, [
        "in-drive",
        "--segment",
        segPath,
        "--fe",
        fe,
        "--probe",
        probeFiles[probeName],
        "--periods",
        "8",
        "--export",
        String(exp),
        "--pattern",
        pattern,
        ...(silence ? ["--silence"] : []),
      ]) as DriveRun;

    const exportsDriven = [2, 3, 5];
    const patterns = ["p0", "p1", "p2"];
    const runs: Record<string, unknown> = {};
    const evaluations: Record<string, unknown>[] = [];
    const key = (fe: string, exp: number, pattern: string) => `${fe}/e${exp}/${pattern}`;
    // Keep the full store streams only for coupled or small
    // runs; for the rest keep a per-period PC histogram (the
    // criterion is computed on the full stream BEFORE this
    // compaction, inside evaluate()).
    const compact = (r: { white: DriveRun; tone: DriveRun; silence: DriveRun }, keepFull: boolean) => {
      if (keepFull) return r;
      const shrink = (run: DriveRun) => ({
        ...run,
        periods: run.periods.map((p) => {
          const hist = new Map<number, number>();
          for (const st of p.stores) hist.set(st[0], (hist.get(st[0]) ?? 0) + 1);
          return { ...p, stores: [], storePcHistogram: [...hist.entries()].sort((a, b) => a[0] - b[0]) };
        }),
      });
      return { white: shrink(r.white), tone: shrink(r.tone), silence: shrink(r.silence) };
    };
    const totalStores = (r: { white: DriveRun; tone: DriveRun; silence: DriveRun }) =>
      [r.white, r.tone, r.silence].reduce((n, run) => n + run.periods.reduce((m, p) => m + p.stores.length, 0), 0);

    for (const fe of ["identity", "a7a"]) {
      for (const exp of exportsDriven) {
        for (const pattern of patterns) {
          const r = {
            white: drive(fe, exp, pattern, "white-noise", false),
            tone: drive(fe, exp, pattern, "tone-1k", false),
            silence: drive(fe, exp, pattern, "white-noise", true),
          };
          const ev = evaluate(r.white, r.tone);
          evaluations.push(ev);
          runs[key(fe, exp, pattern)] = compact(r, Boolean(ev.inputCoupled) || totalStores(r) <= 20000);
          console.log(
            `${key(fe, exp, pattern)}: status=${JSON.stringify(ev.whiteStatus)} ins=${(ev.whiteInstructions as number[])[0]} ` +
              `stores=${(ev.whiteStoreCounts as number[])[0]} nonCopyDistinct=${ev.nonCopyDistinctValuesWhite} div=${ev.divergingNonCopyStores} coupled=${ev.inputCoupled}`,
          );
        }
      }
    }
    // Phase 2: extend any a7a coupling to the other survivors.
    const coupledKeys = evaluations.filter((e) => e.fe === "a7a" && e.inputCoupled);
    for (const ev of coupledKeys) {
      for (const fe of ["a7b", "a7c", "a7d"]) {
        const exp = ev.exportIndex as number;
        const pattern = ev.pattern as string;
        const r = {
          white: drive(fe, exp, pattern, "white-noise", false),
          tone: drive(fe, exp, pattern, "tone-1k", false),
          silence: drive(fe, exp, pattern, "white-noise", true),
        };
        const ev2 = evaluate(r.white, r.tone);
        evaluations.push(ev2);
        runs[key(fe, exp, pattern)] = compact(r, Boolean(ev2.inputCoupled) || totalStores(r) <= 20000);
        console.log(`${key(fe, exp, pattern)}: coupled=${ev2.inputCoupled} div=${ev2.divergingNonCopyStores}`);
      }
    }

    writeFileSync(
      resolve(process.cwd(), "dsp-emu/audio-loop/in-exports.json"),
      JSON.stringify(
        {
          label:
            "ASSUMPTION TRACK — export characterisation + per-export coupling drives on the genuine stream-open state (Task IN); assumption-relative only; not audit evidence; no D-claims",
          static: statik,
          runs,
          evaluations,
        },
        null,
        2,
      ) + "\n",
    );
    console.log("in outputs written");
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
