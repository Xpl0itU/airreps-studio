/**
 * Functional peripheral models for the AB1571AM CM4 machine (machine.ts).
 *
 * Every model here exists because a stock-boot wall traced back to it, and
 * each one cites the firmware code that defines the contract. Anything not
 * modelled stays store-and-return in the machine's generic MMIO (with the
 * first-touch log keeping unmodelled side effects visible). Grades follow
 * docs/timing-model.md: FIRMWARE-PROVEN (the code's own branches define the
 * behaviour), MODELLED (a chosen value inside the range the code tolerates),
 * UNKNOWN (stated, not guessed).
 *
 * 1) GPT free-running counter, block base 0xA2130200, counter at +0x18
 *    (0xA2130218). FIRMWARE-PROVEN as a free-running time source: a getter
 *    in the RAM segment (flash 0x08343214) is `ldr r0,[r0,#24]; bx lr`
 *    with r0 = 0xA2130200, and wait loops read it through that getter and
 *    compare (now - start) against durations (e.g. the register-wait at
 *    flash 0x081D0BFC, whose timeout only advances when this counter
 *    does). The counter's rate is UNKNOWN (a conversion helper at flash
 *    0x08343218 scales a value by 32768/1000, consistent with a
 *    millisecond-domain counter converted to 32.768 kHz ticks, but the
 *    raw read path applies no scaling); modelled as microseconds at the
 *    core clock — the same choice, and the same stated uncertainty, as
 *    the DSP endpoint's model of this register (xtensa.ts). Monotonic
 *    advance is the property the firmware's timeouts depend on.
 *
 * 2) Engine block at 0xA21E0000, status/control register at +0x38.
 *    FIRMWARE-PROVEN contract for bit 0 of +0x38: the block's driver (RAM
 *    segment, TBB-dispatched, flash 0x0834451C) configures the block
 *    (writes to +0x00/+0x04/+0x0C/+0x10/+0x20/+0x24/+0x28/+0x48/+0x50 and
 *    byte writes at +0x15/+0x16/+0x30/+0x31/+0x34) and finishes by
 *    writing 1 to +0x38 (write observed at RAM pc 0x04001D4C in the boot
 *    trace); the shared register-wait (flash 0x081D0BFC, called with
 *    selector 2 = this register) then polls bit 0 until it reads 0,
 *    returning 0 on success and -1 on timeout. So bit 0 is a
 *    software-set busy bit that hardware clears when the operation
 *    completes. The completion latency is MODELLED at 10 µs of modelled
 *    time: any latency far below the wait's timeout takes the same
 *    success path the hardware takes, and if a future busy bit is left
 *    unmodelled the wait now degrades to the firmware's own timeout
 *    path (via model 1) instead of spinning forever. All other offsets
 *    of the block, and all other bits of +0x38, stay store-and-return.
 *    The block's identity is not asserted: the code evidence shows a
 *    multi-channel engine with a start/busy register and a register
 *    dump routine (flash 0x081D0C84 reads +0x00..+0x90 for logging);
 *    no name is guessed.
 *
 * 3) Engine command/status register at +0x0C (0xA21E000C), the other
 *    half of the block in model 2. FIRMWARE-PROVEN contract, from a
 *    full census of the stock boot's accesses (Task AH4): the ONLY
 *    writer in the whole trajectory is the channel dispatcher
 *    (RAM 0x04001CF4, op 1), which writes the command word 0x00010101
 *    once per type-2 channel send, before setting the +0x38 busy bit
 *    (op 2); the register-wait (model 2) then polls the busy bit.
 *    The ONLY readers are the dispatcher's op 3 (a plain read whose
 *    value is kept as a diagnostic), the register dump (logging),
 *    and the flash credit check at 0x081D08B4, which defines the
 *    status semantics exactly: bit 8 set -> -3, bit 16 set -> -2,
 *    value == 1 -> 0 (success), anything else -> -4. No firmware
 *    code ever writes 1 (or any value other than the command) to
 *    +0x0C, so the success value is posted by the engine itself when
 *    the operation completes: +0x0C is a command/status pair — a
 *    write is the command, and a read after completion is the
 *    status. MODELLED: the same completion event that clears the
 *    +0x38 busy bit (model 2's latency) sets the +0x0C read value
 *    to 1. Before any command the register reads 0 (the credit
 *    check's honest "no credit" answer). A new command write
 *    replaces the status with the command word until the next
 *    completion. Without this half of the contract the type-2 send
 *    can never succeed in the model (the credit check reads back
 *    the stale command 0x00010101, whose bit 8 yields -3), which is
 *    what pinned the boot at BT-stack bring-up in Task AH3.
 *
 * 4) CKSYS clock-switch busy bits at 0xA2020250 (block base
 *    0xA2020000). FIRMWARE-PROVEN contract from the four sibling
 *    clock-switch functions in the sysram module (flash source
 *    0x083435AE / 0x0834360A / 0x08343660 / 0x083436B2, one per mux
 *    field of the +0x230 register: bits [2:0], [10:8], [18:16],
 *    [26:24]). Each function: if the field already equals the
 *    target, return; set the domain's mirror bit in +0x270 (bits
 *    0/8/16/24), write the field, then set the domain's busy bit
 *    in +0x250 (same bit position) and poll +0x250 until that bit
 *    reads 0, then poll the same-position status bit in +0x260
 *    until it reads 0, then clear the +0x270 mirror bit. So the
 *    +0x250 bits {0, 8, 16, 24} are switch-in-progress bits that
 *    hardware clears when the switch completes. A full-boot census
 *    (Task AH4) shows exactly one +0x250 write before the wall
 *    (bit 0, value 1) followed by an unbounded poll — the boot's
 *    first post-bring-up clock switch — and zero +0x260 accesses
 *    (+0x260's stored 0 already satisfies the second poll once the
 *    busy bit clears, so +0x260 itself needs no model). MODELLED:
 *    a word write that raises one of the four busy bits starts its
 *    timer; the bit reads back set until CLOCK_SWITCH_MICROS have
 *    elapsed, then clears. All other +0x250 bits are stored
 *    verbatim. The latency value is MODELLED (no firmware constant
 *    specifies it; mux switches are µs-class, and no code path
 *    measures the duration — it only polls for completion).
 *
 * 5) Subsystem block family at 0xA0040000 / 0xA0050000 /
 *    0xA0060000 — three identical blocks whose bases sit in a flash
 *    table (0x0830C24C), selected by an index 0..2 with per-index
 *    state bytes in RAM2 (0x14209056). FIRMWARE-PROVEN contract: a
 *    generic commit helper (flash 0x081CC1CA, reached through the
 *    dispatcher at 0x081CB774) polls the block's status register
 *    +0x28 bit 5 until it reads 1, then writes the caller's value
 *    to the block's +0x04 register. The block is configured through
 *    plain register writes (+0x08..+0x60; a reset helper at flash
 *    0x081CC35A zeroes that span first — conspicuously NOT +0x28 or
 *    +0x04). A full census of the boot (Task AH4) shows +0x28 is
 *    never written by any firmware code: it is a hardware-owned
 *    ready status, and bit 5 is the "ready to commit" flag the
 *    helper waits for after configuration. MODELLED: any write to
 *    a block's register span (+0x00..+0xFF) marks the block
 *    not-ready and restarts its settle timer; bit 5 of +0x28 reads
 *    1 once BLOCK_READY_MICROS have elapsed since the last write,
 *    and 0 before the block has ever been written (the only
 *    observed reader polls after configuring, so the pre-config
 *    value is unobserved; not-ready is the conservative choice).
 *    All other +0x28 bits read 0 (never observed set). The latency
 *    is MODELLED, same discipline as models 2 and 4. The block's
 *    identity is not asserted (no name is guessed); only index 0
 *    is exercised by the boot so far, but the model covers all
 *    three table entries since the helper and contract are shared.
 *
 * 6) Upload/control block at 0xA2110000. FIRMWARE-PROVEN behaviour:
 *    a boot function (flash 0x081E1A40..0x081E1B30) programs this
 *    block by writing configuration registers (+0x338..+0x3C0),
 *    then uploads a program through an address port (+0x330,
 *    values 0x01010000+i) and a data port (+0x334 — the words are
 *    ARM opcodes read from a flash source named in +0x320 with a
 *    word count in +0x324), issues command words to +0x318
 *    (0x0B160010, 0x0B160000, finally 0x0B160002) with a parameter
 *    at +0x31C (0x0B169C49), and then polls the status register
 *    +0x9E4 bit 9 until it reads 1 before continuing the
 *    programming. A full census (Task AH4) shows +0x9E4 is read
 *    ONLY by that poll and never written by firmware: bit 9 is
 *    the block's own completion status for the issued command.
 *    MODELLED with the same settle mechanism as model 5: any
 *    write to the block's span (+0x00..+0xFFF) restarts the
 *    timer; bit 9 reads 1 once UPLOAD_DONE_MICROS have elapsed
 *    since the last write, 0 before any write; other bits read 0.
 *    What the uploaded program is, and what core executes it, is
 *    not asserted — only the completion contract is modelled.
 */

