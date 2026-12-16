/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f6c68 — S705 CM4 image, flash 0x081F6C68, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f6c68__081f6c68.c.
 *
 * Original disassembly:
 *   cbz r0, .L81f6c84_081f6c68
 *   ldrb r3, [r0, #3]
 *   ldrb r0, [r0, #2]
 *   cbnz r3, .L81f6c7a_081f6c68
 *   ands.w r0, r0, #3
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .L81f6c7a_081f6c68:
 *   and.w r0, r0, #3
 *   subs r3, r0, #3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L81f6c84_081f6c68:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f6c68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0;
    }
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    if (r3 != 0) {
        r0 = r0 & 3;
        return (r0 == 3) ? 1 : 0;
    }
    r0 = r0 & 3;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
