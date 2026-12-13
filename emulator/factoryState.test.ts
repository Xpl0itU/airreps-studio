/**
 * Task BO — the synthetic factory-state affordance's mechanics.
 *
 * The security registers (the SPI flash part's three 256-byte
 * OTP pages) are genuine factory state the corpus does not
 * hold, and Task BO's dispatch map (docs/fault-model.md)
 * proved the firmware exposes no host route to them — so no
 * Studio capture button exists. What exists instead is this
 * explicitly-labelled emulator-only affordance for EXPLORATION
 * runs past the factory-config reader's wall.
 *
 * These tests pin ONLY the affordance's mechanics: off by
 * default (blank store, flag clear), and when deliberately
 * enabled, a deterministic recognisable fill with the flag
 * set. No boot is run under synthetic state here, and no
 * pinned boot test, gate, or the custom-firmware build may
 * enable it: a trajectory produced under it is exploratory
 * and is never evidence about the genuine boot.
 */
import { describe, it, expect } from "vitest";
import { Ab1571Machine } from "./machine";

const PATTERN = "SYNTHETIC-FACTORY-STATE!";

describe("synthetic factory state (Task BO affordance)", () => {
  it("is off by default: store blank (all 0xFF), flag clear", () => {
    const m = new Ab1571Machine();
    expect(m.syntheticFactoryState).toBe(false);
    expect(m.securityRegisters.length).toBe(0x300);
    expect(m.securityRegisters.every((b) => b === 0xff)).toBe(true);
  });

  it("useSyntheticFactoryState fills the repeating labelled pattern and sets the flag", () => {
    const m = new Ab1571Machine();
    m.useSyntheticFactoryState();
    expect(m.syntheticFactoryState).toBe(true);
    for (let i = 0; i < m.securityRegisters.length; i++) {
      expect(m.securityRegisters[i]).toBe(PATTERN.charCodeAt(i % PATTERN.length));
    }
    // The wall byte (register 2, offset 0xA3 = store index
    // 0x1A3) is non-0xFF under the pattern — the one property
    // that makes the affordance useful for exploration.
    expect(m.securityRegisters[0x1a3]).not.toBe(0xff);
    // The fill is visibly synthetic in any hexdump: it decodes
    // as the labelling string from offset 0.
    expect(new TextDecoder().decode(m.securityRegisters.subarray(0, PATTERN.length))).toBe(PATTERN);
  });

  it("is deterministic: two machines produce identical fills", () => {
    const a = new Ab1571Machine();
    const b = new Ab1571Machine();
    a.useSyntheticFactoryState();
    b.useSyntheticFactoryState();
    expect(a.securityRegisters).toEqual(b.securityRegisters);
  });
});
