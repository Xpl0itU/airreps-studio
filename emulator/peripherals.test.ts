/**
 * Tests for the functional peripheral models (peripherals.ts) that the
 * Task AH boot work added to the CM4 machine: the GPT free-running
 * counter at 0xA2130218 and the engine block busy bit at 0xA21E0038.
 * The contracts come from the firmware code itself (see peripherals.ts
 * header for the evidence); these tests pin the modelled behaviour.
 */
import { describe, it, expect } from "vitest";
import { Cm4Peripherals, GPT_COUNTER_ADDR, ENGINE_STATUS_ADDR, ENGINE_CMD_STATUS_ADDR, CKSYS_SWITCH_ADDR, SUBSYS_BLOCK_BASES, SUBSYS_STATUS_OFFSET, SUBSYS_READY_BIT, UPLOAD_BLOCK_BASE, UPLOAD_STATUS_OFFSET, UPLOAD_DONE_BIT } from "./peripherals";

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

  it("engine command/status (+0x0C): command reads back until completion posts status 1", () => {
    // Task AH4: the contract the flash credit check (0x081D08B4)
    // defines — the only writer writes the command 0x00010101, and
    // success is the register reading exactly 1 after the operation
    // completes. No firmware write ever posts the 1; the engine does.
    const p = new Cm4Peripherals(() => HZ);
    const t0 = 2_000_000;
    // Before any command: 0 (the credit check's "no credit" answer).
    expect(p.read(ENGINE_CMD_STATUS_ADDR, t0)).toBe(0);
    // Command write (dispatcher op 1) reads back as the command.
    expect(p.write(ENGINE_CMD_STATUS_ADDR, 4, 0x00010101, t0)).toBe(true);
    expect(p.read(ENGINE_CMD_STATUS_ADDR, t0)).toBe(0x00010101);
    // Start the operation (busy bit set, dispatcher op 2): while the
    // operation is pending the register still reads the command —
    // its bit 8 is what made the credit check return -3 in the old
    // model, where the status half was missing.
    p.write(ENGINE_STATUS_ADDR, 4, 1, t0);
    expect(p.read(ENGINE_CMD_STATUS_ADDR, t0 + 9 * cyclesPerMicro)).toBe(0x00010101);
    // At completion the SAME event clears the busy bit and posts
    // status 1 — observed through either register's read.
    expect(p.read(ENGINE_CMD_STATUS_ADDR, t0 + 10 * cyclesPerMicro)).toBe(1);
    expect(p.read(ENGINE_STATUS_ADDR, t0 + 10 * cyclesPerMicro)! & 1).toBe(0);
    // The status persists until the next command replaces it.
    expect(p.read(ENGINE_CMD_STATUS_ADDR, t0 + 900 * cyclesPerMicro)).toBe(1);
    expect(p.write(ENGINE_CMD_STATUS_ADDR, 4, 0x00010101, t0 + 1000 * cyclesPerMicro)).toBe(true);
    expect(p.read(ENGINE_CMD_STATUS_ADDR, t0 + 1000 * cyclesPerMicro)).toBe(0x00010101);
    // Sub-word writes are not claimed (none observed at this register).
    expect(p.write(ENGINE_CMD_STATUS_ADDR, 2, 1, t0)).toBe(false);
  });

  it("CKSYS clock-switch bits (+0x250): set bits self-clear after the modelled latency, independently per domain", () => {
    // Task AH4: the four sibling switch functions set bits
    // {0, 8, 16, 24} of 0xA2020250 and poll until the bit reads 0;
    // a full-boot census shows exactly one such write (bit 0) and an
    // otherwise unbounded poll in the old store-and-return model.
    const p = new Cm4Peripherals(() => HZ);
    const t0 = 3_000_000;
    expect(p.read(CKSYS_SWITCH_ADDR, t0)).toBe(0);
    // Domain A switch starts (bit 0).
    expect(p.write(CKSYS_SWITCH_ADDR, 4, 0x1, t0)).toBe(true);
    expect(p.read(CKSYS_SWITCH_ADDR, t0 + 9 * cyclesPerMicro)).toBe(0x1);
    expect(p.read(CKSYS_SWITCH_ADDR, t0 + 10 * cyclesPerMicro)).toBe(0);
    // A read-modify-write that keeps the bit set does not restart
    // the timer (the sibling functions write back what they read).
    p.write(CKSYS_SWITCH_ADDR, 4, 0x100, t0 + 20 * cyclesPerMicro); // domain B (bit 8)
    p.write(CKSYS_SWITCH_ADDR, 4, 0x100, t0 + 25 * cyclesPerMicro); // RMW, bit still set
    expect(p.read(CKSYS_SWITCH_ADDR, t0 + 29 * cyclesPerMicro)).toBe(0x100);
    expect(p.read(CKSYS_SWITCH_ADDR, t0 + 30 * cyclesPerMicro)).toBe(0);
    // Non-switch bits are stored verbatim and never self-clear.
    p.write(CKSYS_SWITCH_ADDR, 4, 0x2, t0 + 40 * cyclesPerMicro);
    expect(p.read(CKSYS_SWITCH_ADDR, t0 + 5000 * cyclesPerMicro)).toBe(0x2);
    // A write clearing a busy bit cancels its switch immediately.
    p.write(CKSYS_SWITCH_ADDR, 4, 0x10000, t0 + 6000 * cyclesPerMicro); // domain C (bit 16)
    p.write(CKSYS_SWITCH_ADDR, 4, 0x0, t0 + 6001 * cyclesPerMicro);
    expect(p.read(CKSYS_SWITCH_ADDR, t0 + 6002 * cyclesPerMicro)).toBe(0);
    // Sub-word writes are not claimed (the switch functions use words).
    expect(p.write(CKSYS_SWITCH_ADDR, 1, 1, t0)).toBe(false);
  });

  it("subsystem block ready status (+0x28 bit 5): not ready until configured and settled; writes restart the settle", () => {
    // Task AH4: the commit helper (flash 0x081CC1CA) polls +0x28
    // bit 5 of the block family (bases in the flash table at
    // 0x0830C24C) before writing +0x04; a boot census shows +0x28
    // is never written by firmware — it is the block's own ready
    // status, posted after configuration settles.
    const p = new Cm4Peripherals(() => HZ);
    const [b0, b1] = SUBSYS_BLOCK_BASES;
    const status = (base: number) => (base + SUBSYS_STATUS_OFFSET) >>> 0;
    const t0 = 4_000_000;
    // Never configured: not ready.
    expect(p.read(status(b0), t0)).toBe(0);
    // Configure block 0 (writes are observed, not claimed: the
    // caller keeps the values in its generic store).
    expect(p.write(b0 + 0x14, 4, 0x01010801, t0)).toBe(false);
    expect(p.read(status(b0), t0 + 9 * cyclesPerMicro)).toBe(0);
    expect(p.read(status(b0), t0 + 10 * cyclesPerMicro)).toBe(1 << SUBSYS_READY_BIT);
    // Block 1 is unaffected by block 0's configuration.
    expect(p.read(status(b1), t0 + 10 * cyclesPerMicro)).toBe(0);
    // A further write restarts the settle (configuration bursts).
    p.write(b0 + 0x04, 4, 5, t0 + 20 * cyclesPerMicro);
    expect(p.read(status(b0), t0 + 29 * cyclesPerMicro)).toBe(0);
    expect(p.read(status(b0), t0 + 30 * cyclesPerMicro)).toBe(1 << SUBSYS_READY_BIT);
    // Writes outside the register span do not touch the model.
    expect(p.read(status(b0), t0 + 30 * cyclesPerMicro)).toBe(1 << SUBSYS_READY_BIT);
    expect(p.write(b0 + 0x400, 4, 1, t0 + 31 * cyclesPerMicro)).toBe(false);
    expect(p.read(status(b0), t0 + 32 * cyclesPerMicro)).toBe(1 << SUBSYS_READY_BIT);
  });

  it("upload block completion status (+0x9E4 bit 9): posted after the programming sequence settles", () => {
    // Task AH4: the boot uploads a program through the block at
    // 0xA2110000 (address port +0x330, data port +0x334, command
    // +0x318) and then polls +0x9E4 bit 9 (flash 0x081E1ACC); a
    // boot census shows the register is read only by that poll
    // and never written by firmware.
    const p = new Cm4Peripherals(() => HZ);
    const statusAddr = (UPLOAD_BLOCK_BASE + UPLOAD_STATUS_OFFSET) >>> 0;
    const t0 = 5_000_000;
    expect(p.read(statusAddr, t0)).toBe(0);
    // A long upload burst: the bit stays 0 while writes continue
    // (each write restarts the settle) and posts after the last.
    p.write(UPLOAD_BLOCK_BASE + 0x330, 4, 0x01010000, t0);
    p.write(UPLOAD_BLOCK_BASE + 0x334, 4, 0xe1a00001, t0 + 5 * cyclesPerMicro);
    p.write(UPLOAD_BLOCK_BASE + 0x318, 4, 0x0b160002, t0 + 6 * cyclesPerMicro);
    expect(p.read(statusAddr, t0 + 15 * cyclesPerMicro)).toBe(0);
    expect(p.read(statusAddr, t0 + 16 * cyclesPerMicro)).toBe(1 << UPLOAD_DONE_BIT);
    // Other status bits are never posted.
    expect(p.read(statusAddr, t0 + 100 * cyclesPerMicro)).toBe(1 << UPLOAD_DONE_BIT);
  });
});
