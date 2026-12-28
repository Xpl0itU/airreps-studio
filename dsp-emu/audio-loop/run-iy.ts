/**
 * run-iy.ts — Task IY: export[2] past the Item-1 call, under
 * assumption A10 only. ASSUMPTION TRACK ONLY: nothing here
 * feeds the verified track, the audit, or any D-claim, and
 * the RESULTS-IQ closure is not reopened — this runner
 * measures whether the closure extends past the call.
 *
 * THE GAP: IQ truncated export[2] at the companion call
 * (stop_pc 0x04694625). Every instruction after that call
 * has never executed. A10 (registered in
 * dsp-emu/docs/assumption-track.md BEFORE this runner ran)
 * stubs the call target (vivid base + 0x149C8, decoded on
 * the genuine image) as a minimum no-op-return: return to
 * caller, write nothing, change no register except leaving
 * the call8 return slot a10 at the value the caller placed
 * there. The sensitivity variant --a10-mode zero (a10 := 0)
 * is not the assumption; it exists only to bound the stub's
 * possible influence on any measured quantity.
 *
 * RECIPE (IQ's, extended): genuine stream-open state; per
 * period the process entry runs first (A5 recipe; the A7a
 * secondary configuration completes it, with the stub
 * registered for the whole period), then export[2] is
 * called directly with its measured arguments
 * (workbuf+16, header). Stacks: A8a+A9a and A8f+A9a (IQ's
 * primaries). Inputs: the 8 FN corpus probes (corpus.ts)
 * plus 3 real-audio excerpts (iy-real-audio.py: real music
 * renders decoded mono 48 kHz, excerpt [48000, +4800),
 * gained to -20 dBFS RMS; source + conversion in the
 * manifest embedded in the output). 8 periods per run.
 *
 * RECIPE VALIDATION (throws, voiding the run): for the
 * primary stacks x {white, tone, silence}, IQ's recorded
 * store stream (iq-results.json) must be a PREFIX of this
 * run's store stream in PERIOD 0 (the stub fires at the
 * call; everything before it must be IQ-identical), and
 * >= 1 stubbed call must be recorded per period. Periods
 * >= 1 are NOT prefix-checked: period 0's completed call
 * changes the state they start from — that divergence is
 * the measurement, not a recipe change. The decoded call
 * site must be call8 -> 0x046B6968.
 *
 * CAPTURES per period (pre-stated): the full store stream;
 * WB [0x04563020, +0x969D), HDR [0x0456C6C0, +0x500),
 * STACKWIN [0x045FEFD0, +0x10) (IQ's regions); the DSO data
 * region diff across the export call ([0x0456E4CC,
 * +0x5778), new in IY — the remainder's writes are not
 * known in advance to land in IQ's regions); the per-PC
 * execution histogram; post-call logical registers.
 *
 * GATES — PRE-STATED HERE, applied as written:
 * (i) COMPLETION + FAULT HYGIENE: a primary stack passes
 *     iff at least one period of at least one of its A10
 *     runs RETURNS, and every fault in every A10 run of
 *     this task (primary, secondary, sensitivity) is at a
 *     PC in the already-censused vendor-word set (the
 *     undecodable-class site addresses of ip-census.json's
 *     export2 + dso walk scopes). Instruction-limit periods
 *     are not faults; they are reported and fail completion
 *     for their run.
 * (ii) COUPLING: over the union of word addresses export[2]
 *     writes in any compared run (store stream + data
 *     diff), EXCLUDING each period's staging-copy span
 *     ([B_p, B_p+0x100), B_0 = 0x04563B00, B_p =
 *     0x04563400 + 0x100*(p-1) for p >= 1 — IQ's rotation),
 *     a word is GENUINELY COUPLED iff some pair of
 *     non-silence inputs writes it in the same period with
 *     differing values, the pair is not PASSTHROUGH (a
 *     value is passthrough for its run iff it is a verbatim
 *     fed word of that run — run-iq's corrected encodeWord;
 *     a pair is passthrough iff both values are), and the
 *     silence run's value at that word/period (written or
 *     captured) does not simply equal both. Sub-word stores
 *     are classified separately and count only if their
 *     containing word also classifies genuine by content.
 *     Gate (ii) passes iff >= 1 genuinely coupled word
 *     exists for a primary stack. Every diverging non-copy
 *     word is recorded in the classification table either
 *     way, with its writer PCs split pre-call (<
 *     0x04694625) / post-call (>= 0x04694628).
 * (iii) STABILITY: per run, instruction counts identical
 *     across all 8 periods AND store target sets identical
 *     across periods up to the copy-span rotation (IQ
 *     Part 1's corrected method). Reported per run.
 *
 * METRICS (only if (ii) passes): for each primary stack
 * with genuine words, the output signal per input = the
 * genuine words' values (address order, per period,
 * decoded (w as i32)/2^31) concatenated over periods;
 * metrics.ts bandLevelsDb of the output and
 * ancAttenuationDb(output, input) are reported as an
 * ASSUMPTION-DEPENDENT export[2] transfer table — NOT
 * per-mode metrics: no mode state is driven in this task,
 * so ANC / transparency / Adaptive / conversation
 * awareness figures are not produced even then. The
 * a10-zero sensitivity re-run bounds which genuine words
 * (and metric quantities) the stub's a10 handling could
 * have manufactured: a genuine word whose value is
 * invariant across both stub modes is stub-independent
 * in a10; any other is labelled stub-influenced.
 *
 * Build + run (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-iy.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-iy.mjs
 *   node /tmp/run-iy.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/iy-results.json.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";
import { ancAttenuationDb, bandLevelsDb } from "./metrics";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("iy: crate dir not found");

const PERIOD = 64;
const CALL_SITE = 0x04694625;
const POST_CALL = 0x04694628;
const WB = 0x04563020;
const HDR = 0x0456c6c0;
const STACKWIN = 0x045fefd0;

const copyBase = (p: number): number => (p === 0 ? 0x04563b00 : 0x04563400 + 0x100 * (p - 1));
const inCopySpan = (addr: number, p: number): boolean => addr >= copyBase(p) && addr < copyBase(p) + 0x100;

function encodeWord(x: number): number {
  const v = Math.sign(x) * Math.round(Math.abs(x * 2147483648));
  return Math.max(-2147483648, Math.min(2147483647, v)) >>> 0;
}
const decodeWord = (w: number): number => ((w | 0) as number) / 2147483648;

interface IyPeriod {
  period: number;
  processStatus: string;
  processStubCalls: number;
  exportStatus: string;
  exportReturnValue: number | null;
  exportInstructions: number;
  exportFaultPc: number | null;
  exportFaultAddr: number | null;
  a8Execs: number;
  a9Execs: number;
  stubCalls: Array<{ from: number; args: number[]; returnValue: number | null }>;
  regs: number[];
  storeCount: number;
  stores: Array<[number, number, number, number]>;
  prof: Array<[number, number]>;
  wb: number[];
  hdr: number[];
  stackwin: number[];
  dataDiff: Array<[number, number]>;
}
interface IyRun {
  a8: string;
  a9: string;
  fe: string;
  a10: boolean;
  a10Mode: string;
  stubScope: string;
  silence: boolean;
  callName: string;
  callTarget: number;
  wbBase: number;
  hdrBase: number;
  stackwinBase: number;
  dataBase: number;
  periods: IyPeriod[];
}

function runBinary(binary: string, args: string[]): unknown {
  const out = execFileSync(binary, args, { encoding: "utf8", maxBuffer: 1 << 28 });
  return JSON.parse(out);
}

function regionOf(run: IyRun, addr: number): string {
  if (addr >= run.wbBase && addr < run.wbBase + 0x969d) return `wb+0x${(addr - run.wbBase).toString(16)}`;
  if (addr >= run.hdrBase && addr < run.hdrBase + 0x500) return `hdr+0x${(addr - run.hdrBase).toString(16)}`;
  if (addr >= run.stackwinBase && addr < run.stackwinBase + 0x10) return `stackwin+0x${(addr - run.stackwinBase).toString(16)}`;
  if (addr >= run.dataBase && addr < run.dataBase + 0x5778) return `data+0x${(addr - run.dataBase).toString(16)}`;
  return "outside-captures";
}

function captureWord(run: IyRun, p: number, addr: number): number | undefined {
  const regs: Array<[number, number[]]> = [
    [run.wbBase, run.periods[p].wb],
    [run.hdrBase, run.periods[p].hdr],
    [run.stackwinBase, run.periods[p].stackwin],
  ];
  for (const [base, words] of regs) {
    if (addr >= base && addr < base + words.length * 4 && (addr - base) % 4 === 0) return words[(addr - base) / 4];
  }
  return undefined;
}

/** Word-level written map for one period: wordAddr -> {value, pcs}. */
function writtenWords(run: IyRun, p: number): Map<number, { value: number; pcs: Set<number> }> {
  const m = new Map<number, { value: number; pcs: Set<number> }>();
  for (const [pc, addr, size, val] of run.periods[p].stores) {
    if (size !== 4) continue;
    const e = m.get(addr) ?? { value: val, pcs: new Set<number>() };
    e.value = val;
    e.pcs.add(pc);
    m.set(addr, e);
  }
  for (const [addr, val] of run.periods[p].dataDiff) {
    if (!m.has(addr)) m.set(addr, { value: val, pcs: new Set<number>() });
  }
  return m;
}