export const GPT_BLOCK_BASE = 0xa2130200;
export const GPT_COUNTER_ADDR = 0xa2130218;
export const ENGINE_BLOCK_BASE = 0xa21e0000;
export const ENGINE_STATUS_ADDR = 0xa21e0038;
export const ENGINE_CMD_STATUS_ADDR = 0xa21e000c;
export const CKSYS_BLOCK_BASE = 0xa2020000;
export const CKSYS_SWITCH_ADDR = 0xa2020250;
/** The four clock-switch busy bits of +0x250 (model 4). */
export const CKSYS_SWITCH_BITS = [0, 8, 16, 24] as const;
/** Modelled engine completion latency: 10 µs of modelled time. */
export const ENGINE_BUSY_MICROS = 10;
/** Modelled clock-switch completion latency: 10 µs of modelled time. */
export const CLOCK_SWITCH_MICROS = 10;
/** Bases of the subsystem block family (model 5), from the flash table. */
export const SUBSYS_BLOCK_BASES = [0xa0040000, 0xa0050000, 0xa0060000] as const;
/** Offset of the family status register within each block (model 5). */
export const SUBSYS_STATUS_OFFSET = 0x28;
/** The ready bit of the family status register (model 5). */
export const SUBSYS_READY_BIT = 5;
/** Modelled block-ready settle latency: 10 µs of modelled time. */
export const BLOCK_READY_MICROS = 10;
/** Base of the upload/control block (model 6). */
export const UPLOAD_BLOCK_BASE = 0xa2110000;
/** Offset of the upload block's status register (model 6). */
export const UPLOAD_STATUS_OFFSET = 0x9e4;
/** The completion bit of the upload block's status register. */
export const UPLOAD_DONE_BIT = 9;
/** Modelled upload-command completion latency: 10 µs of modelled time. */
export const UPLOAD_DONE_MICROS = 10;

