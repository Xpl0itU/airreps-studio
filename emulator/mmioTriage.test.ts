/**
 * Task CM — MMIO triage regression tests.
 *
 * Pins the contracts and defect fixes from the reached-but-
 * unmodelled register-family triage (docs/emulator-completeness-
 * audit.md §4): lane-accurate generic MMIO/PPB/cache accesses,
 * the DWT block, peripheral models 9-15, the DSP C-space
 * windows, the DSP GPT channel counters, the first-touch MMIO
 * summary, and SoC sharing of the 0xA0000000 aperture.
 */
import { describe, it, expect } from "vitest";
import {
  Cm4Peripherals, A208_COMMIT_ADDR, A21F_BLOCK_BASE, A224_HANDSHAKE_ADDRS,
  A00C_BLOCK_BASE, A002_BUSY_ADDR, GPT_CHANNEL_BASE, GPT_STATUS_PAGE,
} from "./peripherals";
import { Ab1571Machine } from "./machine";
import { Ab1571Soc } from "./soc";
import { XtensaCore } from "./xtensa";

const HZ = 208_000_000;
const cyclesPerMicro = HZ / 1_000_000;

describe("Task CM peripheral models 9-14", () => {
  it("A208 commit (+0x74): bit 0 write posts busy bit 8 for the modelled latency; bit 8 cannot be latched", () => {
    const p = new Cm4Peripherals(() => HZ);
    const t0 = 1_000_000;
    expect(p.read(A208_COMMIT_ADDR, t0)).toBe(0);
    // Commit helper form: RMW-OR bit 0 (with a config bit kept).
    expect(p.write(A208_COMMIT_ADDR, 4, 0x101, t0)).toBe(true);
    // Busy posted; the written bit 8 was masked, not stored —
    // after the latency only the firmware-owned bits remain.
    expect(p.read(A208_COMMIT_ADDR, t0 + 9 * cyclesPerMicro)).toBe(0x101);
    expect(p.read(A208_COMMIT_ADDR, t0 + 10 * cyclesPerMicro)).toBe(0x001);
    // A second commit re-triggers even though bit 0 stayed set.
    p.write(A208_COMMIT_ADDR, 4, 0x001, t0 + 20 * cyclesPerMicro);
    expect(p.read(A208_COMMIT_ADDR, t0 + 29 * cyclesPerMicro)! & 0x100).toBe(0x100);
    expect(p.read(A208_COMMIT_ADDR, t0 + 30 * cyclesPerMicro)! & 0x100).toBe(0);
  });

  it("A21F set/clear/status banks verify exactly as the sysram helpers require", () => {
    const p = new Cm4Peripherals(() => HZ);
    const status0 = A21F_BLOCK_BASE + 0x100;
    const status1 = A21F_BLOCK_BASE + 0x110;
    expect(p.read(status0, 0)).toBe(0);
    p.write(A21F_BLOCK_BASE + 0x104, 4, 1 << 5, 0); // set irq 5
    expect(p.read(status0, 0)).toBe(1 << 5);
    p.write(A21F_BLOCK_BASE + 0x114, 4, 1 << 3, 0); // set irq 35
    expect(p.read(status1, 0)).toBe(1 << 3);
    p.write(A21F_BLOCK_BASE + 0x108, 4, 1 << 5, 0); // clear irq 5
    expect(p.read(status0, 0)).toBe(0);
    // Status banks are hardware-owned: direct writes do not latch.
    p.write(status0, 4, 0xffffffff, 0);
    expect(p.read(status0, 0)).toBe(0);
    // DSP pending banks read 0 (no source yet); clear masks are safe.
    expect(p.read(A21F_BLOCK_BASE + 0x200, 0)).toBe(0);
    p.write(A21F_BLOCK_BASE + 0x208, 4, ~(1 << 7), 0);
    expect(p.read(A21F_BLOCK_BASE + 0x200, 0)).toBe(0);
  });

  it("A224 handshake: write 1 posts 0x101, write saved value posts 0", () => {
    const p = new Cm4Peripherals(() => HZ);
    const [a, b] = A224_HANDSHAKE_ADDRS;
    const t0 = 2_000_000;
    expect(p.read(a, t0)).toBe(0);
    p.write(a, 4, 1, t0);
    expect(p.read(a, t0 + 9 * cyclesPerMicro)).toBe(0);
    expect(p.read(a, t0 + 10 * cyclesPerMicro)).toBe(0x101);
    p.write(a, 4, 0x55, t0 + 20 * cyclesPerMicro);
    expect(p.read(a, t0 + 29 * cyclesPerMicro)).toBe(0x101);
    expect(p.read(a, t0 + 30 * cyclesPerMicro)).toBe(0);
    // The sibling register is independent.
    expect(p.read(b, t0 + 30 * cyclesPerMicro)).toBe(0);
  });

  it("A00C settle status +0x80 posts after configuration writes", () => {
    const p = new Cm4Peripherals(() => HZ);
    const status = A00C_BLOCK_BASE + 0x80;
    const t0 = 3_000_000;
    expect(p.read(status, t0)).toBe(0);
    p.write(A00C_BLOCK_BASE + 0x7c, 4, 0x1234, t0);
    expect(p.read(status, t0 + 9 * cyclesPerMicro)).toBe(0);
    expect(p.read(status, t0 + 10 * cyclesPerMicro)).toBe(1);
  });

  it("A002 busy bit +0x04 bit 4 self-clears; other bits stored", () => {
    const p = new Cm4Peripherals(() => HZ);
    const t0 = 4_000_000;
    p.write(A002_BUSY_ADDR, 4, 0x13, t0);
    expect(p.read(A002_BUSY_ADDR, t0 + 9 * cyclesPerMicro)).toBe(0x13);
    expect(p.read(A002_BUSY_ADDR, t0 + 10 * cyclesPerMicro)).toBe(0x03);
  });

  it("IRQ status bases read hardware-owned 0; A205 identity registers read the code-proven constants", () => {
    const p = new Cm4Peripherals(() => HZ);
    expect(p.read(0xa0010000, 0)).toBe(0);
    expect(p.read(0xa00a0000, 0)).toBe(0);
    p.write(0xa0010000, 4, 0xffffffff, 0);
    expect(p.read(0xa0010000, 0)).toBe(0);
    expect(p.read(0xa2050028, 0)).toBe(0x0de517ab);
    expect(p.read(0xa2050038, 0)).toBe(0x0f1faa4e);
    expect(p.read(0xa2050004, 0)).toBe(0);
  });

  it("GPT counters cover every channel page; common status reads hardware-owned 0", () => {
    const p = new Cm4Peripherals(() => HZ);
    for (let ch = 0; ch <= 4; ch++) {
      const addr = GPT_CHANNEL_BASE + ch * 0x100 + 0x18;
      expect(p.read(addr, HZ)).toBe(32768);
      // Counter writes cannot latch a fabricated value.
      p.write(addr, 4, 0xdeadbeef, HZ);
      expect(p.read(addr, HZ)).toBe(32768);
    }
    expect(p.read(GPT_STATUS_PAGE + 0x20, 0)).toBe(0);
    expect(p.read(GPT_STATUS_PAGE + 0x24, 0)).toBe(0);
    p.write(GPT_STATUS_PAGE + 0x20, 4, 0xffffffff, 0);
    expect(p.read(GPT_STATUS_PAGE + 0x20, 0)).toBe(0);
  });

  it("CCNI symmetry: DSP doorbell posts pending + IRQ; in-service retires pending both ways", () => {
    const p = new Cm4Peripherals(() => HZ);
    let irqs = 0;
    p.ccniLink = {
      readTxPayload: () => [0, 0],
      writeRxPayload: () => {},
      pendIrq: () => { irqs++; },
    };
    // DSP-initiated send (DSP file 0x17840): busy check, doorbell.
    expect(p.read(0xa221000c, 0)).toBe(0);
    p.write(0xa2210004, 4, 1 << 2, 0);
    expect(p.ccniPendingWord).toBe(1 << 2);
    expect(irqs).toBe(1);
    expect(p.read(0xa2210004, 0)).toBe(0); // doorbell reads 0
    // CM4 dispatcher in-service handshake retires it.
    p.write(0xa2210000, 4, 1 << 2, 0);
    expect(p.ccniPendingWord).toBe(0);
    // CM4 -> DSP: ring, then DSP-side in-service retires busy.
    p.write(0xa2200004, 4, 1 << 1, 0);
    expect(p.ccniBusyWord).toBe(1 << 1);
    p.write(0xa2200000, 4, 1 << 1, 0);
    expect(p.ccniBusyWord).toBe(0);
    // Pending word is hardware-owned from the DSP side too.
    p.write(0xa221000c, 4, 0xffffffff, 0);
    expect(p.ccniPendingWord).toBe(0);
  });

  it("sub-word writes to modelled registers splice lanes instead of vanishing", () => {
    const p = new Cm4Peripherals(() => HZ);
    p.write(0xa21e0038, 4, 0x30, 0);
    expect(p.write(0xa21e0039, 1, 0xab, 0)).toBe(true);
    expect(p.read(0xa21e0038, 0)).toBe(0xab30);
    expect(p.read(0xa21e0039, 0, 1)).toBe(0xab);
  });
});

