/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08251b0c — S705 CM4 image, flash 0x08251B0C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08251b0c__08251b0c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   bl ext_0823dd18
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_08246054
 *   .word 0x082516ed  @ pool +0x14
 *   .word 0x0825150d  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823dd18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08246054(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08251b0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0823dd18(0x082516ed, a1, a2, a3);
    return ext_08246054(0x0825150d, a1, a2, a3);
}