/**
 * A "settle status" model (models 5 and 6 share the mechanism): a
 * hardware-owned status register whose single ready/done bit is
 * posted by the block once a modelled latency has elapsed since
 * the last write to the block's register span. The bit reads 0
 * before the block has ever been written.
 */
interface SettleModel {
  base: number;
  span: number;
  statusAddr: number;
  bit: number;
  micros: number;
  lastWrite: number;
}

export class Cm4Peripherals {
  /** Cycle at which the engine's busy bit was set, or -1 when idle. */
  private engineBusySinceCycle = -1;
  /** Stored value of +0x38 (bit 0 is overlaid by the busy model). */
  private engineStatusStored = 0;
  /**
   * Current read value of the +0x0C command/status register (model 3):
   * the last command written, replaced by the completion status (1)
   * when the operation completes. 0 before any command.
   */
  private engineCmdStatus = 0;
  /** Stored value of CKSYS +0x250 (busy bits overlaid by model 4). */
  private cksysSwitchStored = 0;
  /** Per-switch-bit busy start cycles (model 4); -1 when idle. */
  private readonly cksysBusySince: Record<number, number> = { 0: -1, 8: -1, 16: -1, 24: -1 };
  /** Settle-status models (5 and 6); lastWrite = -1 until first write. */
  private readonly settleModels: SettleModel[] = [
    ...SUBSYS_BLOCK_BASES.map((base) => ({
      base, span: 0x100, statusAddr: (base + SUBSYS_STATUS_OFFSET) >>> 0,
      bit: SUBSYS_READY_BIT, micros: BLOCK_READY_MICROS, lastWrite: -1,
    })),
    {
      base: UPLOAD_BLOCK_BASE, span: 0x1000, statusAddr: (UPLOAD_BLOCK_BASE + UPLOAD_STATUS_OFFSET) >>> 0,
      bit: UPLOAD_DONE_BIT, micros: UPLOAD_DONE_MICROS, lastWrite: -1,
    },
  ];

  constructor(private readonly clockHz: () => number) {}

  /** Free-running GPT counter value for a core cycle count (model 1). */
  gptCounter(cycles: number): number {
    const hz = this.clockHz();
    return Math.floor(cycles / Math.max(1, hz / 1_000_000)) >>> 0;
  }

  /**
   * Apply the engine completion transition if the modelled latency
   * has elapsed since the busy bit was set: the busy bit clears and
   * the +0x0C command/status register posts its success status (1).
   * One event, both halves of the contract (models 2 and 3).
   */
  private updateEngine(cycles: number): void {
    if (this.engineBusySinceCycle < 0) return;
    const elapsedMicros = (cycles - this.engineBusySinceCycle) / Math.max(1, this.clockHz() / 1_000_000);
    if (elapsedMicros >= ENGINE_BUSY_MICROS) {
      this.engineBusySinceCycle = -1;
      this.engineStatusStored = (this.engineStatusStored & ~1) >>> 0;
      this.engineCmdStatus = 1;
    }
  }

