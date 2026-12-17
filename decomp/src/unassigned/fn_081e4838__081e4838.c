/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e4838 — S605 CM4 image, flash 0x081E4838, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e4838__081e4838.c.
 *
 * Original disassembly:
 *   cbnz r0, .L81e483e_081e4838
 *   mov r0, r1
 *   bx lr
 *   .L81e483e_081e4838:
 *   cmp r0, #1
 *   bne .L81e4846_081e4838
 *   adds r0, r1, #4
 *   bx lr
 *   .L81e4846_081e4838:
 *   cmp r0, #2
 *   ite eq
 *   addeq.w r0, r1, #9
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e4838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a1;
    }
    if (a0 == 1) {
        return a1 + 4;
    }
    if (a0 == 2) {
        return a1 + 9;
    }
    return 0;
}
