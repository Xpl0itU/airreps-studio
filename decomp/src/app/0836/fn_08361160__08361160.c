/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08361160 — S605 CM4 image, flash 0x08361160, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08361160__08361160.c.
 *
 * Original disassembly:
 *   and.w r3, r0, #3
 *   ands.w r0, r0, #3
 *   itt ne
 *   rsbne.w r0, r3, #4
 *   uxtbne r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08361160(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 & 3u;
    uint32_t r0 = a0 & 3u;
    if (r0 != 0) {
        r0 = 4u - r3;
        r0 = r0 & 0xffu;
    }
    return r0;
}
