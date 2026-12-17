/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e0f88 — S605 CM4 image, flash 0x081E0F88, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e0f88__081e0f88.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrd.w r0, r1, [r3]
 *   bx lr
 *   .word 0x1420abc8  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e0f88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1420abc8;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)r1;
    return r0;
}
