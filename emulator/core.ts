/**
 * Core interface for the integrated AB1571AM emulator (docs/timing-model.md
 * §8). One SoC hosts every core against ONE shared memory map and ONE clock
 * tree; cores advance in lockstep quanta under the SoC scheduler so
 * cross-core timing (CCNI latency, the ANC deliverability deadline) is
 * measured on a single time base.
 *
 * A core implementation must:
 *  - consume a cycle budget expressed in ITS OWN clock domain and report
 *    the cycles actually consumed (the SoC converts via the shared clock
 *    tree ratios);
 *  - expose a halted/fault state the SoC can report;
 *  - never touch another core's internals — all interaction goes through
 *    the shared bus (memory-mapped CCNI mailboxes, shared SYSRAM).
 *
 * The Cortex-M4 core (cm4.ts) implements this today. The Xtensa HiFi DSP
 * endpoint (dspCore.ts) implements the IPC/timing contract with its
 * internals stubbed at documented fidelity; the real Xtensa core drops in
 * behind this same interface when the decomp track enables it.
 */

export interface CoreStatus {
  /** Program counter / representative execution address, if meaningful. */
  pc: number;
  /** Total cycles consumed in this core's own clock domain. */
  cycles: number;
  /** Total instructions retired (0 when the core does not execute code). */
  instructions: number;
  halted: string | null;
  faultInfo: string | null;
}

export interface EmulatorCore {
  /** Short identifier used in reports ("cm4", "dsp0"). */
  readonly id: string;
  /** This core's clock in Hz, derived from the shared clock tree. */
  readonly clockHz: number;
  /**
   * Advance the core by up to `budgetCycles` of ITS OWN clock.
   * Returns the cycles actually consumed (<= budget, less when the core
   * halts, waits, or has no work in this quantum).
   */
  step(budgetCycles: number): number;
  status(): CoreStatus;
  reset(): void;
}

/**
 * The shared clock tree (docs/timing-model.md §1). One XO (26 MHz,
 * FIRMWARE-PROVEN) feeds the PLLs; each core's clock derives from it.
 * CM4: 208 MHz is the PUBLIC-DOC maximum and the modelling default — the
 * firmware's DVFS operating point is UNKNOWN, so the SoC takes the CM4
 * clock as a parameter and reports all times against the stated value.
 * DSP: 416 MHz PUBLIC-DOC maximum, same caveat.
 */
export interface ClockTree {
  xoHz: number;
  cm4Hz: number;
  dspHz: number;
}

export const DEFAULT_CLOCK_TREE: ClockTree = {
  xoHz: 26_000_000,
  cm4Hz: 208_000_000,
  dspHz: 416_000_000,
};
