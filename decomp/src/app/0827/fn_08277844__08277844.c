/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08277844 — S605 CM4 image, flash 0x08277844, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08277844__08277844.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   movs r3, #0
 *   .L8277848_08277844:
 *   cmp r3, #0x10
 *   bne .L827784e_08277844
 *   pop {r4, r5, pc}
 *   .L827784e_08277844:
 *   ldrb r4, [r0, r3]
 *   ldrb r5, [r1, r3]
 *   eors r4, r5
 *   strb r4, [r2, r3]
 *   adds r3, #1
 *   b .L8277848_08277844
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08277844(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;
    uint32_t r5;
L8277848_08277844:
    if (r3 == 0x10)
        return a0;
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r5 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3);
    r4 = r4 ^ r5;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + r3) = (uint8_t)r4;
    r3 = r3 + 1;
    goto L8277848_08277844;
}
