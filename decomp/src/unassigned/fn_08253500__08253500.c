/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08253500 — S605 CM4 image, flash 0x08253500, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08253500__08253500.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   bl ext_0823f644
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_08247980
 *   .word 0x082530e1  @ pool +0x14
 *   .word 0x08252f01  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823f644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08247980(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253500(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0823f644(0x082530e1, a1, a2, a3);
    return ext_08247980(0x08252f01, a1, a2, a3);
}
