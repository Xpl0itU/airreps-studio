/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828990c — S705 CM4 image, flash 0x0828990C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828990c__0828990c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828b420
 *   movs r0, #0xff
 *   bl ext_0828a560
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   movs r2, #8
 *   movs r1, #0
 *   b.w ext_08262838
 *   .word 0x14241414  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828a560(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b420(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828990c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0828b420(a0, a1, a2, a3);
    (void)ext_0828a560(0xff, a1, a2, a3);
    return ext_08262838(0x14241414, 0, 8, a3);
}