describe("Task CM machine lane accuracy + DWT", () => {
  it("generic MMIO sub-word accesses splice and slice lanes", () => {
    const m = new Ab1571Machine();
    m.write(0xa2080040, 4, 0x11223344);
    expect(m.read(0xa2080041, 1).value).toBe(0x33);
    expect(m.read(0xa2080042, 2).value).toBe(0x1122);
    m.write(0xa2080041, 1, 0xab);
    expect(m.read(0xa2080040, 4).value).toBe(0x1122ab44);
    m.write(0xa212056a, 1, 0x5a);
    expect(m.read(0xa2120568, 4).value).toBe(0x005a0000);
  });

  it("cache-control and PPB fallback accesses are lane-accurate and logged", () => {
    const m = new Ab1571Machine();
    m.write(0xe0180000, 4, 0xdeadbeef);
    m.write(0xe0180001, 1, 0x00);
    expect(m.read(0xe0180000, 4).value).toBe(0xdead00ef);
    expect(m.mmioLog.has(0xe0180000)).toBe(true);
    m.write(0xe000ed2c, 4, 0); // HFSR W1C sanity: no throw
    expect(m.mmioLog.has(0xe000ed2c)).toBe(true);
  });

  it("DWT block is mapped: CTRL reports NUMCOMP, comparators store-and-return", () => {
    const m = new Ab1571Machine();
    expect(m.read(0xe0001000, 4).value >>> 28).toBe(4);
    m.write(0xe0001020, 4, 0x081cecdc); // COMP0
    m.write(0xe0001024, 4, 3); // MASK0
    m.write(0xe0001028, 4, 5); // FUNCTION0
    expect(m.read(0xe0001020, 4).value).toBe(0x081cecdc);
    expect(m.read(0xe0001024, 4).value).toBe(3);
    expect(m.read(0xe0001028, 4).value).toBe(5);
    // CTRL enable bit stores; NUMCOMP nibble stays hardware-owned.
    m.write(0xe0001000, 4, 0xffffffff);
    expect(m.read(0xe0001000, 4).value).toBe(0x4fffffff);
  });

  it("vendor PPB state words at 0xE0101000/0xE0101004 read 0 (Task CW)", () => {
    // Census (Task CW): exactly one referencing instruction in the S865
    // app image (0x081E56DE, diagnostic fn 0x081E5678) reads both words
    // and passes them only to a log call; no writer anywhere. READ-ONLY
    // HW STATE, read 0 — same disposition as the GPT status-page words.
    const m = new Ab1571Machine();
    expect(m.read(0xe0101000, 4).value).toBe(0);
    expect(m.read(0xe0101004, 4).value).toBe(0);
  });
});

