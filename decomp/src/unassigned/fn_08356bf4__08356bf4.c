/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356bf4 — S705 CM4 image, flash 0x08356BF4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356bf4__08356bf4.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   mov r5, r2
 *   mov r2, r0
 *   bl ext_08356bd4
 *   mov r1, r5
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08356bbc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356bbc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08356bd4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356bf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08356bd4(a0, a1, a0, a3);
    return ext_08356bbc(a0, a2, a0, a3);
}
