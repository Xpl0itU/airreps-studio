/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 117 seeded input cases (11 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * scatter_zero — S605 CM4 image, flash 0x081CA190, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ca190__081ca190.c.
 *
 * Original disassembly:
 *   cmp r2, r3
 *   ittt lo
 *   movlo r0, #0
 *   strlo.w r0, [r2], #4
 *   blo .L81ca190_081ca190
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scatter_zero(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
L81ca190_081ca190:
    if (r2 < r3) {
        r0 = 0;
        *(uint32_t *)((uint8_t *)(uintptr_t)r2) = r0;
        r2 += 4;
        goto L81ca190_081ca190;
    }
    return r0;
}
