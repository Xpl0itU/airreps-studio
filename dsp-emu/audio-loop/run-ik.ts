/**
 * Task IK runner: the A7 falsification gates + the partial loop.
 *
 * ASSUMPTION TRACK ONLY — every number here is assumption-relative
 * (dsp-emu/docs/assumption-track.md); nothing in the outputs is
 * audit evidence or a D-claim. The Rust execution backend is
 * resolved through decomp/tools/xtensa-rs/xtensa_rs_host.py
 * (fail-closed admission, Task IA): any resolution/admission
 * failure throws; there is no fallback.
 *
 * The gates below were pre-stated in the Task IK brief and are
 * applied exactly as written — a candidate that fails any gate is
 * CONVICTED, never tuned or partially credited:
 *   (i)   the process entry runs past 232 instructions and
 *         completes a full frame period (the drive returns);
 *   (ii)  every store of the period lands inside the plausible
 *         audio buffer regions named in REGIONS below (named from
 *         the stream config before any run);
 *   (iii) repeated frames are stable: 8 periods all return, the
 *         written-address set is identical across periods 5–8,
 *         captured port contents stay bounded (|x| <= 4.0) and
 *         finite;
 *   (iv)  with the drive's zero-gain state, silence input and the
 *         standard probe input both leave the port buffers
 *         bounded and finite.
 * If gate (i) fails, gates (ii)–(iv) are NOT_EVALUATED for that
 * candidate (convicted at gate (i)); the partial run's raw facts
 * remain in the record.
 *
 * Usage (from the repo root):
 *   npx esbuild dsp-emu/audio-loop/run-ik.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-ik.mjs
 *   node /tmp/run-ik.mjs <segment.bin>
 * Writes dsp-emu/audio-loop/ik-a7-gates.json and
 * dsp-emu/audio-loop/ik-partial-loop.json.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { probeByName } from "./corpus";

const CRATE_DIR = resolve(process.cwd(), "decomp/tools/xtensa-rs");
if (!existsSync(join(CRATE_DIR, "xtensa_rs_host.py"))) throw new Error("ik: crate dir not found");

/** Plausible audio buffer regions, named from the stream config
 * BEFORE any run (constructed ctx ports; the proven work buffer,
 * ANC header struct and ANC structs of anc-audio-interface.md §7;
 * the constructed ctx; the handlers' control structs; the drive's
 * stack window). A store outside every region fails gate (ii). */
export const REGIONS: Array<[string, number, number]> = [
  ["port0", 0x04570000, 0x04571000],
  ["port1", 0x04571000, 0x04572000],
  ["port2", 0x04572000, 0x04573000],
  ["workBuffer", 0x04563020, 0x0456c6bc],
  ["ancHeaderStruct", 0x0456c6c0, 0x0456c9e0],
  ["ancStructA", 0x04561e7c, 0x04562198],
  ["ancStructB", 0x04562e20, 0x04563020],
  ["ancStructC", 0x04562b30, 0x04562ca8],
  ["constructedCtx", 0x04562800, 0x04562900],
  ["peqControlStruct", 0x045427d4, 0x04542804],
  ["ancControlStruct", 0x04561bd0, 0x04561c50],
  ["stack", 0x045fe000, 0x04600000],
];

