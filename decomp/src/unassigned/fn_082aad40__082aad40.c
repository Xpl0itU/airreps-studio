/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082aad40 — S705 CM4 image, flash 0x082AAD40, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082aad40__082aad40.c.
 *
 * Original disassembly:
 *   ldrsb.w r2, [r0]
 *   ldrsb.w r3, [r1]
 *   cmp r2, r3
 *   bgt .L82aad56_082aad40
 *   ite lt
 *   movlt.w r0, #-1
 *   movge r0, #0
 *   bx lr
 *   .L82aad56_082aad40:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082aad40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r2 = *(int8_t *)(uintptr_t)a0;
    int32_t r3 = *(int8_t *)(uintptr_t)a1;
    if (r2 > r3) {
        return 1;
    }
    if (r2 < r3) {
        return (uint32_t)-1;
    }
    return 0;
}
