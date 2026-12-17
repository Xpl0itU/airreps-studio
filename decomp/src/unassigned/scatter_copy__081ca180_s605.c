/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 113 seeded input cases (15 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * scatter_copy — S605 CM4 image, flash 0x081CA180, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ca180__081ca180.c.
 *
 * Original disassembly:
 *   cmp r2, r3
 *   ittt lo
 *   ldrlo.w r0, [r1], #4
 *   strlo.w r0, [r2], #4
 *   blo .L81ca180_081ca180
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scatter_copy(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
L81ca180_081ca180:
    if (r2 < r3) {
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4;
        *(uint32_t *)((uint8_t *)(uintptr_t)r2) = r0;
        r2 += 4;
        goto L81ca180_081ca180;
    }
    return r0;
}
