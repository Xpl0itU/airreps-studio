/**
 * Firmware drives for the audio optimisation loop, on the labelled
 * ASSUMPTION TRACK (emulator/xtensaAssumptions.ts; register in
 * dsp-emu/docs/assumption-track.md). Every number produced here is
 * assumption-track data: valid for relative benchmarking only,
 * never audit evidence, never a D-claim.
 *
 * The drive sequences are the pinned recipes of
 * emulator/xtensaAssumptions.test.ts (Tasks DH/DJ/DK), unchanged:
 * boot -> anc_init -> (core A) PISPLIT load completion -> stream_init;
 * (core B) PEQ handler, ANC-gain handler, process entry — the last
 * three from the labelled constructed frames the pins use, because
 * the real stream-open that would supply genuine frames is behind
 * the A5 wall (dsp-emu/docs/dsp-control-parameters.md §10.4).
 */
import { XtensaCore } from "../../emulator/xtensa";
import { resolveXtensaAssumptions } from "../../emulator/xtensaAssumptions";
import type { XtensaAssumptions } from "../../emulator/xtensaAssumptions";

export const ASSUMPTION_TRACK_LABEL =
  "ASSUMPTION TRACK — relative benchmarking only; not audit evidence; no D-claims (dsp-emu/docs/assumption-track.md)";

export interface DriveOutcome {
  status: string;
  returnValue: number | null;
  instructions: number;
  cycles: number;
  faultPc: number | null;
  faultAddr: number | null;
  faultMnemonic: string | null;
}

export interface FirmwareDrives {
  assumptions: XtensaAssumptions | null;
  assumptionExecCounts: Record<string, number>;
  boot: DriveOutcome;
  ancInit: DriveOutcome;
  streamInit: DriveOutcome & { workBufferGuard: number };
  peqHandler: DriveOutcome;
  ancGainHandler: DriveOutcome;
  processEntry: DriveOutcome;
}

type Counts = Record<string, number>;

function addCounts(into: Counts, core: XtensaCore): void {
  const c = core.assumptionExecCounts as unknown as Counts;
  for (const k of Object.keys(c)) into[k] = (into[k] ?? 0) + c[k];
}

/** Run one callLive and report counter deltas (callLive's own
 * result counters are cumulative on the core). */
function drive(core: XtensaCore, entry: number, args: number[], maxInstructions: number): DriveOutcome {
  const ins0 = core.instructions;
  const cyc0 = core.cycles;
  const r = core.callLive(entry, args, { maxInstructions });
  const f = core.lastFault as { pc?: number; addr?: number; mnemonic?: string } | null;
  return {
    status: r.status,
    returnValue: r.returnValue,
    instructions: core.instructions - ins0,
    cycles: core.cycles - cyc0,
    faultPc: r.status === "fault" && f ? (f.pc ?? null) : null,
    faultAddr: r.status === "fault" && f ? (f.addr ?? null) : null,
    faultMnemonic: r.status === "fault" && f ? (f.mnemonic ?? null) : null,
  };
}

function bootOutcome(core: XtensaCore): DriveOutcome {
  const r = core.boot(3_000_000);
  const f = core.lastFault as { pc?: number; addr?: number; mnemonic?: string } | null;
  return {
    status: r.status,
    returnValue: r.returnValue,
    instructions: r.instructions,
    cycles: r.cycles,
    faultPc: r.status === "fault" && f ? (f.pc ?? null) : null,
    faultAddr: r.status === "fault" && f ? (f.addr ?? null) : null,
    faultMnemonic: r.status === "fault" && f ? (f.mnemonic ?? null) : null,
  };
}

function segCore(segment: Uint8Array): XtensaCore {
  const core = new XtensaCore(416_000_000, undefined, true);
  core.loadSegment(segment);
  return core;
}

// NOTE on the anc_init drive outcome (observed Task FN, reproduced
// deterministically in both vitest and standalone runs): in the
// post-A6 boot state the anc_init callLive ends with returnValue 0
// — the value the DH/DJ pins assert — but its terminal status is a
// fault ('ill' at RAM 0x045576FC, 4,020 instructions in), because
// the extended boot has already performed anc_init's registration
// work and the call's tail runs into that state. The historical
// pins recorded only the return value. Every downstream pinned
// distance (stream_init 278,932 returned; PEQ 577; process entry
// 232 to the A5 store) reproduces exactly from this state, so the
// record keeps the fuller description rather than the pin's
// abbreviation.

