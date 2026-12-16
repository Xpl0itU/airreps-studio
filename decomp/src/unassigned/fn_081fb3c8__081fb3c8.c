/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 58 seeded input cases (70 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fb3c8 — S705 CM4 image, flash 0x081FB3C8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fb3c8__081fb3c8.c.
 *
 * Original disassembly:
 *   add.w r1, r0, r1, lsl #2
 *   movs r3, #0
 *   .L81fb3ce_081fb3c8:
 *   cmp r0, r1
 *   blo .L81fb3d4_081fb3c8
 *   bx lr
 *   .L81fb3d4_081fb3c8:
 *   ldr.w r2, [r1, #-0x4]!
 *   orr.w r3, r3, r2, lsr #1
 *   str r3, [r1]
 *   lsls r3, r2, #0x1f
 *   b .L81fb3ce_081fb3c8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb3c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a0 + (a1 << 2);
    uint32_t r3 = 0;

L81fb3ce_081fb3c8:
    if (r0 < r1) {
        goto L81fb3d4_081fb3c8;
    }
    return r0;
L81fb3d4_081fb3c8:
    {
        uint32_t r2;
        r1 -= 4;
        r2 = *(uint32_t *)(uintptr_t)r1;
        r3 |= r2 >> 1;
        *(uint32_t *)(uintptr_t)r1 = r3;
        r3 = r2 << 31;
        goto L81fb3ce_081fb3c8;
    }
}
