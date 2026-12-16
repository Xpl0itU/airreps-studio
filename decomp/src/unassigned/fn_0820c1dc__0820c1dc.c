/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820c1dc — S705 CM4 image, flash 0x0820C1DC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820c1dc__0820c1dc.c.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r3, r0
 *   cbz r0, .L820c1ec_0820c1dc
 *   cbz r2, .L820c1ec_0820c1dc
 *   ldr.w r4, [sp], #4
 *   b.w ext_08262838
 *   .L820c1ec_0820c1dc:
 *   mov r0, r3
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c1dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    if (a0 != 0 && a2 != 0)
        return ext_08262838(a0, a1, a2, r3);
    return r3;
}
