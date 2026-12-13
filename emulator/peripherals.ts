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
 */

export const GPT_BLOCK_BASE = 0xa2130200;
export const GPT_COUNTER_ADDR = 0xa2130218;
export const ENGINE_BLOCK_BASE = 0xa21e0000;
export const ENGINE_STATUS_ADDR = 0xa21e0038;
/** Modelled engine completion latency: 10 µs of modelled time. */
export const ENGINE_BUSY_MICROS = 10;

export class Cm4Peripherals {
  /** Cycle at which the engine's busy bit was set, or -1 when idle. */
  private engineBusySinceCycle = -1;
  /** Stored value of +0x38 (bit 0 is overlaid by the busy model). */
  private engineStatusStored = 0;

  constructor(private readonly clockHz: () => number) {}

  /** Free-running GPT counter value for a core cycle count (model 1). */
  gptCounter(cycles: number): number {
    const hz = this.clockHz();
    return Math.floor(cycles / Math.max(1, hz / 1_000_000)) >>> 0;
  }

  /**
   * Read overlay for the modelled registers. Returns the value to return,
   * or null when the address is not modelled (caller falls back to the
   * generic store-and-return MMIO).
   */
  read(addr: number, cycles: number): number | null {
    const aligned = (addr & ~3) >>> 0;
    if (aligned === GPT_COUNTER_ADDR) return this.gptCounter(cycles);
    if (aligned === ENGINE_STATUS_ADDR) {
      let v = this.engineStatusStored;
      if (this.engineBusySinceCycle >= 0) {
        const elapsedMicros = (cycles - this.engineBusySinceCycle) / Math.max(1, this.clockHz() / 1_000_000);
        if (elapsedMicros >= ENGINE_BUSY_MICROS) {
          this.engineBusySinceCycle = -1;
          v &= ~1;
          this.engineStatusStored = v;
        } else {
          v |= 1;
        }
      }
      return v >>> 0;
    }
    return null;
  }

  /**
   * Write overlay. Returns true when the write is fully handled by a
   * model; false lets the caller apply its generic store as well.
   */
  write(addr: number, size: 1 | 2 | 4, value: number, cycles: number): boolean {
    const aligned = (addr & ~3) >>> 0;
    if (aligned === ENGINE_STATUS_ADDR && size === 4) {
      this.engineStatusStored = value >>> 0;
      // A word write setting bit 0 starts the operation (model 2); a
      // write clearing bit 0 leaves the block idle.
      this.engineBusySinceCycle = (value & 1) !== 0 ? cycles : -1;
      return true;
    }
    return false;
  }

  /** Test/debug view: is the engine modelled busy right now? */
  get engineBusy(): boolean {
    return this.engineBusySinceCycle >= 0;
  }
}
