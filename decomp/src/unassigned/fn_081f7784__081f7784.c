/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f7784 — S605 CM4 image, flash 0x081F7784, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f7784__081f7784.c.
 *
 * Original disassembly:
 *   cbz r0, .L81f77a0_081f7784
 *   ldrb r3, [r0, #3]
 *   ldrb r0, [r0, #2]
 *   cbnz r3, .L81f7796_081f7784
 *   ands.w r0, r0, #3
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .L81f7796_081f7784:
 *   and.w r0, r0, #3
 *   subs r3, r0, #3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L81f77a0_081f7784:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f7784(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    if (r3 == 0) {
        r0 = r0 & 3;
        if (r0 != 0) {
            r0 = 1;
        }
        return r0;
    }
    r0 = r0 & 3;
    r3 = r0 - 3;
    uint32_t carry = (0u >= r3) ? 1u : 0u;
    r0 = 0u - r3;
    uint32_t sum = (uint32_t)((uint64_t)r0 + r3 + carry);
    r0 = sum;
    return r0;
}
