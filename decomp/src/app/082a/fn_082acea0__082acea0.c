/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082acea0 — S605 CM4 image, flash 0x082ACEA0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082acea0__082acea0.c.
 *
 * Original disassembly:
 *   ldrsb.w r2, [r0]
 *   ldrsb.w r3, [r1]
 *   cmp r2, r3
 *   bgt .L82aceb6_082acea0
 *   ite lt
 *   movlt.w r0, #-1
 *   movge r0, #0
 *   bx lr
 *   .L82aceb6_082acea0:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082acea0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r2 = *(int8_t *)(uintptr_t)a0;
    int32_t r3 = *(int8_t *)(uintptr_t)a1;
    if (r2 > r3)
        goto L82aceb6_082acea0;
    if (r2 < r3)
        return 0xffffffffu;
    return 0;
L82aceb6_082acea0:
    return 1;
}