function valueAt(run: IyRun, p: number, addr: number, written: Map<number, { value: number; pcs: Set<number> }>): number | undefined {
  const w = written.get(addr);
  if (w) return w.value;
  return captureWord(run, p, addr);
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-iy <segment.bin>");
  const root = process.cwd();
  const iq = JSON.parse(readFileSync(resolve(root, "dsp-emu/audio-loop/iq-results.json"), "utf8"));
  const census = JSON.parse(readFileSync(resolve(root, "dsp-emu/audio-loop/ip-census.json"), "utf8"));
  const censusSites = new Set<number>();
  for (const scope of [census.export2, census.dso]) {
    for (const s of scope.sites) if (String(s.class).startsWith("undecodable")) censusSites.add(s.addr);
  }

  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("iy: resolver returned no binary path");

  const dir = mkdtempSync(join(tmpdir(), "iy-"));
  try {
    const seg = readFileSync(segmentPath);
    const segPath = join(dir, "segment.bin");
    writeFileSync(segPath, seg);

    // Real-audio probes (documented deterministic conversion).
    const realDir = join(dir, "real");
    const manifest = JSON.parse(
      execFileSync("python3", [resolve(root, "dsp-emu/audio-loop/iy-real-audio.py"), realDir], {
        encoding: "utf8",
        maxBuffer: 1 << 26,
      }),
    );

    interface InputDef {
      name: string;
      samples: number[];
      silence?: boolean;
    }
    const inputs: InputDef[] = [];
    for (const name of ["white-noise", "tone-1k", "pink-noise", "sweep", "level-step", "onset", "speech-synth"]) {
      inputs.push({ name, samples: Array.from(probeByName(name).samples.slice(0, 8 * PERIOD)) });
    }
    inputs.push({ name: "silence", samples: new Array(8 * PERIOD).fill(0), silence: true });
    for (const rp of manifest.probes as Array<{ name: string }>) {
      const samples = JSON.parse(readFileSync(join(realDir, `${rp.name}.json`), "utf8")) as number[];
      inputs.push({ name: rp.name, samples: samples.slice(0, 8 * PERIOD) });
    }
    const fedSet = (inp: InputDef): Set<number> => new Set(inp.samples.map(encodeWord));
    const fedSets = new Map(inputs.map((i) => [i.name, fedSet(i)]));
    const probeFiles = new Map<string, string>();
    for (const inp of inputs) {
      const p = join(dir, `${inp.name}.json`);
      writeFileSync(p, JSON.stringify(inp.samples));
      probeFiles.set(inp.name, p);
    }

    const drive = (cfg: {
      stack: [string, string];
      fe: string;
      a10: boolean;
      a10Mode: string;
      scope: string;
      inp: InputDef;
    }): IyRun =>
      runBinary(binary, [
        "iy-drive",
        "--segment",
        segPath,
        "--a8",
        cfg.stack[0],
        "--a9",
        cfg.stack[1],
        "--fe",
        cfg.fe,
        "--a10",
        cfg.a10 ? "on" : "off",
        "--a10-mode",
        cfg.a10Mode,
        "--stub-scope",
        cfg.scope,
        "--probe",
        probeFiles.get(cfg.inp.name)!,
        "--periods",
        "8",
        ...(cfg.inp.silence ? ["--silence"] : []),
      ]) as IyRun;

    const runs: Record<string, IyRun> = {};
    const primaryStacks: Array<[string, string]> = [
      ["a8a", "a9a"],
      ["a8f", "a9a"],
    ];
    for (const stack of primaryStacks) {
      for (const inp of inputs) {
        const key = `primary/${stack.join("+")}/${inp.name}`;
        runs[key] = drive({ stack, fe: "identity", a10: true, a10Mode: "arg0", scope: "export", inp });
        console.log(`${key}: status[0]=${runs[key].periods[0].exportStatus} ins[0]=${runs[key].periods[0].exportInstructions} stubs[0]=${runs[key].periods[0].stubCalls.length}`);
      }
    }
    for (const inp of inputs.filter((i) => ["white-noise", "tone-1k", "silence"].includes(i.name))) {
      const key = `control/a8a+a9a/${inp.name}`;
      runs[key] = drive({ stack: ["a8a", "a9a"], fe: "identity", a10: false, a10Mode: "arg0", scope: "export", inp });
      console.log(`${key}: status[0]=${runs[key].periods[0].exportStatus} faultPc[0]=${runs[key].periods[0].exportFaultPc}`);
    }
    for (const inp of inputs.filter((i) => ["white-noise", "tone-1k", "silence", "real-lemon-mix"].includes(i.name))) {
      const key = `secondary-a7a/a8a+a9a/${inp.name}`;
      runs[key] = drive({ stack: ["a8a", "a9a"], fe: "a7a", a10: true, a10Mode: "arg0", scope: "period", inp });
      console.log(`${key}: status[0]=${runs[key].periods[0].exportStatus} ins[0]=${runs[key].periods[0].exportInstructions} processStubCalls[0]=${runs[key].periods[0].processStubCalls}`);
    }

    /* ---------------- recipe validation vs IQ ---------------- */
    const recipe: Record<string, unknown> = {};
    for (const stack of primaryStacks) {
      const name = stack.join("+");
      const iqRuns = iq.part2[name].runs as Record<string, { periods: Array<{ stores: unknown }> }>;
      for (const [drv, inpName] of [
        ["white", "white-noise"],
        ["tone", "tone-1k"],
        ["silence", "silence"],
      ] as const) {
        const run = runs[`primary/${name}/${inpName}`];
        if (run.callName !== "call8" || run.callTarget !== 0x046b6968)
          throw new Error(`iy: call site decode mismatch at ${name}: ${run.callName} -> 0x${run.callTarget.toString(16)}`);
        const iqStores = JSON.stringify(iqRuns[drv].periods[0].stores);
        const iyStores = JSON.stringify(run.periods[0].stores.slice(0, iqRuns[drv].periods[0].stores.length));
        if (iqStores !== iyStores)
          throw new Error(`iy: store-stream prefix mismatch vs IQ at ${name}/${drv}/period 0 — recipe changed, results void`);
        for (let p = 0; p < 8; p++) {
          if (run.periods[p].stubCalls.length < 1)
            throw new Error(`iy: no stubbed call recorded at ${name}/${drv}/period ${p} — stub did not fire, results void`);
        }
      }
      recipe[name] = "iq period-0 store streams are exact prefixes of iy period-0 store streams; >= 1 stubbed call in every period of every primary run";
    }
    console.log("recipe validation: PASS (IQ store streams are prefixes; stub fired every period)");

    /* ---------------- gate (i): completion + hygiene ---------------- */
    const allA10Runs = Object.entries(runs).filter(([, r]) => r.a10);
    const hygieneFaults: Array<{ run: string; period: number; faultPc: number }> = [];
    let limitPeriods = 0;
    for (const [key, run] of allA10Runs) {
      for (const per of run.periods) {
        if (per.exportStatus === "fault" && per.exportFaultPc !== null && !censusSites.has(per.exportFaultPc))
          hygieneFaults.push({ run: key, period: per.period, faultPc: per.exportFaultPc });
        if (per.exportStatus === "instruction-limit") limitPeriods++;
      }
    }
    const gateI: Record<string, unknown> = {};
    for (const stack of primaryStacks) {
      const name = stack.join("+");
      const stackRuns = Object.entries(runs).filter(([k]) => k.startsWith(`primary/${name}/`));
      const returned = stackRuns.flatMap(([, r]) => r.periods).filter((p) => p.exportStatus === "returned").length;
      gateI[name] = { returnedPeriods: returned, pass: returned > 0 && hygieneFaults.length === 0 };
    }
    (gateI as { hygiene?: unknown }).hygiene = {
      censusSiteCount: censusSites.size,
      nonCensusFaults: hygieneFaults,
      instructionLimitPeriods: limitPeriods,
      pass: hygieneFaults.length === 0,
    };

    /* ---------------- gate (iii): stability per run ---------------- */
    const gateIII: Record<string, unknown> = {};
    for (const [key, run] of Object.entries(runs)) {
      if (!run.a10) continue;
      const insConst = run.periods.every((p) => p.exportInstructions === run.periods[0].exportInstructions);
      const corrected = run.periods.map((per) => {
        const s = new Set<number>();
        for (const st of per.stores) {
          let t = st[1];
          if (inCopySpan(t, per.period)) t = t - copyBase(per.period) + copyBase(0);
          s.add(t);
        }
        return s;
      });
      let maxUnexplained = 0;
      for (const s of corrected) {
        let n = 0;
        for (const t of s) if (!corrected[0].has(t)) n++;
        for (const t of corrected[0]) if (!s.has(t)) n++;
        maxUnexplained = Math.max(maxUnexplained, n);
      }
      gateIII[key] = { instructions: run.periods[0].exportInstructions, insConst, maxUnexplained, pass: insConst && maxUnexplained === 0 };
    }

    /* ---------------- gate (ii): coupling ---------------- */
    const nonSilence = inputs.filter((i) => !i.silence);
    const silenceInp = inputs.find((i) => i.silence)!;
    const gateII: Record<string, unknown> = {};
    const classifications: Record<string, unknown> = {};
    for (const stack of primaryStacks) {
      const name = stack.join("+");
      const runOf = (inp: InputDef) => runs[`primary/${name}/${inp.name}`];
      const silRun = runOf(silenceInp);
      const candidates = new Map<string, Record<string, unknown>>();
      let genuineCount = 0;
      for (let p = 0; p < 8; p++) {
        const writtenByInput = new Map<string, Map<number, { value: number; pcs: Set<number> }>>();
        for (const inp of inputs) writtenByInput.set(inp.name, writtenWords(runOf(inp), p));
        const addrs = new Set<number>();
        for (const inp of nonSilence) for (const a of writtenByInput.get(inp.name)!.keys()) addrs.add(a);
        for (const addr of addrs) {
          if (inCopySpan(addr, p)) continue;
          const values: Record<string, number | null> = {};
          for (const inp of inputs) {
            const v = valueAt(runOf(inp), p, addr, writtenByInput.get(inp.name)!);
            values[inp.name] = v === undefined ? null : v;
          }
          const distinct = new Set(Object.values(values).filter((v) => v !== null));
          if (distinct.size < 2) continue;
          let genuine = false;
          let passthroughOnly = true;
          for (const x of nonSilence) {
            for (const y of nonSilence) {
              if (x.name >= y.name) continue;
              const vx = values[x.name];
              const vy = values[y.name];
              if (vx === null || vy === null || vx === vy) continue;
              const pt = fedSets.get(x.name)!.has(vx) && fedSets.get(y.name)!.has(vy);
              if (!pt) {
                passthroughOnly = false;
                const vs = values[silenceInp.name];
                if (vs === null || vs !== vx || vs !== vy) genuine = true;
              }
            }
          }
          const pcs = new Set<number>();
          for (const inp of nonSilence) writtenByInput.get(inp.name)!.get(addr)?.pcs.forEach((pc) => pcs.add(pc));
          const rec = {
            addr,
            region: regionOf(runOf(nonSilence[0]), addr),
            period: p,
            values,
            passthroughOnly,
            genuine,
            writerPcs: [...pcs].sort((a, b) => a - b),
            postCallWriters: [...pcs].filter((pc) => pc >= POST_CALL),
            preCallWriters: [...pcs].filter((pc) => pc < CALL_SITE),
          };
          if (genuine) genuineCount++;
          candidates.set(`${addr}@${p}`, rec);
        }
      }
      // Sub-word store divergences (classified; count only
      // if the containing word classified genuine above).
      const subWord: Array<Record<string, unknown>> = [];
      for (let p = 0; p < 8; p++) {
        const byAddr = new Map<number, Map<string, number>>();
        for (const inp of inputs) {
          for (const [, addr, size, val] of runOf(inp).periods[p].stores) {
            if (size === 4 || inCopySpan(addr, p)) continue;
            if (!byAddr.has(addr)) byAddr.set(addr, new Map());
            byAddr.get(addr)!.set(inp.name, val);
          }
        }
        for (const [addr, vals] of byAddr) {
          if (new Set(vals.values()).size < 2) continue;
          const word = addr & ~3;
          subWord.push({
            addr,
            period: p,
            values: Object.fromEntries(vals),
            containingWordGenuine: candidates.get(`${word}@${p}`)?.genuine === true,
          });
        }
      }
      gateII[name] = { genuineWords: genuineCount, pass: genuineCount > 0 };
      classifications[name] = { divergingWords: [...candidates.values()], subWordDivergences: subWord };
      console.log(`${name}: gate(ii) genuine=${genuineCount} divergingClassified=${candidates.size} subWordDiv=${subWord.length}`);
    }

    /* ---------------- metrics (only if (ii) passes) ---------------- */
    let metrics: Record<string, unknown> | null = null;
    const anyGenuine = primaryStacks.some((s) => (gateII[s.join("+")] as { pass: boolean }).pass);
    if (anyGenuine) {
      metrics = {};
      for (const stack of primaryStacks) {
        const name = stack.join("+");
        const cls = (classifications[name] as { divergingWords: Array<{ addr: number; genuine: boolean }> }).divergingWords;
        const genuineAddrs = [...new Set(cls.filter((c) => c.genuine).map((c) => c.addr))].sort((a, b) => a - b);
        if (genuineAddrs.length === 0) continue;
        const perInput: Record<string, unknown> = {};
        for (const inp of inputs) {
          const run = runs[`primary/${name}/${inp.name}`];
          const signal: number[] = [];
          for (let p = 0; p < 8; p++) {
            const w = writtenWords(run, p);
            for (const addr of genuineAddrs) {
              const v = valueAt(run, p, addr, w);
              signal.push(v === undefined ? 0 : decodeWord(v));
            }
          }
          perInput[inp.name] = {
            outputBandLevelsDb: bandLevelsDb(signal),
            transferVsInput: ancAttenuationDb(signal, inp.samples),
          };
        }
        // Sensitivity: a10 := 0 on the same stack/inputs.
        const sens: Record<string, unknown> = {};
        for (const inp of inputs) {
          const srun = drive({ stack, fe: "identity", a10: true, a10Mode: "zero", scope: "export", inp });
          const same: Record<string, boolean> = {};
          for (let p = 0; p < 8; p++) {
            const w0 = writtenWords(runs[`primary/${name}/${inp.name}`], p);
            const w1 = writtenWords(srun, p);
            for (const addr of genuineAddrs) {
              const v0 = valueAt(runs[`primary/${name}/${inp.name}`], p, addr, w0);
              const v1 = valueAt(srun, p, addr, w1);
              same[`${addr}@${p}`] = v0 === v1;
            }
          }
          sens[inp.name] = same;
        }
        metrics[name] = { genuineAddrs, perInput, a10ZeroSensitivity: sens };
      }
    }

    const out = {
      experiment: "iy-results",
      segment: "dsp0_s865_V310.1.865.10.CC.bin",
      assumption: "A10 (dsp-emu/docs/assumption-track.md)",
      realAudioManifest: manifest,
      recipeValidation: recipe,
      gates: { gateI, gateII, gateIII },
      classifications,
      metrics,
      runs,
    };
    const outPath = resolve(root, "dsp-emu/audio-loop/iy-results.json");
    writeFileSync(outPath, JSON.stringify(out));
    console.log(`gate(i): ${JSON.stringify(gateI)}`);
    console.log(`gate(ii): ${JSON.stringify(gateII)}`);
    console.log(`wrote ${outPath}`);
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
