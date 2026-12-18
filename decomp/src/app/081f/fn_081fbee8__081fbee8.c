/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 65 seeded input cases (63 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fbee8 — S605 CM4 image, flash 0x081FBEE8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fbee8__081fbee8.c.
 *
 * Original disassembly:
 *   add.w r1, r0, r1, lsl #2
 *   movs r3, #0
 *   .L81fbeee_081fbee8:
 *   cmp r0, r1
 *   blo .L81fbef4_081fbee8
 *   bx lr
 *   .L81fbef4_081fbee8:
 *   ldr.w r2, [r1, #-0x4]!
 *   orr.w r3, r3, r2, lsr #1
 *   str r3, [r1]
 *   lsls r3, r2, #0x1f
 *   b .L81fbeee_081fbee8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fbee8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 + (a1 << 2);
    uint32_t r3 = 0;
    uint32_t r2;

L81fbeee_081fbee8:
    if (a0 < r1) goto L81fbef4_081fbee8;
    return a0;
L81fbef4_081fbee8:
    r1 = r1 - 4;
    r2 = *(uint32_t *)(uintptr_t)r1;
    r3 = r3 | (r2 >> 1);
    *(uint32_t *)(uintptr_t)r1 = r3;
    r3 = r2 << 31;
    goto L81fbeee_081fbee8;
}
