/**
 * Tests for the functional peripheral models (peripherals.ts) that the
 * Task AH boot work added to the CM4 machine: the GPT free-running
 * counter at 0xA2130218 and the engine block busy bit at 0xA21E0038.
 * The contracts come from the firmware code itself (see peripherals.ts
 * header for the evidence); these tests pin the modelled behaviour.
 */
import { describe, it, expect } from "vitest";
import { Cm4Peripherals, GPT_COUNTER_ADDR, GPT2_COUNTER_ADDR, ENGINE_STATUS_ADDR, ENGINE_CMD_STATUS_ADDR, CKSYS_SWITCH_ADDR, SUBSYS_BLOCK_BASES, SUBSYS_STATUS_OFFSET, SUBSYS_READY_BIT, UPLOAD_BLOCK_BASE, UPLOAD_STATUS_OFFSET, UPLOAD_DONE_BIT, OP_BLOCK_BASE, OP_CTRL_STATUS_OFFSET, OP_STATUS2_OFFSET, OP_CTRL_OFFSET, OP_CTRL_DONE_BIT, OP_REQUEST_MASK, OP_ACK_MASK, OP_DONE_BIT, OP_READY_BIT } from "./peripherals";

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

  it("second GPT block counter (0xA2130418) advances with the same model (Task AZ)", () => {
    // The host stack's second wait service (sysram 0x04000988)
    // delays on the sibling block at 0xA2130400; before it was
    // modelled the counter read back as the generic store's 0
    // and even a zero-tick delay (which requires the counter to
    // advance once) parked the boot.
    const p = new Cm4Peripherals(() => HZ);
    expect(p.read(GPT2_COUNTER_ADDR, 0)).toBe(0);
    expect(p.read(GPT2_COUNTER_ADDR, cyclesPerMicro)).toBe(1);
    expect(p.read(GPT2_COUNTER_ADDR, cyclesPerMicro * 42)).toBe(42);
    // The block's control/period registers stay store-and-return.
    expect(p.read(0xa2130400, 0)).toBeNull();
    expect(p.write(0xa2130400, 4, 0x301, 0)).toBe(false);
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

  it("operation block (+0x44): request [25:24] is answered by the block posting [28:27], bit 13 and +0x08 bit 8", () => {
    // Task AZ: the contract the RAM host stack's engine helpers
    // define — start (sysram 0x0400168C) sets +0x44 bits [25:24]
    // and polls [28:27] until both read 1, then waits for +0x44
    // bit 13 and +0x08 bit 8 before committing +0x00; stop
    // (sysram 0x040016CC) clears [25:24] and polls [28:27] == 0.
    // A census of all images shows no firmware ever writes
    // [28:27], bit 13 or +0x08 bit 8 (see peripherals.ts model 7).
    const p = new Cm4Peripherals(() => HZ);
    const ctrl = (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET) >>> 0;
    const stat2 = (OP_BLOCK_BASE + OP_STATUS2_OFFSET) >>> 0;
    const t0 = 6_000_000;
    // Before any request: no status posted.
    expect(p.read(ctrl, t0)).toBe(0);
    expect(p.read(stat2, t0)).toBe(0);
    // The flash config function's form (ORR bits [20:18]) is a
    // plain firmware-owned write: stored, and not a request.
    expect(p.write(ctrl, 4, 0x001c0000, t0)).toBe(true);
    expect(p.opRequestedNow).toBe(false);
    expect(p.read(ctrl, t0 + 100 * cyclesPerMicro)).toBe(0x001c0000);
    // Start's read-modify-write: read, ORR the request field, write.
    const rmw = (p.read(ctrl, t0 + 200 * cyclesPerMicro)! | OP_REQUEST_MASK) >>> 0;
    expect(p.write(ctrl, 4, rmw, t0 + 200 * cyclesPerMicro)).toBe(true);
    expect(p.opRequestedNow).toBe(true);
    // The acknowledge is not posted before the modelled latency.
    expect(p.read(ctrl, t0 + 209 * cyclesPerMicro)! & OP_ACK_MASK).toBe(0);
    // After it: [28:27] posted, bit 13 posted, config bits intact.
    const posted = p.read(ctrl, t0 + 210 * cyclesPerMicro)!;
    expect(posted & OP_ACK_MASK).toBe(OP_ACK_MASK);
    expect(posted & (1 << OP_DONE_BIT)).toBe(1 << OP_DONE_BIT);
    expect(posted & 0x001c0000).toBe(0x001c0000);
    expect(posted & OP_REQUEST_MASK).toBe(OP_REQUEST_MASK);
    // +0x08 bit 8 is posted with the same event.
    expect(p.read(stat2, t0 + 210 * cyclesPerMicro)).toBe(1 << OP_READY_BIT);
    // A firmware RMW over the posted value cannot latch the
    // hardware-owned bits into the store: write back the full
    // posted word with one more config bit set, then withdraw
    // the request — the acknowledge must still clear.
    p.write(ctrl, 4, (posted | 0x4) >>> 0, t0 + 300 * cyclesPerMicro);
    expect(p.read(ctrl, t0 + 300 * cyclesPerMicro)! & OP_ACK_MASK).toBe(OP_ACK_MASK);
    const cur = p.read(ctrl, t0 + 300 * cyclesPerMicro)!;
    p.write(ctrl, 4, (cur & ~OP_REQUEST_MASK) >>> 0, t0 + 400 * cyclesPerMicro);
    expect(p.opRequestedNow).toBe(false);
    expect(p.read(ctrl, t0 + 409 * cyclesPerMicro)! & OP_ACK_MASK).toBe(OP_ACK_MASK);
    const cleared = p.read(ctrl, t0 + 410 * cyclesPerMicro)!;
    expect(cleared & OP_ACK_MASK).toBe(0);
    // Firmware-owned bits survived the whole exchange verbatim,
    // and the status positions were never latched into them.
    expect(cleared & ~(OP_ACK_MASK | (1 << OP_DONE_BIT))).toBe(0x001c0004);
    // Bit 13 / +0x08 bit 8 stay latched after a stop (no code
    // polls them then; the model documents this as unobserved).
    expect(cleared & (1 << OP_DONE_BIT)).toBe(1 << OP_DONE_BIT);
    expect(p.read(stat2, t0 + 410 * cyclesPerMicro)).toBe(1 << OP_READY_BIT);
    // +0x08's other bits are firmware-owned; bit 8 is masked out
    // of the stored word and only ever comes from the posting.
    const p2 = new Cm4Peripherals(() => HZ);
    expect(p2.write(stat2, 4, 0x1ff, t0)).toBe(true);
    expect(p2.read(stat2, t0)).toBe(0x0ff);
    // Sub-word writes are not claimed (none are observed at
    // either register in any image).
    expect(p.write(ctrl, 1, 1, t0)).toBe(false);
    expect(p.write(stat2, 2, 1, t0)).toBe(false);
  });

  it("operation block (+0x00): the posted-result bit 1 follows the commit write and clears on the release write", () => {
    // Task AZ, second half of model 7: the finalise helper
    // (sysram 0x04001714) writes +0x00 with bits 2+3 set and
    // polls bit 1 == 1, then bit 0 == 0; stop (0x040016CC)
    // writes +0x00 clearing bit 2 and polls bit 1 == 0 before
    // it clears bit 3. No firmware sets bits 0/1 (all app-side
    // writes preserve them), so bit 1 is the block's posted
    // result and bit 0 is never posted.
    const p = new Cm4Peripherals(() => HZ);
    const ctrl0 = (OP_BLOCK_BASE + OP_CTRL_OFFSET) >>> 0;
    const t0 = 8_000_000;
    expect(p.read(ctrl0, t0)).toBe(0);
    // Start's commit (bit 3 only, bit 2 preserved clear): the
    // result is not posted — bit 2 is the trigger the finalise
    // helper's write adds.
    p.write(ctrl0, 4, 0x8, t0);
    expect(p.read(ctrl0, t0 + 100 * cyclesPerMicro)).toBe(0x8);
    // Finalise commit (bits 2+3): bit 1 posts after the latency.
    p.write(ctrl0, 4, 0xc, t0 + 200 * cyclesPerMicro);
    expect(p.read(ctrl0, t0 + 209 * cyclesPerMicro)).toBe(0xc);
    expect(p.read(ctrl0, t0 + 210 * cyclesPerMicro)).toBe(0xc | (1 << OP_CTRL_DONE_BIT));
    // Bit 0 never posts (its only poll is satisfied by 0).
    expect(p.read(ctrl0, t0 + 500 * cyclesPerMicro)! & 1).toBe(0);
    // A read-modify-write over the posted value cannot latch
    // bit 1 into the store (the arg==1 form also sets bit 28).
    const rmw = (p.read(ctrl0, t0 + 500 * cyclesPerMicro)! | 0x10000000) >>> 0;
    p.write(ctrl0, 4, rmw, t0 + 500 * cyclesPerMicro);
    // Stop's release write (bit 2 cleared, bit 3 still set):
    // bit 1 clears after the latency — stop's poll order (bit 1
    // before bit 3) is what proves bit 3 alone is not the trigger.
    const rel = (p.read(ctrl0, t0 + 600 * cyclesPerMicro)! & ~0x10000004) >>> 0;
    p.write(ctrl0, 4, rel, t0 + 600 * cyclesPerMicro);
    expect(p.read(ctrl0, t0 + 609 * cyclesPerMicro)! & (1 << OP_CTRL_DONE_BIT)).toBe(1 << OP_CTRL_DONE_BIT);
    const after = p.read(ctrl0, t0 + 610 * cyclesPerMicro)!;
    expect(after & (1 << OP_CTRL_DONE_BIT)).toBe(0);
    // Firmware bits survive verbatim (the release write itself
    // cleared bits 28/2/4, as stop's does); bits 0/1 were
    // never stored.
    expect(after).toBe(0x00000008);
    // Sub-word writes are not claimed (none observed).
    expect(p.write(ctrl0, 1, 1, t0)).toBe(false);
  });

  it("operation block: a request withdrawn before the latency never posts", () => {
    const p = new Cm4Peripherals(() => HZ);
    const ctrl = (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET) >>> 0;
    const stat2 = (OP_BLOCK_BASE + OP_STATUS2_OFFSET) >>> 0;
    const t0 = 7_000_000;
    p.write(ctrl, 4, OP_REQUEST_MASK, t0);
    p.write(ctrl, 4, 0, t0 + 5 * cyclesPerMicro);
    expect(p.read(ctrl, t0 + 100 * cyclesPerMicro)).toBe(0);
    expect(p.read(stat2, t0 + 100 * cyclesPerMicro)).toBe(0);
  });
});
