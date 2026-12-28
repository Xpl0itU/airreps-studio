/**
 * run-iq.ts — Task IQ: the audio hunt's final measurement round.
 *
 * PART 1 (from RESULTS-IP's raw data, no new drives): gate (ii)
 * re-evaluated under the corrected criterion stated in the IQ
 * charter BEFORE this analysis was written: store target sets
 * are stable iff identical across periods UP TO the measured
 * rotation — each period's copy-destination block (the staging
 * copy's targets, PC 0x046945C2) translated back to period 0's
 * base. Rotation formula (IP's measurement, verified against
 * the raw JSON here per stack/drive/period): period 0 base
 * 0x04563B00; period p >= 1 base 0x04563400 + 0x100*(p-1); the
 * block is 64 word targets. Any target not explained by
 * identity-or-rotation is unexplained; a run passes iff every
 * period has 0 unexplained targets and instruction/store
 * counts are constant.
 *
 * PART 2 (new drives): the buffer-content measurement no
 * round has run. export[2] is driven call-truncated (IP's
 * stop_pc handling) on the genuine stream-open state under
 * A8a+A9a and A8f+A9a (the charter's primary stacks), x
 * {white noise, 1 kHz tone, silence} x 8 periods. After each
 * period the crate captures three regions, PRE-STATED here
 * from IP's data before driving:
 *   WB       [0x04563020, +0x969D)  the work buffer at its
 *            firmware-required size (export[4], RESULTS-IN)
 *   HDR      [0x0456C6C0, +0x500)   the header struct span
 *   STACKWIN [0x045FEFD0, +0x10)    around the prologue's
 *            stack store slot 0x045FEFD4
 * The KERNEL-WRITTEN region K is the set of non-copy store
 * targets in ip-stacked-gates.json (derived from that file
 * below, not assumed): the kernel store at WB+0x10, the
 * counter at WB+0x1C, the stack slot at STACKWIN+4. The
 * staging-copy span for period p is [B_p, B_p+0x100) with
 * B_p as in Part 1.
 *
 * CRITERION (pre-stated, applied as written): buffer coupling
 * holds iff in K, EXCLUDING any address inside period p's
 * copy span, the captured contents diverge between white and
 * tone for >= 1 period, AND the divergence is not
 * passthrough. PASSTHROUGH TEST: a diverging word is
 * passthrough iff the white value is a verbatim fed word of
 * the white run AND the tone value is a verbatim fed word of
 * the tone run (fed sets = the runs' encoded probe words,
 * run-ip.ts's corrected encodeWord) — a fed word read into a
 * pointer/value slot (the A8d artefact class) is passthrough,
 * not processing. SILENCE NULL EXPECTATION (stated before
 * driving): every writer of K measured by IP is
 * input-independent except through a fed word, and neither
 * primary stack is in the fed-word class, so silence is
 * expected to equal white and tone on all of K; deviations
 * are reported as measured. A full-region (WB+HDR+STACKWIN
 * minus copy span) white<->tone divergence map is also
 * recorded as context, with the same passthrough
 * classification; the criterion itself turns on K only.
 *
 * Recipe validation: each iq-drive's store stream must equal
 * IP's recorded store stream for the same stack/input period
 * by period, or this runner throws — the capture machinery
 * must not have changed the drive.
 *
 * Build + run (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-iq.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-iq.mjs
 *   node /tmp/run-iq.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/iq-results.json. Assumption track
 * only: nothing here feeds audit or D-claims.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("iq: crate dir not found");

const COPY_PC = 0x046945c2;
const PERIOD = 64;
const WB = 0x04563020;
const HDR = 0x0456c6c0;
const STACKWIN = 0x045fefd0;

const copyBase = (p: number): number => (p === 0 ? 0x04563b00 : 0x04563400 + 0x100 * (p - 1));
const inCopySpan = (addr: number, p: number): boolean => addr >= copyBase(p) && addr < copyBase(p) + 0x100;

function encodeWord(x: number): number {
  // run-ip.ts's corrected encoder (the crate feeder's rounding:
  // half away from zero; no TypedArray.map float32 coercion).
  const v = Math.sign(x) * Math.round(Math.abs(x * 2147483648));
  return Math.max(-2147483648, Math.min(2147483647, v)) >>> 0;
}

interface IpPeriod {
  period: number;
  exportInstructions: number;
  storeCount: number;
  stores: Array<[number, number, number, number]>;
}
interface IpRun {
  periods: IpPeriod[];
}
interface IpFile {
  runs: Record<string, { white: IpRun; tone: IpRun; silence: IpRun } | IpRun>;
  results: Array<{ stack: string; gateII: boolean }>;
}

interface IqPeriod {
  period: number;
  processStatus: string;
  exportStatus: string;
  exportInstructions: number;
  a8Execs: number;
  a9Execs: number;
  storeCount: number;
  stores: Array<[number, number, number, number]>;
  wb: number[];
  hdr: number[];
  stackwin: number[];
}
interface IqRun {
  a8: string;
  a9: string;
  silence: boolean;
  wbBase: number;
  wbLen: number;
  hdrBase: number;
  hdrLen: number;
  stackwinBase: number;
  stackwinLen: number;
  periods: IqPeriod[];
}

function runBinary(binary: string, args: string[]): unknown {
  const out = execFileSync(binary, args, { encoding: "utf8", maxBuffer: 1 << 28 });
  return JSON.parse(out);
}

/* ---------------------------------------------------------- */
/* Part 1 — corrected gate (ii) from IP's raw data            */
/* ---------------------------------------------------------- */

