/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0830258c — S605 CM4 image, flash 0x0830258C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0830258c__0830258c.c.
 *
 * Original disassembly:
 *   uxtb r1, r1
 *   .L830258e_0830258c:
 *   mov r3, r0
 *   ldrb.w r2, [r0], #1
 *   cbz r2, .L830259e_0830258c
 *   cmp r2, r1
 *   bne .L830258e_0830258c
 *   .L830259a_0830258c:
 *   mov r0, r3
 *   bx lr
 *   .L830259e_0830258c:
 *   cmp r1, #0
 *   it ne
 *   movne r3, #0
 *   b .L830259a_0830258c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0830258c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1 & 0xffu;
    uint32_t r2;
    uint32_t r3;

L830258e_0830258c:
    r3 = r0;
    r2 = *(uint8_t *)(uintptr_t)r0;
    r0 += 1;
    if (r2 == 0) {
        goto L830259e_0830258c;
    }
    if (r2 != r1) {
        goto L830258e_0830258c;
    }
L830259a_0830258c:
    r0 = r3;
    return r0;
L830259e_0830258c:
    if (r1 != 0) {
        r3 = 0;
    }
    goto L830259a_0830258c;
}
