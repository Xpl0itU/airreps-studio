/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 125 seeded input cases (3 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08342bc0 — S705 CM4 image, flash 0x08342BC0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08342bc0__08342bc0.c.
 *
 * Original disassembly:
 *   lsls r3, r1, #1
 *   subs r2, r2, r0
 *   .L8342bc4_08342bc0:
 *   tst.w r2, #0x8000000
 *   bne .L8342bce_08342bc0
 *   subs r2, r2, r3
 *   cbnz r1, .L8342bd0_08342bc0
 *   .L8342bce_08342bc0:
 *   bx lr
 *   .L8342bd0_08342bc0:
 *   add r0, r3
 *   b .L8342bc4_08342bc0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08342bc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = a1 << 1;
    uint32_t r2 = a2 - r0;

L8342bc4_08342bc0:
    if (r2 & 0x08000000u)
        return r0;
    r2 -= r3;
    if (a1 == 0)
        return r0;
    r0 += r3;
    goto L8342bc4_08342bc0;
}
