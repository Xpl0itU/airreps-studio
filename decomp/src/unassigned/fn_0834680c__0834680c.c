/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 123 seeded input cases (5 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0834680c — S605 CM4 image, flash 0x0834680C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834680c__0834680c.c.
 *
 * Original disassembly:
 *   lsls r3, r1, #1
 *   subs r2, r2, r0
 *   .L8346810_0834680c:
 *   tst.w r2, #0x8000000
 *   bne .L834681a_0834680c
 *   subs r2, r2, r3
 *   cbnz r1, .L834681c_0834680c
 *   .L834681a_0834680c:
 *   bx lr
 *   .L834681c_0834680c:
 *   add r0, r3
 *   b .L8346810_0834680c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834680c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = a1 << 1;
    uint32_t r2 = a2 - a0;
L8346810_0834680c:
    if ((r2 & 0x08000000u) != 0) {
        return r0;
    }
    r2 = r2 - r3;
    if (a1 == 0) {
        return r0;
    }
    r0 = r0 + r3;
    goto L8346810_0834680c;
}
