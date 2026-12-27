/**
 * parity-drives.ts — TS side of the Task IA parity gate.
 *
 * Runs the pinned drive.ts recipe three ways:
 *   1. the real runFirmwareDrives() from dsp-emu/audio-loop/
 *      drive.ts (assumption track ON, defaults) — the reference;
 *   2. a parameterised copy of the same recipe with the same
 *      defaults — asserted field-equal to (1), which proves the
 *      copy (and therefore the Rust port of it) is faithful;
 *   3. the copy with the track OFF, and with the A1 variant
 *      (densR8=zext16, densR9=sext16).
 * Each run also computes the full-state digest defined in
 * src/digest.rs (FNV-1a-64 over the canonical state stream);
 * the Rust binary prints the same digests and the comparison
 * script diffs everything.
 *
 * Usage (from the repo root, bundled with esbuild):
 *   node parity-drives.mjs <segment-file> <out-json>
 */
import { readFileSync, writeFileSync } from "node:fs";
import {
  XtensaCore,
  type DriveOutcome,
} from "../../../../emulator/xtensa.ts";
import {
  DEFAULT_XTENSA_ASSUMPTIONS,
  type XtensaAssumptions,
} from "../../../../emulator/xtensaAssumptions.ts";
import {
  runFirmwareDrives,
  type FirmwareDrives,
} from "../../../../dsp-emu/audio-loop/drive.ts";

// ---------------------------------------------------------------- digest

const FNV_OFFSET = 0xcbf29ce484222325n;
const FNV_PRIME = 0x100000001b3n;
const MASK64 = (1n << 64n) - 1n;

class Hasher {
  private h = FNV_OFFSET;
  byte(b: number): void {
    this.h ^= BigInt(b & 0xff);
    this.h = (this.h * FNV_PRIME) & MASK64;
  }
  bytes(bs: Uint8Array): void {
    for (const b of bs) this.byte(b);
  }
  u32(v: number): void {
    const x = v >>> 0;
    this.byte(x & 0xff);
    this.byte((x >>> 8) & 0xff);
    this.byte((x >>> 16) & 0xff);
    this.byte((x >>> 24) & 0xff);
  }
  u64(v: number | bigint): void {
    let x = BigInt(v) & MASK64;
    for (let i = 0; i < 8; i++) {
      this.byte(Number(x & 0xffn));
      x >>= 8n;
    }
  }
  tagU32(v: number | undefined): void {
    if (v === undefined) this.byte(0);
    else {
      this.byte(1);
      this.u32(v);
    }
  }
  optStr(v: string | null): void {
    if (v === null) this.byte(0);
    else {
      this.byte(1);
      this.u32(v.length);
      this.bytes(new TextEncoder().encode(v));
    }
  }
  hex(): string {
    return this.h.toString(16).padStart(16, "0");
  }
}

function sortedEntries(m: Map<number, number>): [number, number][] {
  return [...m.entries()].sort((a, b) => a[0] - b[0]);
}