function part1(ip: IpFile) {
  const stacks: Record<string, unknown> = {};
  let allPass = true;
  for (const [name, drives] of Object.entries(ip.runs)) {
    if (name === "control") continue;
    const perDrive: Record<string, unknown> = {};
    let stackPass = true;
    for (const drv of ["white", "tone", "silence"] as const) {
      const run = (drives as { white: IpRun; tone: IpRun; silence: IpRun })[drv];
      // Verify the rotation formula on the copy PC's targets.
      let formulaOk = true;
      for (const p of run.periods) {
        const ct = [...new Set(p.stores.filter((s) => s[0] === COPY_PC).map((s) => s[1]))].sort((a, b) => a - b);
        const want: number[] = [];
        for (let i = 0; i < 64; i++) want.push(copyBase(p.period) + 4 * i);
        if (JSON.stringify(ct) !== JSON.stringify(want)) formulaOk = false;
      }
      const corrected = run.periods.map((p) => {
        const s = new Set<number>();
        for (const st of p.stores) {
          let t = st[1];
          if (inCopySpan(t, p.period)) t = t - copyBase(p.period) + copyBase(0);
          s.add(t);
        }
        return s;
      });
      const unexplained = corrected.map((s) => {
        let n = 0;
        for (const t of s) if (!corrected[0].has(t)) n++;
        for (const t of corrected[0]) if (!s.has(t)) n++;
        return n;
      });
      const insConst = run.periods.every((p) => p.exportInstructions === run.periods[0].exportInstructions);
      const storeConst = run.periods.every((p) => p.storeCount === run.periods[0].storeCount);
      const pass = formulaOk && unexplained.every((u) => u === 0) && insConst && storeConst;
      if (!pass) stackPass = false;
      perDrive[drv] = {
        formulaOk,
        instructions: run.periods[0].exportInstructions,
        storeCount: run.periods[0].storeCount,
        correctedSetSize: corrected[0].size,
        unexplainedPerPeriod: unexplained,
        pass,
      };
    }
    stacks[name] = { drives: perDrive, pass: stackPass };
    if (!stackPass) allPass = false;
  }
  return { stacks, allPass };
}

function kernelTargets(ip: IpFile): number[] {
  const set = new Set<number>();
  for (const [name, drives] of Object.entries(ip.runs)) {
    if (name === "control") continue;
    for (const drv of ["white", "tone", "silence"] as const) {
      const run = (drives as { white: IpRun; tone: IpRun; silence: IpRun })[drv];
      for (const p of run.periods) for (const st of p.stores) if (st[0] !== COPY_PC) set.add(st[1]);
    }
  }
  return [...set].sort((a, b) => a - b);
}

/* ---------------------------------------------------------- */
/* Part 2 — buffer-content coupling                           */
/* ---------------------------------------------------------- */

function wordAt(run: IqRun, p: number, addr: number): number | null {
  const regs: Array<[number, number[]]> = [
    [run.wbBase, run.periods[p].wb],
    [run.hdrBase, run.periods[p].hdr],
    [run.stackwinBase, run.periods[p].stackwin],
  ];
  for (const [base, words] of regs) {
    if (addr >= base && addr < base + words.length * 4 && (addr - base) % 4 === 0) return words[(addr - base) / 4];
  }
  return null;
}

