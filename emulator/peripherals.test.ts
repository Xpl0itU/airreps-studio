/**
 * Tests for the functional peripheral models (peripherals.ts) that the
 * Task AH boot work added to the CM4 machine: the GPT free-running
 * counter at 0xA2130218 and the engine block busy bit at 0xA21E0038.
 * The contracts come from the firmware code itself (see peripherals.ts
 * header for the evidence); these tests pin the modelled behaviour.
 */
import { describe, it, expect } from "vitest";
import { Cm4Peripherals, GPT_COUNTER_ADDR, GPT2_COUNTER_ADDR, ENGINE_STATUS_ADDR, ENGINE_CMD_STATUS_ADDR, CKSYS_SWITCH_ADDR, SUBSYS_BLOCK_BASES, SUBSYS_STATUS_OFFSET, SUBSYS_READY_BIT, SUBSYS_DONE_OFFSET, SUBSYS_KIND1_DONE_BIT, SUBSYS_KIND2_DONE_BIT, SUBSYS_ARM_OFFSET, SUBSYS_KIND1_ARM_BIT, UPLOAD_BLOCK_BASE, UPLOAD_STATUS_OFFSET, UPLOAD_DONE_BIT, OP_BLOCK_BASE, OP_CTRL_STATUS_OFFSET, OP_STATUS2_OFFSET, OP_CTRL_OFFSET, OP_CTRL_DONE_BIT, OP_REQUEST_MASK, OP_ACK_MASK, OP_DONE_BIT, OP_READY_BIT } from "./peripherals";

const HZ = 208_000_000;
const cyclesPerMicro = HZ / 1_000_000;