export function coreDigest(core: XtensaCore): string {
  const h = new Hasher();
  const anyCore = core as unknown as Record<string, unknown>;
  for (const v of core.arPhys) h.u32(v);
  for (const v of core.fr) h.u32(v);
  for (const v of core.br) h.byte(v);
  for (const v of core.sr) h.u32(v);
  for (const v of core.ur) h.u32(v);
  h.u32(core.pc);
  h.u64(core.cycles);
  h.u64(core.instructions);
  h.byte(core.loopArmed ? 1 : 0);
  h.tagU32(core.loopFallNext ?? undefined);
  h.optStr(core.halted);
  h.tagU32(core.lastReturnValue ?? undefined);
  h.u32(core.returnTrap);
  h.u64(core.windowOverflows);
  h.u64(core.windowUnderflows);
  h.tagU32(core.waitiLevel ?? undefined);
  for (const e of core.itlb) h.tagU32(e ?? undefined);
  for (const e of core.dtlb) h.tagU32(e ?? undefined);
  const c = core.assumptionExecCounts;
  if (c) {
    for (const v of [c.densR8, c.densR9, c.maddnS, c.divnS, c.macTieLdinc, c.feVendor, c.traceHook]) h.u64(v);
  } else {
    for (let i = 0; i < 7; i++) h.u64(0);
  }
  h.u32(core.callLog.length);
  for (const rec of core.callLog) {
    h.u32(rec.target);
    h.u32(rec.from);
    h.u32(rec.args.length);
    for (const a of rec.args) h.u32(a);
    h.tagU32(rec.returnValue ?? undefined);
    h.byte(rec.stubbed ? 1 : 0);
  }
  h.u32(core.tlbWriteLog.length);
  for (const w of core.tlbWriteLog) {
    h.byte(w.side === "i" ? 1 : 0);
    h.u32(w.region);
    h.u32(w.pte);
    h.u32(w.pc);
  }
  h.u32(core.externalRegLog.length);
  for (const e of core.externalRegLog) {
    h.byte(e.write ? 1 : 0);
    h.u32(e.addr);
    h.u32(e.value);
    h.u32(e.pc);
  }
  const extRegs = sortedEntries(core.externalRegs);
  h.u32(extRegs.length);
  for (const [a, v] of extRegs) {
    h.u32(a);
    h.u32(v);
  }
  h.u32(core.mmioLog.length);
  for (const e of core.mmioLog) {
    h.byte(e.write ? 1 : 0);
    h.u32(e.addr);
    h.u32(e.value);
  }
  h.u32(core.mmioFirstTouchOrder.length);
  for (const addr of core.mmioFirstTouchOrder) {
    const e = core.mmioFirstTouch.get(addr)!;
    h.u32(e.addr);
    h.u64(e.count);
    h.byte(e.write ? 1 : 0);
    h.u64(e.firstInstruction);
  }
  for (const key of ["timerMmioStore", "audioMmioStore", "cMmioStore"]) {
    const entries = sortedEntries(anyCore[key] as Map<number, number>);
    h.u32(entries.length);
    for (const [a, v] of entries) {
      h.u32(a);
      h.u32(v);
    }
  }
  const pages = core.memory.pages;
  const indices = [...pages.keys()].sort((a, b) => a - b);
  h.u32(indices.length);
  for (const idx of indices) {
    h.u32(idx);
    h.bytes(pages.get(idx)!);
  }
  return h.hex();
}

// ------------------------------------------------- parameterised recipe
// A line-for-line copy of drive.ts's streamPath/handlerPath with
// the assumption set as a parameter and digest capture added.

interface Counts {
  densR8: number;
  densR9: number;
  maddnS: number;
  divnS: number;
  macTieLdinc: number;
  feVendor: number;
  traceHook: number;
}

function zeroCounts(): Counts {
  return { densR8: 0, densR9: 0, maddnS: 0, divnS: 0, macTieLdinc: 0, feVendor: 0, traceHook: 0 };
}

function addCounts(into: Counts, core: XtensaCore): void {
  const c = core.assumptionExecCounts;
  if (!c) return;
  into.densR8 += c.densR8;
  into.densR9 += c.densR9;
  into.maddnS += c.maddnS;
  into.divnS += c.divnS;
  into.macTieLdinc += c.macTieLdinc;
  into.feVendor += c.feVendor;
  into.traceHook += c.traceHook;
}

function drive(
  core: XtensaCore,
  entry: number,
  args: number[],
  maxInstructions: number,
): DriveOutcome {
  const ins0 = core.instructions;
  const cyc0 = core.cycles;
  const r = core.callLive(entry, args, { maxInstructions });
  const faulted = r.status === "fault";
  return {
    status: r.status,
    returnValue: r.returnValue,
    instructions: core.instructions - ins0,
    cycles: core.cycles - cyc0,
    ...(faulted
      ? {
          faultPc: core.lastFault?.pc,
          faultAddr: core.lastFault?.addr,
          faultMnemonic: core.lastFault?.mnemonic,
        }
      : {}),
  };
}