function regionOf(addr: number, size: number): string | null {
  for (const [name, lo, hi] of REGIONS) if (addr >= lo && addr + size <= hi) return name;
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
  // (ii) every store of period 0 inside the named regions.
  const outOfRegion = p0.stores.filter(([, addr, size]) => regionOf(addr, size) === null);
  const byPc = new Map<number, number>();
  for (const [pc] of p0.stores) byPc.set(pc, (byPc.get(pc) ?? 0) + 1);
  const kernelStorePc = [...byPc.entries()].filter(([, n]) => n === 64).map(([pc]) => pc);
  gates.ii = {
    pass: outOfRegion.length === 0,
    storeCount: p0.storeCount,
    outOfRegionCount: outOfRegion.length,
    outOfRegion: outOfRegion.slice(0, 32),
    kernelStorePcCandidates: kernelStorePc,
    kernelStoresOutOfRegion: kernelStorePc.length
      ? p0.stores.filter(([pc, addr, size]) => pc === kernelStorePc[0] && regionOf(addr, size) === null).length
      : null,
  };
  if (outOfRegion.length > 0) {
    gates.iii = { pass: false, state: "NOT_EVALUATED" };
    gates.iv = { pass: false, state: "NOT_EVALUATED" };
    return { gates, verdict: "CONVICTED" };
  }
  // (iii) repeated frames stable.
  const allReturned = run.periods.every((p) => p.status === "returned");
  const sets = run.periods.map((p) => [...new Set(p.stores.map(([, a]) => a))].sort((x, y) => x - y).join(","));
  const steady = sets.slice(4).every((s) => s === sets[4]);
  let maxAbs = 0;
  let finite = true;
  for (const p of run.periods)
    for (const port of p.ports)
      for (const v of port) {
        if (!Number.isFinite(v)) finite = false;
        maxAbs = Math.max(maxAbs, Math.abs(v));
      }
  gates.iii = {
    pass: allReturned && steady && finite && maxAbs <= 4.0,
    allReturned,
    writtenSetSizes: run.periods.map((p) => new Set(p.stores.map(([, a]) => a)).size),
    steadyStateSetsEqual: steady,
    maxAbsPortSample: maxAbs,
    finite,
  };
  if (!(allReturned && steady && finite && maxAbs <= 4.0)) {
    gates.iv = { pass: false, state: "NOT_EVALUATED" };
    return { gates, verdict: "CONVICTED" };
  }
  // (iv) zero-gain sanity: silence and standard inputs.
  const sp = silenceRun.periods[0];
  let sMax = 0;
  let sFinite = sp.status === "returned";
  for (const port of sp.ports)
    for (const v of port) {
      if (!Number.isFinite(v)) sFinite = false;
      sMax = Math.max(sMax, Math.abs(v));
    }
  gates.iv = {
    pass: sFinite && sMax <= 4.0,
    silenceStatus: sp.status,
    silenceMaxAbsPortSample: sMax,
    standardMaxAbsPortSample: maxAbs,
  };
  return { gates, verdict: gates.iv.pass ? "SURVIVES" : "CONVICTED" };
}

function main(): void {
  const segmentPath = process.argv[2];
  if (!segmentPath) throw new Error("usage: run-ik <segment.bin>");
  const binary = execFileSync("python3", [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"], {
    encoding: "utf8",
    stdio: ["ignore", "pipe", "inherit"],
  }).trim();
  if (!binary) throw new Error("ik: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "ik-"));
  try {
    const probe = probeByName("white-noise").samples;
    const probePath = join(dir, "probe.json");
    writeFileSync(probePath, JSON.stringify(Array.from(probe.slice(0, 8 * 64))));
    const seg = readFileSync(segmentPath);
    const segPath = join(dir, "segment.bin");
    writeFileSync(segPath, seg);

    const candidates: Record<string, unknown> = {};
    for (const fe of ["identity", "a7a", "a7b", "a7c", "a7d", "a7e"]) {
      const run = runBinary(binary, [
        "ik-process", "--segment", segPath, "--fe", fe, "--probe", probePath, "--periods", "8",
      ]) as ProcessRun;
      const silence = runBinary(binary, [
        "ik-process", "--segment", segPath, "--fe", fe, "--probe", probePath, "--periods", "1", "--silence",
      ]) as ProcessRun;
      const { gates, verdict } = evalGates(run, silence);
      candidates[fe] = { verdict, gates, run, silenceRun: silence };
      console.log(`${fe}: ${verdict} (gate i: ${JSON.stringify((gates as Record<string, unknown>).i)})`);
    }
    writeFileSync(
      resolve(process.cwd(), "dsp-emu/audio-loop/ik-a7-gates.json"),
      JSON.stringify(
        {
          label:
            "ASSUMPTION TRACK — A7 hypothesis search (Task IK); assumption-relative only; not audit evidence; no D-claims",
          regions: REGIONS.map(([name, lo, hi]) => ({ name, lo, hi })),
          candidates,
        },
        null,
        2,
      ) + "\n",
    );

    const handlers = runBinary(binary, ["ik-handlers", "--segment", segPath]) as {
      peq: { stagedPointers: number[]; cases: Array<Record<string, unknown>> };
      gains: { cases: Array<Record<string, unknown>> };
    };
    const summarise = (c: Record<string, unknown>) => ({
      label: c.label,
      status: c.status,
      instructions: c.instructions,
      cycles: c.cycles,
      footprintCount: c.footprintCount,
    });
    writeFileSync(
      resolve(process.cwd(), "dsp-emu/audio-loop/ik-partial-loop.json"),
      JSON.stringify(
        {
          label:
            "ASSUMPTION TRACK — partial loop: PEQ + ANC-gain handler boundary measurements (Task IK); assumption-relative only; not audit evidence; no D-claims",
          peq: { stagedPointers: handlers.peq.stagedPointers, summary: handlers.peq.cases.map(summarise), cases: handlers.peq.cases },
          gains: { summary: handlers.gains.cases.map(summarise), cases: handlers.gains.cases },
        },
        null,
        2,
      ) + "\n",
    );
    console.log("ik outputs written");
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

main();
