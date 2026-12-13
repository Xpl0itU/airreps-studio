/**
 * Tests for the functional peripheral models (peripherals.ts) that the
 * Task AH boot work added to the CM4 machine: the GPT free-running
 * counter at 0xA2130218 and the engine block busy bit at 0xA21E0038.
 * The contracts come from the firmware code itself (see peripherals.ts
 * header for the evidence); these tests pin the modelled behaviour.
 */
import { describe, it, expect } from "vitest";
import { Cm4Peripherals, GPT_COUNTER_ADDR, ENGINE_STATUS_ADDR } from "./peripherals";

const HZ = 208_000_000;
const cyclesPerMicro = HZ / 1_000_000;

describe("Cm4Peripherals", () => {
  it("GPT counter advances monotonically in microseconds at the core clock", () => {
    const p = new Cm4Peripherals(() => HZ);
    expect(p.read(GPT_COUNTER_ADDR, 0)).toBe(0);
    expect(p.read(GPT_COUNTER_ADDR, cyclesPerMicro)).toBe(1);
    expect(p.read(GPT_COUNTER_ADDR, cyclesPerMicro * 1500)).toBe(1500);
    // Unmodelled addresses fall through to the machine's generic MMIO.
    expect(p.read(0xa2130200, 0)).toBeNull();
    expect(p.read(0xa21e0000, 0)).toBeNull();
  });

  it("engine busy bit: set by a word write of 1, self-clears after the modelled latency", () => {
    const p = new Cm4Peripherals(() => HZ);
    const t0 = 1_000_000;
    expect(p.read(ENGINE_STATUS_ADDR, t0)).toBe(0);
    expect(p.write(ENGINE_STATUS_ADDR, 4, 1, t0)).toBe(true);
    expect(p.engineBusy).toBe(true);
    // Still busy just before the latency elapses.
    expect(p.read(ENGINE_STATUS_ADDR, t0 + 9 * cyclesPerMicro)! & 1).toBe(1);
    // Cleared once the modelled 10 µs completion latency has passed —
    // this is the transition the firmware's register-wait polls for.
    expect(p.read(ENGINE_STATUS_ADDR, t0 + 10 * cyclesPerMicro)! & 1).toBe(0);
    expect(p.engineBusy).toBe(false);
    // Stays cleared.
    expect(p.read(ENGINE_STATUS_ADDR, t0 + 500 * cyclesPerMicro)! & 1).toBe(0);
  });

  it("engine status: other bits are stored verbatim; a write clearing bit 0 leaves the block idle", () => {
    const p = new Cm4Peripherals(() => HZ);
    const t0 = 5_000;
    p.write(ENGINE_STATUS_ADDR, 4, 0x30, t0);
    expect(p.engineBusy).toBe(false);
    expect(p.read(ENGINE_STATUS_ADDR, t0)).toBe(0x30);
    p.write(ENGINE_STATUS_ADDR, 4, 0x31, t0);
    expect(p.engineBusy).toBe(true);
    // While busy, bit 0 reads back set and the stored bits are intact.
    expect(p.read(ENGINE_STATUS_ADDR, t0)).toBe(0x31);
    // After completion only bit 0 changes.
    expect(p.read(ENGINE_STATUS_ADDR, t0 + 20 * cyclesPerMicro)).toBe(0x30);
    // Sub-word writes are not claimed by the model (none are observed
    // at this register in the boot trace).
    expect(p.write(ENGINE_STATUS_ADDR, 1, 1, t0)).toBe(false);
  });
});
