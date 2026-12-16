/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833b2d8 — S705 CM4 image, flash 0x0833B2D8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833b2d8__0833b2d8.c.
 *
 * Original disassembly:
 *   cbz r2, .L833b2e2_0833b2d8
 *   subs r0, r1, r0
 *   str r0, [r2]
 *   movs r0, #0
 *   bx lr
 *   .L833b2e2_0833b2d8:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b2d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 0) {
        return 0xffffffff;
    }
    uint32_t r0 = a1 - a0;
    *(uint32_t *)(uintptr_t)a2 = r0;
    return 0;
}
