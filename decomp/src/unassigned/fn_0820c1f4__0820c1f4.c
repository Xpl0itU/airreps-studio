/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820c1f4 — S705 CM4 image, flash 0x0820C1F4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820c1f4__0820c1f4.c.
 *
 * Original disassembly:
 *   push {r4}
 *   cbz r0, .L820c204_0820c1f4
 *   cbz r1, .L820c204_0820c1f4
 *   cbz r2, .L820c204_0820c1f4
 *   ldr.w r4, [sp], #4
 *   b.w ext_082fda30
 *   .L820c204_0820c1f4:
 *   mov.w r0, #-1
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082fda30(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c1f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0 && a1 != 0 && a2 != 0)
        return ext_082fda30(a0, a1, a2, a3);
    return 0xffffffff;
}
