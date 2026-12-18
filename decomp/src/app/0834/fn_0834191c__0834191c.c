/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0834191c — S605 CM4 image, flash 0x0834191C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834191c__0834191c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0836289c
 *   bl ext_08361d5c
 *   pop.w {r3, lr}
 *   ldr r0, [r0]
 *   b.w ext_0834206c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834206c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361d5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836289c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834191c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0836289c(a0, a1, a2, a3);
    r0 = ext_08361d5c(r0, a1, a2, a3);
    r0 = *(uint32_t *)(uintptr_t)r0;
    return ext_0834206c(r0, a1, a2, a3);
}
