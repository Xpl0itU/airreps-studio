/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824d20a — S705 CM4 image, flash 0x0824D20A, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824d20a__0824d20a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   movs r0, #5
 *   bl ext_08253684
 *   pop.w {r3, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   movs r0, #0x13
 *   b.w ext_08253684
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253684(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824d20a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08253684(5, 0, 1, a3);
    return ext_08253684(0x13, 0, 1, a3);
}
