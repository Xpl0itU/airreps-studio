/**
 * Benchmark harness for the local AB1571AM firmware emulator.
 *
 * Runs named firmware functions on the cycle-counting core (machine.ts /
 * cm4.ts) with fixed inputs and reports cycles + modelled microseconds at a
 * stated clock — the maintainer's before/after optimisation workflow.
 * Every sample benchmark also VERIFIES its result against an independent
 * reference, so a timing number is never reported for a wrong answer.
 *
 * Clocks: cycles are primary. Microseconds use the timing model's default
 * CM4 clock of 208 MHz (PUBLIC-DOC maximum; docs/timing-model.md §1) unless
 * overridden — the firmware's actual DVFS operating point is UNKNOWN.
 */
import { Ab1571Machine } from "../machine";
import { aes128EncryptBlock } from "../aes";
import { crc8Airoha } from "../../src/lib/fota";

export const DEFAULT_CLOCK_HZ = 208_000_000;

// Firmware-proven function addresses (S865 stock CC image; decomp/)
export const ADDR = {
  crc8: 0x081f7e14,
  nvdmCksumSection: 0x081e64c0,
  scatterCopy: 0x081ca180,
  scatterZero: 0x081ca190,
  // MagicPairing module (S865, v1.5.0 ULTRA image): base 0x0822F300
  mpSivEncrypt: 0x0822f300 + 0x306,
};

const SCRATCH = 0x04010000; // SYSRAM scratch (below the boot stack top)
const STACK_TOP = 0x0402f000;

export interface BenchResult {
  name: string;
  cycles: number;
  instructions: number;
  microseconds: number;
  verified: boolean;
  detail: string;
}

/** A machine in function-call mode: flat raw image, faults throw (fail loudly). */
export function makeFunctionMachine(raw: Uint8Array): Ab1571Machine {
  const m = new Ab1571Machine();
  m.rawImage = raw;
  m.core.faultsAsExceptions = false;
  return m;
}

function writeBytes(m: Ab1571Machine, addr: number, bytes: Uint8Array): void {
  for (let i = 0; i < bytes.length; i++) m.write(addr + i, 1, bytes[i]);
}
function readBytes(m: Ab1571Machine, addr: number, n: number): Uint8Array {
  const out = new Uint8Array(n);
  for (let i = 0; i < n; i++) out[i] = m.read(addr + i, 1).value;
  return out;
}

function finish(name: string, r: { cycles: number; instructions: number }, clockHz: number, verified: boolean, detail: string): BenchResult {
  return { name, cycles: r.cycles, instructions: r.instructions, microseconds: (r.cycles / clockHz) * 1e6, verified, detail };
}

/** CRC-8 (poly 0x31, bit-reversed result) over a fixed 64-byte buffer. */
export function benchCrc8(raw: Uint8Array, clockHz = DEFAULT_CLOCK_HZ): BenchResult {
  const m = makeFunctionMachine(raw);
  const data = new Uint8Array(64);
  for (let i = 0; i < data.length; i++) data[i] = (i * 37 + 11) & 0xff;
  writeBytes(m, SCRATCH, data);
  const r = m.core.callFunction(ADDR.crc8, [SCRATCH, data.length, 0], { sp: STACK_TOP, maxCycles: 1_000_000 });
  const expected = crc8Airoha(data);
  return finish("crc8", r, clockHz, (r.r0 & 0xff) === expected,
    `firmware=0x${(r.r0 & 0xff).toString(16).padStart(2, "0")} reference=0x${expected.toString(16).padStart(2, "0")} over ${data.length} bytes`);
}

/** Independent TS reimplementation of the NVDM section checksum semantics. */
export function nvdmChecksumPair(record: Uint8Array): [number, number] {
  const namesEnd = 20 + record[6] + record[7];
  const sections = [record.subarray(1, 20), record.subarray(20, namesEnd), record.subarray(namesEnd)];
  let even = 0, odd = 0;
  for (const s of sections) for (let i = 0; i < s.length; i++) { if (i % 2 === 0) even += s[i]; else odd += s[i]; }
  return [even % 256, odd % 256];
}

