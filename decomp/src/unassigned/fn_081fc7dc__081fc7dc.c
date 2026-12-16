/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fc7dc — S705 CM4 image, flash 0x081FC7DC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fc7dc__081fc7dc.c.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r4, r0
 *   mov r0, r1
 *   mov r1, r2
 *   mov r2, r3
 *   cbnz r4, .L81fc7f0_081fc7dc
 *   ldr.w r4, [sp], #4
 *   b.w ext_08264098
 *   .L81fc7f0_081fc7dc:
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fc7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a1;
    uint32_t r1 = a2;
    uint32_t r2 = a3;
    if (a0 == 0) {
        return ext_08264098(r0, r1, r2, a3);
    }
    return r0;
}