describe("Cm4Peripherals", () => {
  it("GPT counter advances at the firmware-proven 32.768 kHz rate (Task CH)", () => {
    // The wait services convert millisecond arguments with
    // arg × 32768/1000, proving the counters' tick domain is
    // 32.768 kHz; the model previously ran microseconds at the
    // core clock (≈30.5× fast) and was corrected by Task CH.
    // One tick = HZ/32768 ≈ 6347.66 cycles at 208 MHz.
    const p = new Cm4Peripherals(() => HZ);
    expect(p.read(GPT_COUNTER_ADDR, 0)).toBe(0);
    expect(p.read(GPT_COUNTER_ADDR, 6347)).toBe(0);
    expect(p.read(GPT_COUNTER_ADDR, 6348)).toBe(1);
    expect(p.read(GPT_COUNTER_ADDR, HZ / 2)).toBe(16384);
    expect(p.read(GPT_COUNTER_ADDR, HZ)).toBe(32768);
    expect(p.read(GPT_COUNTER_ADDR, HZ * 1500)).toBe(32768 * 1500);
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
    expect(p.read(GPT2_COUNTER_ADDR, 6348)).toBe(1);
    expect(p.read(GPT2_COUNTER_ADDR, HZ * 42)).toBe(32768 * 42);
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
    // Sub-word writes splice lanes (Task CM) by the model (none are observed
    // at this register in the boot trace).
    expect(p.write(ENGINE_STATUS_ADDR, 1, 1, t0)).toBe(true);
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
    // Sub-word writes splice lanes (Task CM) (none observed at this register).
    expect(p.write(ENGINE_CMD_STATUS_ADDR, 2, 1, t0)).toBe(true);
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
    // Sub-word writes splice lanes (Task CM) (the switch functions use words).
    expect(p.write(CKSYS_SWITCH_ADDR, 1, 1, t0)).toBe(true);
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

  it("subsystem completion register (+0x20): the armed kind's bit posts after the span settles and latches (Task CW)", () => {
    // Task CW: the completion waiter (flash 0x081CBC74) polls
    // +0x20 for the pending kind recorded in RAM2 0x1420904F —
    // kind 1 (armed by the profile at 0x081CC1E6, whose +0x48
    // write ORs in bit 8 unconditionally) wants bit 16; kind 2
    // (armed by the profile at 0x081CC1D4's byte write of 1 to
    // +0x20) wants bit 0; the profile at 0x081CC200 disarms
    // with a byte write of 0. No firmware writes either bit.
    const p = new Cm4Peripherals(() => HZ);
    const [b0, b1] = SUBSYS_BLOCK_BASES;
    const done = (base: number) => (base + SUBSYS_DONE_OFFSET) >>> 0;
    const t0 = 6_000_000;
    // Nothing armed: reads 0 however long the block sits.
    expect(p.read(done(b0), t0)).toBe(0);
    // Arm kind 1 the way the profile does, then stream traffic
    // through +0x04: the completion posts only once the span
    // has been quiet for the modelled latency.
    expect(p.write(b0 + SUBSYS_ARM_OFFSET, 4, 0x177, t0)).toBe(false);
    expect(p.read(done(b0), t0 + 9 * cyclesPerMicro)).toBe(0);
    expect(p.read(done(b0), t0 + 10 * cyclesPerMicro)).toBe(1 << SUBSYS_KIND1_DONE_BIT);
    // Traffic under the same arm (the dispatcher's +0x04 byte
    // stream) restarts the settle but cannot unpost the latch.
    p.write(b0 + 0x04, 4, 0x41, t0 + 200 * cyclesPerMicro);
    expect(p.read(done(b0), t0 + 205 * cyclesPerMicro)).toBe(1 << SUBSYS_KIND1_DONE_BIT);
    // The latch holds across later span writes (a new burst
    // under the same arm does not unpost the completion).
    p.write(b0 + 0x04, 4, 0x42, t0 + 300 * cyclesPerMicro);
    expect(p.read(done(b0), t0 + 301 * cyclesPerMicro)).toBe(1 << SUBSYS_KIND1_DONE_BIT);
    // Block 1 was never armed.
    expect(p.read(done(b1), t0 + 400 * cyclesPerMicro)).toBe(0);
    // The reconfigure teardown's reset (word 0 to +0x20)
    // disarms and clears the latch; +0x20 writes are claimed.
    expect(p.write(done(b0), 4, 0, t0 + 500 * cyclesPerMicro)).toBe(true);
    expect(p.read(done(b0), t0 + 600 * cyclesPerMicro)).toBe(0);
    // Arm kind 2 with the profile's byte write of 1 to +0x20:
    // the control byte is stored but the hardware-owned bit 0
    // reads back only once the completion posts.
    expect(p.write(done(b0), 1, 1, t0 + 700 * cyclesPerMicro)).toBe(true);
    expect(p.read(done(b0), t0 + 709 * cyclesPerMicro)).toBe(0);
    expect(p.read(done(b0), t0 + 710 * cyclesPerMicro)).toBe(1 << SUBSYS_KIND2_DONE_BIT);
    // The diagnostic acknowledge (byte 3 write of 1) is stored
    // in its lane and carries no arm event; the latch holds.
    expect(p.write(done(b0) + 3, 1, 1, t0 + 800 * cyclesPerMicro)).toBe(true);
    expect(p.read(done(b0), t0 + 900 * cyclesPerMicro)).toBe((1 << 24) | (1 << SUBSYS_KIND2_DONE_BIT));
    // Disarm with the profile's byte write of 0: latch clears,
    // the stored acknowledge byte remains.
    expect(p.write(done(b0), 1, 0, t0 + 1000 * cyclesPerMicro)).toBe(true);
    expect(p.read(done(b0), t0 + 1100 * cyclesPerMicro)).toBe(1 << 24);
    // A +0x48 write without bit 8 arms nothing.
    p.write(b0 + SUBSYS_ARM_OFFSET, 4, 0x12, t0 + 1200 * cyclesPerMicro);
    expect(1 << SUBSYS_KIND1_ARM_BIT).toBe(0x100);
    expect(p.read(done(b0), t0 + 1300 * cyclesPerMicro)).toBe(1 << 24);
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
    // Sub-word writes splice lanes (Task CM) (none are observed at
    // either register in any image).
    expect(p.write(ctrl, 1, 1, t0)).toBe(true);
    expect(p.write(stat2, 2, 1, t0)).toBe(true);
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
    // Sub-word writes splice lanes (Task CM) (none observed).
    expect(p.write(ctrl0, 1, 1, t0)).toBe(true);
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

  it("operation block (transfer): an RDID exchange deposits the modelled JEDEC ID behind the transmit stream", () => {
    // Task BK contract, execution point corrected by Task BM:
    // the transfer functions (RAM2 0x14200F2C; sysram
    // 0x040017E8) stage the transmit bytes in the window at
    // +0x800, put the transmit length in +0x10 and the receive
    // length in +0x14, run start (+0x44 request), then the
    // finalise helper's +0x00 commit — and the response is
    // copied out of the window at +0x800+txLen after stop.
    // The mapped boot's window log (Task BM) shows every
    // stream staged after its start request and before the
    // commit, so the commit posting — not BK's acknowledge
    // posting — is the execution point: an acknowledge-time
    // snapshot would execute the previous exchange's stream
    // (the NVDM sequence's WREN is staged ~1,000 instructions
    // after its start). The storage probe's RDID transfer
    // (opcode 0x9F, txLen 1, rxLen 3) is the boot's
    // data-bearing use; the modelled flash answers with its
    // JEDEC ID (the firmware chip table's first 8 MiB entry).
    const p = new Cm4Peripherals(() => HZ);
    const ctrl = (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET) >>> 0;
    const ctrl0 = (OP_BLOCK_BASE + OP_CTRL_OFFSET) >>> 0;
    const txlen = (OP_BLOCK_BASE + 0x10) >>> 0;
    const rxlen = (OP_BLOCK_BASE + 0x14) >>> 0;
    const win = (OP_BLOCK_BASE + 0x800) >>> 0;
    const t0 = 9_000_000;
    // Stage the RDID transfer exactly as the transfer function does.
    expect(p.write(win, 1, 0x9f, t0)).toBe(true);
    expect(p.write(txlen, 4, 1, t0)).toBe(true);
    expect(p.write(rxlen, 4, 3, t0)).toBe(true);
    expect(p.read(txlen, t0)).toBe(1);
    expect(p.read(rxlen, t0)).toBe(3);
    // Start: the response is not in the window before the
    // acknowledge posts (the firmware cannot observe it early:
    // it polls +0x44 first) — nor at the posting itself: the
    // transfer has not run yet.
    p.write(ctrl, 4, OP_REQUEST_MASK, t0);
    expect(p.read(win + 1, t0 + 5 * cyclesPerMicro, 1)).toBe(0);
    expect(p.read(ctrl, t0 + 10 * cyclesPerMicro)! & OP_ACK_MASK).toBe(OP_ACK_MASK);
    expect(p.read(win + 1, t0 + 10 * cyclesPerMicro, 1)).toBe(0);
    // The finalise commit (+0x00 bits 3+2) runs the transfer:
    // once its posting lands, the ID sits behind the transmit
    // byte, byte-readable exactly as the copy-out reads it.
    p.write(ctrl0, 4, 0xc, t0 + 20 * cyclesPerMicro);
    expect(p.read(ctrl0, t0 + 30 * cyclesPerMicro)! & (1 << OP_CTRL_DONE_BIT)).toBe(1 << OP_CTRL_DONE_BIT);
    expect(p.read(win + 1, t0 + 30 * cyclesPerMicro, 1)).toBe(0xef);
    expect(p.read(win + 2, t0 + 30 * cyclesPerMicro, 1)).toBe(0x60);
    expect(p.read(win + 3, t0 + 30 * cyclesPerMicro, 1)).toBe(0x17);
    // The transmit byte itself is untouched, and a word read of
    // the window assembles the staged bytes little-endian.
    expect(p.read(win, t0 + 30 * cyclesPerMicro, 1)).toBe(0x9f);
    expect(p.read(win, t0 + 30 * cyclesPerMicro)).toBe(0x1760ef9f);
  });

  it("operation block (transfer): unmodelled opcodes answer 0xFF, RDID repeats cyclically, a withdrawn request deposits nothing", () => {
    // Task BK: the probe's first transfer (opcode 0xAF) is an
    // ID pre-check the firmware validates against its chip
    // table and falls back to RDID on any mismatch; the model
    // answers every opcode it does not implement with 0xFF
    // bytes (the device drives no data), which is what sends
    // the firmware down that designed fallback.
    const p = new Cm4Peripherals(() => HZ);
    const ctrl = (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET) >>> 0;
    const ctrl0 = (OP_BLOCK_BASE + OP_CTRL_OFFSET) >>> 0;
    const txlen = (OP_BLOCK_BASE + 0x10) >>> 0;
    const rxlen = (OP_BLOCK_BASE + 0x14) >>> 0;
    const win = (OP_BLOCK_BASE + 0x800) >>> 0;
    const t0 = 10_000_000;
    // One full exchange in the driver's shape (Task BM):
    // start, acknowledge, finalise commit (the execution
    // point), stop, and the stop's +0x00 release writes.
    const run = (at: number) => {
      p.write(ctrl, 4, OP_REQUEST_MASK, at);
      p.read(ctrl, at + 10 * cyclesPerMicro); // apply the ack posting
      p.write(ctrl0, 4, 0xc, at + 20 * cyclesPerMicro); // finalise commit
      p.read(ctrl0, at + 30 * cyclesPerMicro); // commit posting: transfer runs
      p.write(ctrl, 4, 0, at + 40 * cyclesPerMicro); // stop
      p.read(ctrl, at + 50 * cyclesPerMicro);
      p.write(ctrl0, 4, 0x8, at + 60 * cyclesPerMicro); // release: bit 2 clears
      p.read(ctrl0, at + 70 * cyclesPerMicro);
      p.write(ctrl0, 4, 0, at + 80 * cyclesPerMicro);
    };
    // 0xAF pre-check: 0xFF bytes behind the transmit byte.
    p.write(win, 1, 0xaf, t0);
    p.write(txlen, 4, 1, t0);
    p.write(rxlen, 4, 3, t0);
    run(t0);
    expect(p.read(win + 1, t0 + 90 * cyclesPerMicro, 1)).toBe(0xff);
    expect(p.read(win + 2, t0 + 90 * cyclesPerMicro, 1)).toBe(0xff);
    expect(p.read(win + 3, t0 + 90 * cyclesPerMicro, 1)).toBe(0xff);
    // RDID with a longer receive phase repeats the ID cyclically.
    const t1 = t0 + 200 * cyclesPerMicro;
    p.write(win, 1, 0x9f, t1);
    p.write(rxlen, 4, 7, t1);
    run(t1);
    const cyc = [0xef, 0x60, 0x17, 0xef, 0x60, 0x17, 0xef];
    for (let i = 0; i < cyc.length; i++) {
      expect(p.read(win + 1 + i, t1 + 90 * cyclesPerMicro, 1)).toBe(cyc[i]);
    }
    // No receive phase (rxLen 0): nothing is deposited.
    const t2 = t1 + 200 * cyclesPerMicro;
    p.write(win, 1, 0x9f, t2);
    p.write(rxlen, 4, 0, t2);
    run(t2);
    expect(p.read(win + 1, t2 + 90 * cyclesPerMicro, 1)).toBe(0xef); // stale from the previous transfer
    // A request withdrawn before the latency, never finalised,
    // runs no transfer: the window keeps whatever previous
    // exchanges left there.
    const t3 = t2 + 200 * cyclesPerMicro;
    p.write(win, 1, 0xaf, t3);
    p.write(rxlen, 4, 3, t3);
    p.write(ctrl, 4, OP_REQUEST_MASK, t3);
    p.write(ctrl, 4, 0, t3 + 5 * cyclesPerMicro);
    p.read(ctrl, t3 + 40 * cyclesPerMicro);
    expect(p.read(win + 1, t3 + 40 * cyclesPerMicro, 1)).toBe(0xef);
  });

  it("operation block (write side): WREN + Page Program mutate the bound flash device, gated on the latch", () => {
    // Task BM: the NVDM initialisation's program sequence,
    // observed verbatim in the mapped boot — a WREN exchange,
    // then a Page Program whose stream is the command word
    // (opcode + 24-bit address) followed by the payload — and
    // the driver verifies by reading the programmed bytes
    // back. The model applies a transfer's effect to the
    // bound OpFlashDevice at the finalise commit posting.
    const p = new Cm4Peripherals(() => HZ);
    const backing = new Uint8Array(0x10000).fill(0xff);
    const dev = {
      size: backing.length,
      program(phys: number, data: number) { backing[phys] = (backing[phys] & data) & 0xff; },
      erase(phys: number, len: number) { backing.fill(0xff, phys, phys + len); },
    };
    p.flashDevice = dev;
    const ctrl = (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET) >>> 0;
    const ctrl0 = (OP_BLOCK_BASE + OP_CTRL_OFFSET) >>> 0;
    const txlen = (OP_BLOCK_BASE + 0x10) >>> 0;
    const rxlen = (OP_BLOCK_BASE + 0x14) >>> 0;
    const win = (OP_BLOCK_BASE + 0x800) >>> 0;
    let t = 11_000_000;
    const exchange = (stream: number[], rx = 0) => {
      for (let i = 0; i < stream.length; i++) p.write(win + i, 1, stream[i], t);
      p.write(txlen, 4, stream.length, t);
      p.write(rxlen, 4, rx, t);
      p.write(ctrl, 4, OP_REQUEST_MASK, t);
      p.read(ctrl, t + 10 * cyclesPerMicro);
      p.write(ctrl0, 4, 0xc, t + 20 * cyclesPerMicro);
      p.read(ctrl0, t + 30 * cyclesPerMicro);
      p.write(ctrl, 4, 0, t + 40 * cyclesPerMicro);
      p.read(ctrl, t + 50 * cyclesPerMicro);
      p.write(ctrl0, 4, 0x8, t + 60 * cyclesPerMicro);
      p.read(ctrl0, t + 70 * cyclesPerMicro);
      p.write(ctrl0, 4, 0, t + 80 * cyclesPerMicro);
      t += 200 * cyclesPerMicro;
    };
    // Page Program without WREN: the latch gates it — nothing lands.
    exchange([0x02, 0x00, 0x01, 0x00, 0xf0]);
    expect(backing[0x100]).toBe(0xff);
    // WREN, then Page Program of 0xF0 at 0x100: lands.
    exchange([0x06]);
    exchange([0x02, 0x00, 0x01, 0x00, 0xf0]);
    expect(backing[0x100]).toBe(0xf0);
    // The program cleared the latch: a second Page Program
    // without a fresh WREN does nothing.
    exchange([0x02, 0x00, 0x01, 0x00, 0x0f]);
    expect(backing[0x100]).toBe(0xf0);
    // With a fresh WREN it lands with NOR semantics (bits only clear).
    exchange([0x06]);
    exchange([0x02, 0x00, 0x01, 0x00, 0x0f]);
    expect(backing[0x100]).toBe(0x00);
    // Page Program wraps within its 256-byte page.
    exchange([0x06]);
    exchange([0x02, 0x00, 0x01, 0xfe, 0x11, 0x22, 0x33, 0x44]);
    expect(backing[0x1fe]).toBe(0x11);
    expect(backing[0x1ff]).toBe(0x22);
    expect(backing[0x100]).toBe(0x00); // 0x33 & 0x00 (wrapped onto the cleared byte)
    expect(backing[0x101]).toBe(0x44);
    // Sector Erase (WREN-gated) returns its 4 KiB sector to 0xFF.
    exchange([0x06]);
    exchange([0x20, 0x00, 0x01, 0x00]);
    expect(backing[0x100]).toBe(0xff);
    expect(backing[0x1fe]).toBe(0xff);
    // RDSR answers the modelled SR1: WIP 0, WEL following the
    // latch; RDSR2 answers 0x00 (Task BM status model).
    exchange([0x05], 1);
    expect(p.read(win + 1, t, 1)).toBe(0x00);
    exchange([0x06]);
    exchange([0x05], 1);
    expect(p.read(win + 1, t, 1)).toBe(0x02);
    exchange([0x35], 1);
    expect(p.read(win + 1, t, 1)).toBe(0x00);
    // A transfer that is staged and started but withdrawn
    // before its finalise never executes.
    for (let i = 0; i < 5; i++) p.write(win + i, 1, [0x02, 0x00, 0x02, 0x00, 0x55][i], t);
    p.write(txlen, 4, 5, t);
    p.write(rxlen, 4, 0, t);
    p.write(ctrl, 4, OP_REQUEST_MASK, t);
    p.write(ctrl, 4, 0, t + 5 * cyclesPerMicro);
    p.read(ctrl, t + 40 * cyclesPerMicro);
    expect(backing[0x200]).toBe(0xff);
  });

  it("operation block (security registers): Read Security Register (0x48) answers dummy + register byte from the bound space", () => {
    // Task BN: host-init's factory-config readers issue opcode
    // 0x48 (the chip-info record's read-security byte) through
    // the storage layer, one byte per exchange — the mapped
    // boot's window log shows the staged command words
    // verbatim: 48 00 10 33 for storage offset 0x33 and
    // 48 00 20 A3 for offset 0x1A3 (the layer's +0x100 bias is
    // the address formation's register-1 base nibble). The
    // exchange is txLen 4 (opcode + 24-bit address), rxLen 2:
    // the first received byte is the command's dummy cycle
    // (the device drives no data; the driver discards it) and
    // the second is the register byte, read at
    // window + txLen + 1. The address names the register in
    // bits [15:12] (1..3) with the byte offset in [7:0].
    const p = new Cm4Peripherals(() => HZ);
    const sr = new Uint8Array(0x300).fill(0xff);
    sr[0x033] = 0x50; // register 1, offset 0x33
    sr[0x1a3] = 0x5a; // register 2, offset 0xA3
    sr[0x2fe] = 0x11; sr[0x2ff] = 0x22; sr[0x200] = 0x33; // register 3, wrap set
    const backing = new Uint8Array(0x10000).fill(0xff);
    const dev = {
      size: backing.length,
      program(phys: number, data: number) { backing[phys] = (backing[phys] & data) & 0xff; },
      erase(phys: number, len: number) { backing.fill(0xff, phys, phys + len); },
      readSecurityRegister(reg: number, offset: number) { return sr[reg * 0x100 + offset]; },
    };
    p.flashDevice = dev;
    const ctrl = (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET) >>> 0;
    const ctrl0 = (OP_BLOCK_BASE + OP_CTRL_OFFSET) >>> 0;
    const txlen = (OP_BLOCK_BASE + 0x10) >>> 0;
    const rxlen = (OP_BLOCK_BASE + 0x14) >>> 0;
    const win = (OP_BLOCK_BASE + 0x800) >>> 0;
    let t = 12_000_000;
    const exchange = (stream: number[], rx: number) => {
      for (let i = 0; i < stream.length; i++) p.write(win + i, 1, stream[i], t);
      p.write(txlen, 4, stream.length, t);
      p.write(rxlen, 4, rx, t);
      p.write(ctrl, 4, OP_REQUEST_MASK, t);
      p.read(ctrl, t + 10 * cyclesPerMicro);
      p.write(ctrl0, 4, 0xc, t + 20 * cyclesPerMicro);
      p.read(ctrl0, t + 30 * cyclesPerMicro);
      p.write(ctrl, 4, 0, t + 40 * cyclesPerMicro);
      p.read(ctrl, t + 50 * cyclesPerMicro);
      p.write(ctrl0, 4, 0x8, t + 60 * cyclesPerMicro);
      p.read(ctrl0, t + 70 * cyclesPerMicro);
      p.write(ctrl0, 4, 0, t + 80 * cyclesPerMicro);
      const at = t + 90 * cyclesPerMicro;
      t += 200 * cyclesPerMicro;
      return at;
    };
    // The boot's own first config read: register 1, offset 0x33.
    let at = exchange([0x48, 0x00, 0x10, 0x33], 2);
    expect(p.read(win + 4, at, 1)).toBe(0xff); // dummy cycle: no data driven
    expect(p.read(win + 5, at, 1)).toBe(0x50);
    // The read the line-501 assert turns on: register 2, offset 0xA3.
    at = exchange([0x48, 0x00, 0x20, 0xa3], 2);
    expect(p.read(win + 4, at, 1)).toBe(0xff);
    expect(p.read(win + 5, at, 1)).toBe(0x5a);
    // A longer receive phase streams the register in order,
    // wrapping within its 256 bytes after the dummy byte.
    at = exchange([0x48, 0x00, 0x30, 0xfe], 4);
    expect(p.read(win + 4, at, 1)).toBe(0xff);
    expect(p.read(win + 5, at, 1)).toBe(0x11);
    expect(p.read(win + 6, at, 1)).toBe(0x22);
    expect(p.read(win + 7, at, 1)).toBe(0x33);
    // An address naming no register (field 0, or above 3)
    // drives no data at all.
    at = exchange([0x48, 0x00, 0x00, 0x10], 2);
    expect(p.read(win + 4, at, 1)).toBe(0xff);
    expect(p.read(win + 5, at, 1)).toBe(0xff);
    at = exchange([0x48, 0x00, 0x40, 0x10], 2);
    expect(p.read(win + 5, at, 1)).toBe(0xff);
    // With no security-register source bound, the data byte
    // reads as erased — the blank part.
    const p2 = new Cm4Peripherals(() => HZ);
    p2.flashDevice = { size: 0x10000, program() {}, erase() {} };
    for (let i = 0; i < 4; i++) p2.write(win + i, 1, [0x48, 0x00, 0x20, 0xa3][i], t);
    p2.write(txlen, 4, 4, t);
    p2.write(rxlen, 4, 2, t);
    p2.write(ctrl, 4, OP_REQUEST_MASK, t);
    p2.read(ctrl, t + 10 * cyclesPerMicro);
    p2.write(ctrl0, 4, 0xc, t + 20 * cyclesPerMicro);
    p2.read(ctrl0, t + 30 * cyclesPerMicro);
    expect(p2.read(win + 5, t + 90 * cyclesPerMicro, 1)).toBe(0xff);
  });
});
