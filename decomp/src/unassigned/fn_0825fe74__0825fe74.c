/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825fe74 — S605 CM4 image, flash 0x0825FE74, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825fe74__0825fe74.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0826525c
 *   bl ext_08265944
 *   mov.w r1, #0x12c
 *   movs r0, #3
 *   bl ext_08304e38
 *   pop.w {r3, lr}
 *   b.w ext_0824a4f0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824a4f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826525c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265944(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08304e38(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825fe74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = ext_0826525c(a0, a1, a2, a3);
    r0 = ext_08265944(r0, a1, a2, a3);
    r0 = ext_08304e38(3u, 0x12cu, a2, a3);
    return ext_0824a4f0(r0, 0x12cu, a2, a3);
}