/** Core A: boot, anc_init, the PISPLIT load completion, stream_init. */
function streamPath(segment: Uint8Array, counts: Counts): Pick<FirmwareDrives, "boot" | "ancInit" | "streamInit"> {
  const core = segCore(segment);
  const M = core.memory;
  const boot = bootOutcome(core);
  const ancInit = drive(core, 0x08065130, [], 2_000_000);
  drive(core, 0x0803fd50, [], 20_000_000); // preloader module-table init
  drive(core, 0x08059574, [], 20_000_000); // region registration
  const snap = {
    ar: new Uint32Array(core.arPhys), fr: new Uint32Array(core.fr), br: new Uint8Array(core.br),
    sr: new Uint32Array(core.sr), ur: new Uint32Array(core.ur), pc: core.pc,
    loopArmed: core.loopArmed, loopFallNext: core.loopFallNext,
  };
  drive(core, 0x08067ae0, [], 100_000_000); // library_load: ends on the cust0 fault, as pinned
  const H = M.read(0x0456dc80 + 8, 4);
  const QB = 0x04545f60;
  for (let i = 0; i < 3; i++) {
    const b = QB + i * 0x20;
    const src = M.read(b, 4), dst = M.read(b + 4, 4), len = M.read(b + 8, 4) & 0xffffff;
    for (let o = 0; o < len; o += 4) M.write(dst + o, 4, M.read(src + o, 4));
  }
  for (let i = 0; i < 3; i++) core.callLive(0x0427c190, [0x04545f40], { maxInstructions: 20_000_000 });
  if (M.read(H + 0x64, 4) !== 7) throw new Error("drive: PISPLIT load did not reach status 7");
  core.arPhys.set(snap.ar); core.fr.set(snap.fr); core.br.set(snap.br);
  core.sr.set(snap.sr); core.ur.set(snap.ur); core.pc = snap.pc;
  core.loopArmed = snap.loopArmed; core.loopFallNext = snap.loopFallNext;
  const si = drive(core, 0x08067368, [], 20_000_000);
  const streamInit = { ...si, workBufferGuard: M.read(0x0456c9dc, 4) >>> 0 };
  addCounts(counts, core);
  return { boot, ancInit, streamInit };
}

/** Core B: boot, anc_init, then the handler/process drives. */
function handlerPath(segment: Uint8Array, counts: Counts): Pick<FirmwareDrives, "peqHandler" | "ancGainHandler" | "processEntry"> {
  const core = segCore(segment);
  const M = core.memory;
  bootOutcome(core);
  drive(core, 0x08065130, [], 2_000_000);

  // PEQ handler via its registered thunk, constructed descriptor
  // (layout per dsp-control-parameters.md §9.5), phase 0.
  const DESC = 0x04562000;
  for (let i = 0; i < 64; i += 4) M.write(DESC + i, 4, 0);
  M.write(DESC + 0, 4, 0x04573000);
  M.write(DESC + 4, 2, 0xe401);
  M.write(DESC + 6, 1, 3);
  M.write(DESC + 7, 1, 0);
  M.write(DESC + 12, 1, 1);
  M.write(DESC + 13, 1, 2);
  const peqHandler = drive(core, 0x08044068, [DESC], 5_000_000);

  // ANC gain handler (registered for msgid 0x0D33, runtime
  // 0x0805D18C), delivered directly with the proven argument
  // convention (a2 = word0, a3 = word1): word0 = 0x0D33<<16|0x063F,
  // word1 -> 12-byte block of six s16 gains. HARNESS-CONSTRUCTED
  // frame and gain block (all-zero gains); the outcome is recorded
  // whatever it is — this drive is not pinned elsewhere.
  const GAINBLK = 0x04573000;
  for (let i = 0; i < 12; i += 4) M.write(GAINBLK + i, 4, 0);
  const ancGainHandler = drive(core, 0x0805d18c, [(0x0d33 << 16) | 0x063f, GAINBLK], 2_000_000);

  // Process entry, the pinned labelled constructed ctx.
  const CTX = 0x04562800;
  for (let i = 0; i < 256; i += 4) M.write(CTX + i, 4, 0);
  M.write(CTX + 76, 4, 0x04570000);
  M.write(CTX + 80, 4, 0x04571000);
  M.write(CTX + 84, 4, 0x04572000);
  M.write(CTX + 126, 2, 0);
  const processEntry = drive(core, 0x08067608, [CTX], 5_000_000);

  addCounts(counts, core);
  return { peqHandler, ancGainHandler, processEntry };
}

export function runFirmwareDrives(segment: Uint8Array): FirmwareDrives {
  const counts: Counts = {};
  const a = streamPath(segment, counts);
  const b = handlerPath(segment, counts);
  return {
    assumptions: resolveXtensaAssumptions(true),
    assumptionExecCounts: counts,
    ...a,
    ...b,
  };
}

/* ---------------------------------------------------- feeder / capture */

/**
 * The harness feeder/capture pair. The process entry's port-buffer
 * getters compute `*(u32*)(ctx+76|80|84) + *(u16*)(ctx+126)`
 * (anc-audio-interface.md §1.2); the feeder writes sample words at
 * exactly those addresses and the capture reads them back, so
 * alignment is sample-exact by construction and by test.
 *
 * Sample encoding is a HARNESS ENCODING (the stored words'
 * Q-format is UNPINNED, §10.2): s32 = round(x * 2^31), clamped.
 */
export function encodeSample(x: number): number {
  const v = Math.round(x * 2147483648);
  return Math.max(-2147483648, Math.min(2147483647, v)) >>> 0;
}

export function decodeSample(word: number): number {
  const s = word | 0; // reinterpret as signed
  return s / 2147483648;
}

export function portAddress(core: XtensaCore, ctx: number, port: 0 | 1 | 2): number {
  const base = core.memory.read(ctx + 76 + port * 4, 4) >>> 0;
  const off = core.memory.read(ctx + 126, 2);
  return (base + off) >>> 0;
}

export function feedPeriod(core: XtensaCore, ctx: number, port: 0 | 1 | 2, samples: ArrayLike<number>): void {
  const addr = portAddress(core, ctx, port);
  for (let i = 0; i < samples.length; i++) core.memory.write(addr + i * 4, 4, encodeSample(samples[i]));
}

export function capturePeriod(core: XtensaCore, ctx: number, port: 0 | 1 | 2, n: number): Float64Array {
  const addr = portAddress(core, ctx, port);
  const out = new Float64Array(n);
  for (let i = 0; i < n; i++) out[i] = decodeSample(core.memory.read(addr + i * 4, 4));
  return out;
}
