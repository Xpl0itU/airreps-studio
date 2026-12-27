/**
 * Task IM runner: the genuine stream-open drive + the coupling
 * measurement.
 *
 * ASSUMPTION TRACK ONLY — every number here is assumption-relative
 * (dsp-emu/docs/assumption-track.md); nothing in the outputs is
 * audit evidence or a D-claim. The Rust execution backend is
 * resolved through decomp/tools/xtensa-rs/xtensa_rs_host.py
 * (fail-closed admission, Task IA): any resolution/admission
 * failure throws; there is no fallback.
 *
 * The drive (xtensa-rs `im-process`, variant "genuine") runs the
 * pinned core-A recipe on ONE core — boot, anc_init, preloader
 * module-table init, region registration, the PISPLIT library
 * load completed through the firmware's own copy-descriptor
 * queue and dispatcher, stream_init — and then drives the
 * process entry on that same core, so the kernel runs on the
 * header/coefficient state the firmware itself built. The only
 * harness construction left is the stream ctx's port-pointer
 * fields (framework-assigned addresses, UNPINNED,
 * dsp-control-parameters.md §10.2), planted exactly as in the
 * pinned FN/IK recipe. No header/coefficient value is planted.
 *
 * SUCCESS CRITERION, pre-stated in the Task IM brief and applied
 * exactly as written: under at least one surviving A7 candidate,
 * the kernel's stored values are INPUT-COUPLED — distinct stored
 * values that vary when the input signal varies (two different
 * inputs -> measurably different store streams), with the
 * A5-identity control still faulting at 232 instructions.
 * "The kernel's stores" = the stores of the process entry's
 * 64-iteration MAC loop (logged PC 0x08067658, the s32i.n at
 * XIP 0x08067656), identified in the raw record by that PC and
 * the count 64/period — the same identification RESULTS-IL used.
 * The measurement is reported either way; nothing is tuned.
 *
 * A return-trap control run (harness call-frame variation only)
 * identifies the register the kernel store carries.
 *
 * Usage (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-im.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-im.mjs
 *   node /tmp/run-im.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/im-genuine-open.json.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("im: crate dir not found");

const KERNEL_PC = 0x08067658;

interface Period {
  period: number;
  status: string;
  instructions: number;
  feExecs: number;
  storeCount: number;
  stores: Array<[number, number, number, number]>;
  ports: number[][];
  headerAfter: number[];
}

interface ImRun {
  experiment: string;
  variant: string;
  fe: string;
  silence: boolean;
  trap: number | null;
  open: {
    streamInit: { status: string; instructions: number };
    workBufferGuard: number;
    headerAfterOpen: number[];
    exportsAfterOpen: number[];
  } | null;
  periods: Period[];
}

function runBinary(binary: string, args: string[]): unknown {
  const out = execFileSync(binary, args, { encoding: "utf8", maxBuffer: 1 << 28 });
  return JSON.parse(out);
}

function kernelStores(run: ImRun): Array<[number, number, number, number]> {
  return run.periods.flatMap((p) => p.stores.filter(([pc]) => pc === KERNEL_PC));
}

function streamDivergence(
  a: Array<[number, number, number, number]>,
  b: Array<[number, number, number, number]>,
): { compared: number; differing: number; firstDivergence: number | null } {
  const n = Math.min(a.length, b.length);
  let differing = 0;
  let first: number | null = null;
  for (let i = 0; i < n; i++) {
    if (a[i][1] !== b[i][1] || a[i][3] !== b[i][3]) {
      differing++;
      if (first === null) first = i;
    }
  }
  return { compared: n, differing, firstDivergence: first };
}

function wordDiffs(a: number[], b: number[]): number[] {
  const out: number[] = [];
  for (let i = 0; i < Math.min(a.length, b.length); i++) if (a[i] !== b[i]) out.push(i * 4);
  return out;
}

function coupling(fe: string, white: ImRun, tone: ImRun, silence: ImRun): Record<string, unknown> {
  const kw = kernelStores(white);
  const kt = kernelStores(tone);
  const ks = kernelStores(silence);
  const div = streamDivergence(kw, kt);
  const distinct = (s: Array<[number, number, number, number]>) => ({
    values: new Set(s.map((x) => x[3])).size,
    addresses: new Set(s.map((x) => x[1])).size,
    count: s.length,
  });
  const headerDiv = wordDiffs(
    white.periods[white.periods.length - 1].headerAfter,
    tone.periods[tone.periods.length - 1].headerAfter,
  );
  const fullDiv = streamDivergence(
    white.periods.flatMap((p) => p.stores),
    tone.periods.flatMap((p) => p.stores),
  );
  return {
    fe,
    kernelStores: { white: distinct(kw), tone: distinct(kt), silence: distinct(ks) },
    kernelStreamDivergenceWhiteVsTone: div,
    fullStoreStreamDivergenceWhiteVsTone: fullDiv,
    headerAfterFinalPeriodDifferingWords: headerDiv,
    inputCoupled: div.differing > 0,
  };
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-im <segment.bin>");
  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("im: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "im-"));
  try {
    const seg = readFileSync(segmentPath);
    const segPath = join(dir, "segment.bin");
    writeFileSync(segPath, seg);
    const probeFiles: Record<string, string> = {};
    for (const name of ["white-noise", "tone-1k"]) {
      const p = join(dir, `${name}.json`);
      writeFileSync(p, JSON.stringify(Array.from(probeByName(name).samples.slice(0, 8 * 64))));
      probeFiles[name] = p;
    }
    const run = (fe: string, variant: string, probeName: string, periods: number, extra: string[] = []): ImRun =>
      runBinary(binary, [
        "im-process", "--segment", segPath, "--fe", fe, "--probe", probeFiles[probeName],
        "--periods", String(periods), "--variant", variant, ...extra,
      ]) as ImRun;

    const genuine: Record<string, { white: ImRun; tone: ImRun; silence: ImRun }> = {};
    for (const fe of ["identity", "a7a", "a7b", "a7c", "a7d"]) {
      genuine[fe] = {
        white: run(fe, "genuine", "white-noise", 8),
        tone: run(fe, "genuine", "tone-1k", 8),
        silence: run(fe, "genuine", "white-noise", 1, ["--silence"]),
      };
      const w = genuine[fe].white;
      console.log(
        `genuine ${fe}: open streamInit=${w.open?.streamInit.status}/${w.open?.streamInit.instructions} ` +
          `period0=${w.periods[0].status}/${w.periods[0].instructions} stores=${w.periods[0].storeCount}`,
      );
    }
    const constructed: Record<string, ImRun> = {};
    for (const fe of ["identity", "a7a"]) {
      constructed[fe] = run(fe, "constructed", "white-noise", 8);
      console.log(
        `constructed ${fe}: period0=${constructed[fe].periods[0].status}/${constructed[fe].periods[0].instructions}`,
      );
    }
    const trapControl = {
      genuine: run("a7a", "genuine", "white-noise", 1, ["--trap", "0x12340000"]),
      constructed: run("a7a", "constructed", "white-noise", 1, ["--trap", "0x12340000"]),
    };
    const trapKernelValues = (r: ImRun) => [...new Set(kernelStores(r).map((s) => s[3]))];
    console.log(
      `trap control (0x12340000): genuine kernel values=${JSON.stringify(trapKernelValues(trapControl.genuine))} ` +
        `constructed=${JSON.stringify(trapKernelValues(trapControl.constructed))}`,
    );

    const couplings = ["a7a", "a7b", "a7c", "a7d"].map((fe) =>
      coupling(fe, genuine[fe].white, genuine[fe].tone, genuine[fe].silence),
    );
    for (const c of couplings) console.log(`coupling ${c.fe}: inputCoupled=${c.inputCoupled}`);

    writeFileSync(
      resolve(process.cwd(), "dsp-emu/audio-loop/im-genuine-open.json"),
      JSON.stringify(
        {
          label:
            "ASSUMPTION TRACK — genuine stream-open drive + kernel-store coupling measurement (Task IM); assumption-relative only; not audit evidence; no D-claims",
          kernelStorePc: KERNEL_PC,
          genuine,
          constructed,
          trapControl: {
            trap: 0x12340000,
            genuineKernelValues: trapKernelValues(trapControl.genuine),
            constructedKernelValues: trapKernelValues(trapControl.constructed),
            runs: trapControl,
          },
          couplings,
        },
        null,
        2,
      ) + "\n",
    );
    console.log("im outputs written");
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
