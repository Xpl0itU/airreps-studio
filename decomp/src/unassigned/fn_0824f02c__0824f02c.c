/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824f02c — S705 CM4 image, flash 0x0824F02C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824f02c__0824f02c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r2, [pc, #0x14]
 *   mov.w r1, #0x210
 *   movs r0, #0
 *   bl ext_081fd420
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_0821fe94
 *   .word 0x0824ea8d  @ pool +0x18
 *   .word 0x0824ea29  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821fe94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824f02c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fd420(0, 0x210, 0x0824ea8d, a3);
    return ext_0821fe94(0x0824ea29, 0x210, 0x0824ea8d, a3);
}
