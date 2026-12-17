/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08347344 — S605 CM4 image, flash 0x08347344, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08347344__08347344.c.
 *
 * Original disassembly:
 *   movw.w r3, #0x9c4
 *   udiv.w r3, r0, r3
 *   lsls r3, r3, #1
 *   uxth r3, r3
 *   cmp r3, #1
 *   itte hi
 *   subhi r3, #2
 *   uxthhi r0, r3
 *   movls r0, #0
 *   cmp r0, r1
 *   it hs
 *   movhs r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08347344(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x9c4u;
    r3 = a0 / r3;
    r3 = r3 << 1;
    r3 = r3 & 0xffffu;
    uint32_t r0;
    if (r3 > 1u) {
        r3 = r3 - 2u;
        r0 = r3 & 0xffffu;
    } else {
        r0 = 0;
    }
    if (r0 >= a1) {
        r0 = a1;
    }
    return r0;
}
