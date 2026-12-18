/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 117 seeded input cases (11 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083025a6 — S605 CM4 image, flash 0x083025A6, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083025a6__083025a6.c.
 *
 * Original disassembly:
 *   mov r3, r0
 *   .L83025a8_083025a6:
 *   ldrb.w r2, [r1], #1
 *   strb.w r2, [r3], #1
 *   cmp r2, #0
 *   bne .L83025a8_083025a6
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083025a6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
L83025a8_083025a6:
    r2 = *(uint8_t *)(uintptr_t)r1;
    r1 += 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 += 1;
    if (r2 != 0) {
        goto L83025a8_083025a6;
    }
    return a0;
}