describe("Task CM DSP windows + sharing", () => {
  it("C000 and C90x sibling windows are store-and-return bounded; rest of C-space faults both ways", () => {
    const core = new XtensaCore();
    const M = core.memory;
    expect(M.read(0xc00011f8, 4)).toBe(0);
    M.write(0xc0000004, 4, 0x12345678);
    expect(M.read(0xc0000004, 4)).toBe(0x12345678);
    M.write(0xc0000005, 1, 0xab);
    expect(M.read(0xc0000004, 4)).toBe(0x1234ab78);
    for (const base of [0xc9000000, 0xc9020000, 0xc9030000, 0xc9040000, 0xc9050000]) {
      M.write(base + 0x74, 4, 0x3ff);
      expect(M.read(base + 0x74, 4)).toBe(0x3ff);
    }
    expect(M.read(0xc9050600, 4)).toBe(0);
    // Unsettled / unreferenced C-space: fail loud on read and write.
    expect(() => M.read(0xc0002000, 4)).toThrow();
    expect(() => M.write(0xc0002000, 4, 1)).toThrow();
    expect(() => M.read(0xc9060000, 4)).toThrow();
    expect(() => M.write(0xc9060000, 4, 1)).toThrow();
    expect(() => M.write(0xc9012000, 4, 1)).toThrow();
  });

  it("DSP GPT counters: second channel runs, writes cannot latch", () => {
    const core = new XtensaCore();
    core.cycles = core.clockHz; // one modelled second
    expect(core.memory.read(0xa2130218, 4)).toBe(32768);
    expect(core.memory.read(0xa2130418, 4)).toBe(32768);
    core.memory.write(0xa2130418, 4, 0xdeadbeef);
    expect(core.memory.read(0xa2130418, 4)).toBe(32768);
  });

  it("first-touch summary survives chronological-log saturation", () => {
    const core = new XtensaCore();
    for (let i = 0; i < 5000; i++) core.memory.read(0xa2130218, 4);
    core.memory.read(0xc00011f8, 4);
    expect(core.mmioLog.length).toBe(4096);
    const summary = core.mmioSummary();
    expect(summary.find((e) => e.addr === 0xa2130218)?.count).toBe(5000);
    expect(summary.find((e) => e.addr === 0xc00011f8)?.count).toBe(1);
  });

  it("SoC: DSP A-window accesses reach the machine's modelled registers, not a shadow store", () => {
    const soc = new Ab1571Soc();
    soc.dsp.attachXtensa(new Uint8Array(0x1000));
    const dspMem = soc.dsp.xtensa!.memory;
    // DSP-initiated CCNI send: doorbell posts the real pending word.
    dspMem.write(0xa2210004, 4, 1 << 3);
    expect(soc.machine.peripherals.ccniPendingWord).toBe(1 << 3);
    expect(dspMem.read(0xa221000c, 4)).toBe(1 << 3);
    // A config write from the DSP is visible to the CM4 machine.
    dspMem.write(0xa2080040, 4, 0x1a850080);
    expect(soc.machine.read(0xa2080040, 4).value).toBe(0x1a850080);
    // And the machine's first-touch log records the DSP touch.
    expect(soc.machine.mmioLog.has(0xa2210004)).toBe(true);
  });
});
