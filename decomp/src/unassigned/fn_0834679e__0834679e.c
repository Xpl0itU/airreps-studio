/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0834679e — S605 CM4 image, flash 0x0834679E, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834679e__0834679e.c.
 *
 * Original disassembly:
 *   subs r0, r1, r0
 *   eor.w r0, r0, #0x8000000
 *   ubfx.w r0, r0, #0x1b, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834679e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a1 - a0;
    r0 = r0 ^ 0x08000000u;
    r0 = (r0 >> 0x1b) & 1u;
    return r0;
}