/** Parse the first NVDM record out of a raw image (NVDM at raw 0x245000). */
export function firstNvdmRecord(raw: Uint8Array): { record: Uint8Array; stored: [number, number] } {
  const NVDM_START = 0x245000;
  if (new TextDecoder().decode(raw.subarray(NVDM_START, NVDM_START + 4)) !== "NVDM") throw new Error("NVDM magic not found");
  const pos = NVDM_START + 12;
  if (raw[pos] !== 0xfc) throw new Error("first NVDM record marker 0xFC not found");
  const gLen = raw[pos + 6], iLen = raw[pos + 7];
  const size = raw[pos + 8] | (raw[pos + 9] << 8);
  const dataEnd = pos + 20 + gLen + iLen + size;
  return { record: raw.subarray(pos, dataEnd), stored: [raw[dataEnd], raw[dataEnd + 1]] };
}

/** NVDM checksum: chain the firmware section routine over one real record. */
export function benchNvdmCksum(raw: Uint8Array, clockHz = DEFAULT_CLOCK_HZ): BenchResult {
  const m = makeFunctionMachine(raw);
  const { record, stored } = firstNvdmRecord(raw);
  const namesEnd = 20 + record[6] + record[7];
  const sections = [record.subarray(1, 20), record.subarray(20, namesEnd), record.subarray(namesEnd)];
  let acc = 0, cycles = 0, instructions = 0;
  let off = 0;
  for (const s of sections) {
    writeBytes(m, SCRATCH + off, s);
    const r = m.core.callFunction(ADDR.nvdmCksumSection, [acc, SCRATCH + off, s.length], { sp: STACK_TOP, maxCycles: 1_000_000 });
    acc = r.r0 & 0xffff;
    cycles += r.cycles; instructions += r.instructions;
    off += s.length;
  }
  const pair: [number, number] = [acc & 0xff, (acc >> 8) & 0xff];
  const ok = pair[0] === stored[0] && pair[1] === stored[1];
  return finish("nvdm_cksum", { cycles, instructions }, clockHz, ok,
    `record ${record.length} bytes in 3 sections; firmware pair=${pair.map((b) => b.toString(16).padStart(2, "0")).join("")} stored=${stored.map((b) => b.toString(16).padStart(2, "0")).join("")}`);
}

/** scatter_copy leaf (non-AAPCS args: r1=src, r2=dst, r3=end-of-dst). */
export function benchScatterCopy(raw: Uint8Array, clockHz = DEFAULT_CLOCK_HZ): BenchResult {
  const m = makeFunctionMachine(raw);
  const data = new Uint8Array(256);
  for (let i = 0; i < data.length; i++) data[i] = (i * 13 + 7) & 0xff;
  const SRC = SCRATCH, DST = 0x04020000;
  writeBytes(m, SRC, data);
  const r = m.core.callFunction(ADDR.scatterCopy, [0, SRC, DST, DST + data.length], { sp: STACK_TOP, maxCycles: 1_000_000 });
  const out = readBytes(m, DST, data.length);
  const ok = out.every((b, i) => b === data[i]);
  return finish("scatter_copy", r, clockHz, ok, `${data.length} bytes copied, byte-exact=${ok}`);
}

// AES-SIV ground truth from the Python reference implementation
// (scripts/magicpairing/unicorn_harness.py ref_siv_encrypt), generated
// 2026-12-12: key 00..1f, plaintext 40..5f (32 bytes, Msg2-sized).
export const SIV_VECTOR = {
  key: Uint8Array.from({ length: 32 }, (_, i) => i),
  pt: Uint8Array.from({ length: 32 }, (_, i) => 0x40 + i),
  ct: Uint8Array.from(Buffer.from("bfe92235f46cb10ad2f73bc497221af75502ef3374a79f26390a9ca48ed6bbab91e8c35fdcebcdc05d999b606252d750", "hex")),
};

