/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fe546 — S605 CM4 image, flash 0x081FE546, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fe546__081fe546.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   str r1, [sp, #4]
 *   bl ext_081fe50c
 *   ldr r1, [sp, #4]
 *   movs r2, #0xff
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_081ffddc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe50c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ffddc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fe546(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fe50c(a0, a1, a2, a3);
    uint32_t r1 = a1;
    uint32_t r2 = 0xff;
    return ext_081ffddc(r0, r1, r2, a3);
}