  /**
   * Apply any elapsed clock-switch completions (model 4): a busy bit
   * whose modelled latency has passed clears in the stored word.
   */
  private updateCksys(cycles: number): void {
    const perMicro = Math.max(1, this.clockHz() / 1_000_000);
    for (const bit of CKSYS_SWITCH_BITS) {
      const since = this.cksysBusySince[bit];
      if (since >= 0 && (cycles - since) / perMicro >= CLOCK_SWITCH_MICROS) {
        this.cksysBusySince[bit] = -1;
        this.cksysSwitchStored = (this.cksysSwitchStored & ~(1 << bit)) >>> 0;
      }
    }
  }

  /**
   * Read overlay for the modelled registers. Returns the value to return,
   * or null when the address is not modelled (caller falls back to the
   * generic store-and-return MMIO).
   */
  read(addr: number, cycles: number): number | null {
    const aligned = (addr & ~3) >>> 0;
    if (aligned === GPT_COUNTER_ADDR) return this.gptCounter(cycles);
    if (aligned === CKSYS_SWITCH_ADDR) {
      this.updateCksys(cycles);
      let v = this.cksysSwitchStored;
      for (const bit of CKSYS_SWITCH_BITS) if (this.cksysBusySince[bit] >= 0) v |= 1 << bit;
      return v >>> 0;
    }
    for (const sm of this.settleModels) {
      if (aligned === sm.statusAddr) {
        // Settle status (models 5 and 6): the ready/done bit reads
        // 1 once the modelled latency has elapsed since the block's
        // last write; 0 before the block has ever been written.
        if (sm.lastWrite < 0) return 0;
        const elapsedMicros = (cycles - sm.lastWrite) / Math.max(1, this.clockHz() / 1_000_000);
        return elapsedMicros >= sm.micros ? 1 << sm.bit : 0;
      }
    }
    if (aligned === ENGINE_STATUS_ADDR) {
      this.updateEngine(cycles);
      let v = this.engineStatusStored;
      if (this.engineBusySinceCycle >= 0) v |= 1;
      return v >>> 0;
    }
    if (aligned === ENGINE_CMD_STATUS_ADDR) {
      this.updateEngine(cycles);
      return this.engineCmdStatus >>> 0;
    }
    return null;
  }

  /**
   * Write overlay. Returns true when the write is fully handled by a
   * model; false lets the caller apply its generic store as well.
   */
  write(addr: number, size: 1 | 2 | 4, value: number, cycles: number): boolean {
    const aligned = (addr & ~3) >>> 0;
    // Settle-status blocks (models 5 and 6): a write anywhere in a
    // block's register span restarts its settle timer. The write
    // itself is NOT claimed — the blocks' config registers keep
    // their values in the caller's generic store, which the
    // firmware reads back (e.g. read-modify-write of +0x0E).
    for (const sm of this.settleModels) {
      if (aligned >= sm.base && aligned < sm.base + sm.span) sm.lastWrite = cycles;
    }
    if (aligned === ENGINE_STATUS_ADDR && size === 4) {
      this.engineStatusStored = value >>> 0;
      // A word write setting bit 0 starts the operation (model 2); a
      // write clearing bit 0 leaves the block idle.
      this.engineBusySinceCycle = (value & 1) !== 0 ? cycles : -1;
      return true;
    }
    if (aligned === CKSYS_SWITCH_ADDR && size === 4) {
      // Clock-switch register (model 4): settle elapsed completions
      // first, then a 0->1 transition on a busy bit starts its timer
      // and a written 0 cancels it. Other bits are stored verbatim.
      this.updateCksys(cycles);
      for (const bit of CKSYS_SWITCH_BITS) {
        const was = (this.cksysSwitchStored >>> bit) & 1;
        const is = (value >>> bit) & 1;
        if (is === 1 && was === 0) this.cksysBusySince[bit] = cycles;
        else if (is === 0) this.cksysBusySince[bit] = -1;
      }
      this.cksysSwitchStored = value >>> 0;
      return true;
    }
    if (aligned === ENGINE_CMD_STATUS_ADDR && size === 4) {
      // A command write (model 3): the register reads back as the
      // command until the operation completes and posts its status.
      // (The completion transition itself is applied on reads, as in
      // model 2 — the firmware only ever observes it by reading.)
      this.engineCmdStatus = value >>> 0;
      return true;
    }
    return false;
  }

  /** Test/debug view: is the engine modelled busy right now? */
  get engineBusy(): boolean {
    return this.engineBusySinceCycle >= 0;
  }
}
