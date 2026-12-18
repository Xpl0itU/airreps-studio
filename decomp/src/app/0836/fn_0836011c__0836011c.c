/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0836011c — S605 CM4 image, flash 0x0836011C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0836011c__0836011c.c.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L836012a_0836011c
 *   cmp r1, #3
 *   itt eq
 *   ldreq r3, [pc, #4]
 *   streq.w r3, [r0, #0xb4]
 *   .L836012a_0836011c:
 *   bx lr
 *   .word 0x04021b85  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0836011c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 1 && a1 == 3) {
        uint32_t r3 = 0x04021b85u;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xb4) = r3;
    }
    return a0;
}
