/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f177c — S605 CM4 image, flash 0x081F177C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f177c__081f177c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081f0fba
 *   cmp r0, #1
 *   pop.w {r3, lr}
 *   mov.w r1, #0
 *   ite ne
 *   movne r0, #3
 *   moveq r0, #2
 *   b.w ext_081f0d54
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0d54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0fba(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f177c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081f0fba(a0, a1, a2, a3);
    uint32_t r1 = 0;
    if (r0 != 1) {
        r0 = 3;
    } else {
        r0 = 2;
    }
    return ext_081f0d54(r0, r1, a2, a3);
}