function bootOutcome(core: XtensaCore): DriveOutcome {
  const r = core.boot(3_000_000);
  return {
    status: r.status,
    returnValue: r.returnValue,
    instructions: r.instructions,
    cycles: r.cycles,
    ...(r.status === "fault"
      ? {
          faultPc: core.lastFault?.pc,
          faultAddr: core.lastFault?.addr,
          faultMnemonic: core.lastFault?.mnemonic,
        }
      : {}),
  };
}

export interface RecipeResult extends FirmwareDrives {
  digestA: string;
  digestB: string;
  coreA: XtensaCore;
  coreB: XtensaCore;
}

export function runRecipe(
  segment: Uint8Array,
  assumptions: XtensaAssumptions | undefined,
): RecipeResult {
  const counts = zeroCounts();
  const segCore = (): XtensaCore => {
    const core = new XtensaCore(416_000_000, undefined, assumptions);
    core.loadSegment(segment);
    return core;
  };

  // Core A: stream path (copy of drive.ts streamPath).
  const coreA = segCore();
  const boot = bootOutcome(coreA);
  const ancInit = drive(coreA, 0x08065130, [], 2_000_000);
  drive(coreA, 0x0803fd50, [], 20_000_000);
  drive(coreA, 0x08059574, [], 20_000_000);
  const snap = {
    ar: new Uint32Array(coreA.arPhys),
    fr: new Uint32Array(coreA.fr),
    br: new Uint8Array(coreA.br),
    sr: new Uint32Array(coreA.sr),
    ur: new Uint32Array(coreA.ur),
    pc: coreA.pc,
    loopArmed: coreA.loopArmed,
    loopFallNext: coreA.loopFallNext,
  };
  drive(coreA, 0x08067ae0, [], 100_000_000);
  const M = coreA.memory;
  const H = M.read(0x0456dc80 + 8, 4);
  const QB = 0x04545f60;
  for (let i = 0; i < 3; i++) {
    const b = QB + i * 0x20;
    const src = M.read(b, 4);
    const dst = M.read(b + 4, 4);
    const len = M.read(b + 8, 4) & 0xffffff;
    for (let o = 0; o < len; o += 4) M.write(dst + o, 4, M.read(src + o, 4));
  }
  for (let i = 0; i < 3; i++) {
    coreA.callLive(0x0427c190, [0x04545f40], { maxInstructions: 20_000_000 });
  }
  if (M.read(H + 0x64, 4) !== 7) throw new Error("drive: PISPLIT load did not reach status 7");
  coreA.arPhys.set(snap.ar);
  coreA.fr.set(snap.fr);
  coreA.br.set(snap.br);
  coreA.sr.set(snap.sr);
  coreA.ur.set(snap.ur);
  coreA.pc = snap.pc;
  coreA.loopArmed = snap.loopArmed;
  coreA.loopFallNext = snap.loopFallNext;
  const siBase = drive(coreA, 0x08067368, [], 20_000_000);
  const streamInit = { ...siBase, workBufferGuard: M.read(0x0456c9dc, 4) >>> 0 };
  addCounts(counts, coreA);
  const digestA = coreDigest(coreA);

  // Core B: handler path (copy of drive.ts handlerPath).
  const coreB = segCore();
  bootOutcome(coreB);
  drive(coreB, 0x08065130, [], 2_000_000);
  const MB = coreB.memory;
  const DESC = 0x04562000;
  MB.write(DESC, 64, 0);
  for (let o = 4; o < 64; o += 4) MB.write(DESC + o, 4, 0);
  MB.write(DESC, 4, 0x04573000);
  MB.write(DESC + 4, 2, 0xe401);
  MB.write(DESC + 6, 1, 3);
  MB.write(DESC + 7, 1, 0);
  MB.write(DESC + 12, 1, 1);
  MB.write(DESC + 13, 1, 2);
  const peqHandler = drive(coreB, 0x08044068, [DESC], 5_000_000);
  const GAINBLK = 0x04573000;
  MB.write(GAINBLK, 12, 0);
  MB.write(GAINBLK + 4, 4, 0);
  MB.write(GAINBLK + 8, 4, 0);
  const ancGainHandler = drive(coreB, 0x0805d18c, [(0x0d33 << 16) | 0x063f, GAINBLK], 2_000_000);
  const CTX = 0x04562800;
  for (let o = 0; o < 256; o += 4) MB.write(CTX + o, 4, 0);
  MB.write(CTX + 76, 4, 0x04570000);
  MB.write(CTX + 80, 4, 0x04571000);
  MB.write(CTX + 84, 4, 0x04572000);
  MB.write(CTX + 126, 2, 0);
  const processEntry = drive(coreB, 0x08067608, [CTX], 5_000_000);
  addCounts(counts, coreB);
  const digestB = coreDigest(coreB);

  return {
    assumptions: assumptions ? { ...assumptions } : (undefined as unknown as XtensaAssumptions),
    assumptionExecCounts: counts,
    boot,
    ancInit,
    streamInit,
    peqHandler,
    ancGainHandler,
    processEntry,
    digestA,
    digestB,
    coreA,
    coreB,
  };
}