function regionOf(run: IqRun, addr: number): string {
  if (addr >= run.wbBase && addr < run.wbBase + run.wbLen) return `wb+0x${(addr - run.wbBase).toString(16)}`;
  if (addr >= run.hdrBase && addr < run.hdrBase + run.hdrLen) return `hdr+0x${(addr - run.hdrBase).toString(16)}`;
  if (addr >= run.stackwinBase && addr < run.stackwinBase + run.stackwinLen)
    return `stackwin+0x${(addr - run.stackwinBase).toString(16)}`;
  return "outside-captures";
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-iq <segment.bin>");
  const ip = JSON.parse(readFileSync(resolve(process.cwd(), "dsp-emu/audio-loop/ip-stacked-gates.json"), "utf8")) as IpFile;

  const p1 = part1(ip);
  console.log(`part 1: corrected gate (ii) all-pass = ${p1.allPass}`);
  for (const [name, s] of Object.entries(p1.stacks)) console.log(`  ${name}: ${(s as { pass: boolean }).pass}`);

  const K = kernelTargets(ip);
  console.log(`kernel-written region K (non-copy targets): ${K.map((a) => "0x" + a.toString(16)).join(", ")}`);

  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("iq: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "iq-"));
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
    const fedSet = (name: string): Set<number> =>
      new Set(Array.from(probeByName(name).samples.slice(0, 8 * PERIOD)).map(encodeWord));
    const fedW = fedSet("white-noise");
    const fedT = fedSet("tone-1k");

    const drive = (a8: string, a9: string, probeName: string, silence: boolean): IqRun =>
      runBinary(binary, [
        "iq-drive",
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
      ]) as IqRun;

    const stacks: Array<[string, string]> = [
      ["a8a", "a9a"],
      ["a8f", "a9a"],
    ];
    const part2: Record<string, unknown> = {};
    for (const [a8, a9] of stacks) {
      const name = `${a8}+${a9}`;
      const white = drive(a8, a9, "white-noise", false);
      const tone = drive(a8, a9, "tone-1k", false);
      const silence = drive(a8, a9, "white-noise", true);

      // Recipe validation against IP's recorded store streams.
      const ipRuns = ip.runs[name] as unknown as { white: IpRun; tone: IpRun; silence: IpRun };
      for (const [drv, run] of [
        ["white", white],
        ["tone", tone],
        ["silence", silence],
      ] as const) {
        const ref = ipRuns[drv];
        for (let p = 0; p < 8; p++) {
          if (
            run.periods[p].exportInstructions !== ref.periods[p].exportInstructions ||
            JSON.stringify(run.periods[p].stores) !== JSON.stringify(ref.periods[p].stores)
          )
            throw new Error(`iq: store stream mismatch vs IP at ${name}/${drv}/period ${p} — recipe changed, results void`);
        }
      }
      console.log(`${name}: store streams identical to IP's raw record (recipe validation pass)`);

      // K-region divergence map.
      const kMap: Array<Record<string, unknown>> = [];
      let genuineCoupling = false;
      for (const addr of K) {
        for (let p = 0; p < 8; p++) {
          if (inCopySpan(addr, p)) continue;
          const w = wordAt(white, p, addr);
          const t = wordAt(tone, p, addr);
          const s = wordAt(silence, p, addr);
          if (w === null || t === null || s === null) {
            kMap.push({ addr, region: regionOf(white, addr), period: p, captured: false });
            continue;
          }
          if (w === t) continue;
          const passthrough = fedW.has(w) && fedT.has(t);
          if (!passthrough) genuineCoupling = true;
          kMap.push({
            addr,
            region: regionOf(white, addr),
            period: p,
            white: w,
            tone: t,
            silence: s,
            silenceEqualsWhite: s === w,
            silenceEqualsTone: s === t,
            passthrough,
            class: passthrough ? "passthrough (fed-verbatim pair)" : "genuine (not fed-verbatim)",
          });
        }
      }

      // Full-region context map: every diverging word outside
      // the period's copy span, classified the same way.
      const fullMap: Array<Record<string, unknown>> = [];
      let fullCount = 0;
      for (let p = 0; p < 8; p++) {
        const regs: Array<[string, number, number[], number[], number[]]> = [
          ["wb", white.wbBase, white.periods[p].wb, tone.periods[p].wb, silence.periods[p].wb],
          ["hdr", white.hdrBase, white.periods[p].hdr, tone.periods[p].hdr, silence.periods[p].hdr],
          ["stackwin", white.stackwinBase, white.periods[p].stackwin, tone.periods[p].stackwin, silence.periods[p].stackwin],
        ];
        for (const [rname, base, ww, tw, sw] of regs) {
          for (let i = 0; i < ww.length; i++) {
            const addr = base + 4 * i;
            if (inCopySpan(addr, p)) continue;
            if (ww[i] === tw[i]) continue;
            fullCount++;
            const passthrough = fedW.has(ww[i]) && fedT.has(tw[i]);
            fullMap.push({
              region: `${rname}+0x${(4 * i).toString(16)}`,
              addr,
              period: p,
              white: ww[i],
              tone: tw[i],
              silence: sw[i],
              passthrough,
            });
          }
        }
      }

      part2[name] = {
        runs: { white, tone, silence },
        kernelRegion: K,
        kDivergences: kMap,
        genuineCoupling,
        fullRegionDivergingWords: fullCount,
        fullRegionMap: fullMap,
      };
      console.log(
        `${name}: K divergences=${kMap.length} genuineCoupling=${genuineCoupling} fullRegionDiverging=${fullCount}`,
      );
    }

    const out = {
      experiment: "iq-results",
      segment: "dsp0_s865_V310.1.865.10.CC.bin",
      part1: p1,
      kernelRegion: K,
      part2,
    };
    const outPath = resolve(process.cwd(), "dsp-emu/audio-loop/iq-results.json");
    writeFileSync(outPath, JSON.stringify(out, null, 1));
    console.log(`wrote ${outPath}`);
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
