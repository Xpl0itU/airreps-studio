/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 113 seeded input cases (15 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08301850 — S605 CM4 image, flash 0x08301850, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08301850__08301850.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   subs r1, #1
 *   movs r4, #0
 *   .L8301856_08301850:
 *   cmp r2, r4
 *   bne .L830185e_08301850
 *   movs r0, #0
 *   b .L830186a_08301850
 *   .L830185e_08301850:
 *   ldrb r3, [r0, r4]
 *   adds r4, #1
 *   ldrb r5, [r1, r4]
 *   cmp r3, r5
 *   beq .L8301856_08301850
 *   subs r0, r3, r5
 *   .L830186a_08301850:
 *   pop {r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08301850(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1 - 1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t r4 = 0;
    uint32_t r5;

L8301856_08301850:
    if (r2 != r4) {
        goto L830185e_08301850;
    }
    r0 = 0;
    goto L830186a_08301850;
L830185e_08301850:
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r4);
    r4 += 1;
    r5 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r4);
    if (r3 == r5) {
        goto L8301856_08301850;
    }
    r0 = r3 - r5;
L830186a_08301850:
    return r0;
}