/**
 * AES-SIV encrypt of a 32-byte input via the MagicPairing module function.
 * The module's call chain runs through firmware veneers into scatter-loaded
 * SYSRAM code, so the real boot init runs first (2M cycles — the scatter
 * copy completes in the first tens of thousands) before the call.
 */
export function benchSiv(rawV150: Uint8Array, clockHz = DEFAULT_CLOCK_HZ): BenchResult {
  const m = new Ab1571Machine();
  m.bootRawFlat(rawV150);
  // Run the real boot init until main() is reached (scatter copy + pre-main
  // complete by then); stop there so no runtime state pollutes the call.
  const MAIN = 0x08261abc;
  for (let i = 0; i < 5_000_000 && m.core.pc !== MAIN; i++) {
    const before = m.core.cycles;
    m.core.step();
    void before;
    if (m.core.halted) break;
  }
  // Return the core to a clean thread-mode state for the function call;
  // RAM (including the scatter-loaded code) persists, execution state resets.
  m.core.ipsr = 0;
  m.core.primask = 0;
  m.core.basepri = 0;
  m.core.control = 0;
  m.core.halted = null;
  m.core.lockup = false;
  m.core.faultsAsExceptions = false;
  // Buffers live in the RAM2 window: SYSRAM holds scatter-loaded code after
  // boot, so SYSRAM scratch would corrupt the very veneers being called.
  const KEY = 0x14210000, PT = KEY + 0x100, OUT = KEY + 0x200;
  writeBytes(m, KEY, SIV_VECTOR.key);
  writeBytes(m, PT, SIV_VECTOR.pt);
  // Call with the same service boundary the Unicorn harness uses: the
  // module code executes for real; fw_aes_encrypt (whose firmware path
  // descends into RTOS-layer calls needing a live OS context) and malloc
  // are serviced at their entry points, exactly as
  // scripts/magicpairing/unicorn_harness.py stubs them.
  const FW_AES = 0x081fc5bc, FW_MALLOC = 0x083096b0;
  let heap = 0x14211000;
  const c = m.core;
  c.sp = 0x1422f000;
  c.r[0] = KEY; c.r[1] = PT; c.r[2] = SIV_VECTOR.pt.length; c.r[3] = OUT;
  c.lr = 0xffffffff;
  c.pc = ADDR.mpSivEncrypt;
  const c0 = c.cycles, i0 = c.instructions;
  let aesCalls = 0;
  while (c.pc !== 0xfffffffe) {
    if (c.cycles - c0 > 50_000_000) throw new Error("siv_encrypt: cycle budget exceeded");
    if (c.pc === FW_AES) {
      const outB = m.read(c.r[0], 4).value, inB = m.read(c.r[1], 4).value, keyB = m.read(c.r[2], 4).value;
      const ct = aes128EncryptBlock(readBytes(m, keyB, 16), readBytes(m, inB, 16));
      writeBytes(m, outB, ct);
      aesCalls++;
      c.pc = c.lr & ~1;
      continue;
    }
    if (c.pc === FW_MALLOC) {
      const size = (c.r[0] + 15) & ~15;
      c.r[0] = heap;
      heap += size;
      c.pc = c.lr & ~1;
      continue;
    }
    c.step();
    if (c.halted) throw new Error(`siv_encrypt halted: ${c.halted} ${c.faultInfo}`);
  }
  const r = { cycles: c.cycles - c0, instructions: c.instructions - i0 };
  const out = readBytes(m, OUT, SIV_VECTOR.ct.length);
  const ok = out.every((b, i) => b === SIV_VECTOR.ct[i]);
  return finish("siv_encrypt", r, clockHz, ok,
    `32-byte input -> 48-byte SIV output; matches Python reference=${ok}; ${aesCalls} AES block ops serviced at the fw_aes_encrypt boundary (harness parity)`);
}

export function formatBench(r: BenchResult): string {
  return `${r.name.padEnd(14)} cycles=${String(r.cycles).padStart(9)}  instr=${String(r.instructions).padStart(8)}  time=${r.microseconds.toFixed(2)} µs @208MHz  verified=${r.verified}  ${r.detail}`;
}
