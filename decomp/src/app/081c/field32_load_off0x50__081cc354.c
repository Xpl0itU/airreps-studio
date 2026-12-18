/*
 * Conversion proof (Task DM, 2026-12-15): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 101 case(s) (not gated, see model note)
 * Coverage: basic-block coverage 1/1 blocks (128 completed coverage runs, directed cases included).
 * Proof tools: decomp/cwork/tools/verify_dm_batch.py; record: decomp/cwork/adjudication-dm-batch.json.
 * field32_load_off0x50__081cc354 — S865 CM4 image, flash 0x081CC354.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate source: decomp/cwork/dm/fn_081cc354__081cc354.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0x50]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_load_off0x50__081cc354(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    /* The load into scratch r3 is preserved (volatile): its fault
     * behaviour on a bad a0 is part of the function's semantics.
     * The return value is a0 unchanged. */
    volatile uint32_t loaded =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x50);
    (void)loaded;
    return a0;
}
