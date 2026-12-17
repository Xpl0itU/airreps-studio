/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ca9d8 — S605 CM4 image, flash 0x081CA9D8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ca9d8__081ca9d8.c.
 *
 * Original disassembly:
 *   push {r0, lr}
 *   bl ext_081ca94c
 *   cmp r0, #0
 *   it mi
 *   cmnmi.w r0, #0
 *   pop {r0, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ca94c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ca9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081ca94c(a0, a1, a2, a3);
    if ((int32_t)r0 < 0)
        r0 = r0 + 0;
    return a0;
}
