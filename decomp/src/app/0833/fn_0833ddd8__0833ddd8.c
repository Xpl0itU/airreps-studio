/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833ddd8 — S705 CM4 image, flash 0x0833DDD8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833ddd8__0833ddd8.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0xa
 *   .L833dddc_0833ddd8:
 *   cmp r0, #9
 *   bhi .L833ddea_0833ddd8
 *   cbz r0, .L833dde4_0833ddd8
 *   adds r3, #1
 *   .L833dde4_0833ddd8:
 *   add.w r0, r3, #0x1d
 *   bx lr
 *   .L833ddea_0833ddd8:
 *   adds r3, #1
 *   udiv.w r0, r0, r2
 *   b .L833dddc_0833ddd8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ddd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = 0xa;
    uint32_t r3 = 0;
L833dddc_0833ddd8:
    if (r0 > 9) {
        r3 += 1;
        r0 = r0 / r2;
        goto L833dddc_0833ddd8;
    }
    if (r0 != 0) {
        r3 += 1;
    }
    return r3 + 0x1d;
}
