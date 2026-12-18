/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835cf9e — S605 CM4 image, flash 0x0835CF9E, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835cf9e__0835cf9e.c.
 *
 * Original disassembly:
 *   ldrd.w r2, r3, [r0]
 *   ldrd.w r0, r1, [r1]
 *   cmp r1, r3
 *   it eq
 *   cmpeq r0, r2
 *   ite lo
 *   movlo r0, #1
 *   movhs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835cf9e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)(uintptr_t)a1;
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    int lo;
    if (r1 == r3) {
        lo = (r0 < r2);
    } else {
        lo = (r1 < r3);
    }
    if (lo) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