// ------------------------------------------------------------------ main

function outcomeJson(o: DriveOutcome): Record<string, unknown> {
  return {
    status: o.status,
    returnValue: o.returnValue ?? null,
    instructions: o.instructions,
    cycles: o.cycles,
    faultPc: o.faultPc ?? null,
    faultAddr: o.faultAddr ?? null,
    faultMnemonic: o.faultMnemonic ?? null,
  };
}

function recordJson(r: RecipeResult | FirmwareDrives, digests?: { digestA: string; digestB: string }) {
  return {
    assumptions: r.assumptions ?? null,
    assumptionExecCounts: r.assumptionExecCounts,
    boot: outcomeJson(r.boot),
    ancInit: outcomeJson(r.ancInit),
    streamInit: { ...outcomeJson(r.streamInit), workBufferGuard: r.streamInit.workBufferGuard },
    peqHandler: outcomeJson(r.peqHandler),
    ancGainHandler: outcomeJson(r.ancGainHandler),
    processEntry: outcomeJson(r.processEntry),
    ...(digests ? { digestA: digests.digestA, digestB: digests.digestB } : {}),
  };
}

function main(): void {
  const [segPath, outPath] = process.argv.slice(2);
  const segment = new Uint8Array(readFileSync(segPath));

  const reference = runFirmwareDrives(segment);
  const defaults = runRecipe(segment, { ...DEFAULT_XTENSA_ASSUMPTIONS });
  // The copied recipe must reproduce drive.ts exactly (outcomes +
  // counts) before any Rust comparison means anything.
  const refJson = JSON.stringify(recordJson(reference));
  const defJson = JSON.stringify(recordJson(defaults));
  if (refJson !== defJson) {
    console.error("RECIPE COPY DIVERGES FROM drive.ts");
    console.error("drive.ts: " + refJson);
    console.error("copy:     " + defJson);
    process.exit(2);
  }

  const off = runRecipe(segment, undefined);
  const variant = runRecipe(segment, {
    ...DEFAULT_XTENSA_ASSUMPTIONS,
    densR8: "zext16",
    densR9: "sext16",
  });

  writeFileSync(
    outPath,
    JSON.stringify(
      {
        default: recordJson(defaults, defaults),
        off: recordJson(off, off),
        variant: recordJson(variant, variant),
      },
      null,
      1,
    ),
  );
  console.log("parity-drives: drive.ts == recipe copy (defaults); wrote " + outPath);
}

if (process.argv[1]?.endsWith("parity-drives.mjs")) main();
