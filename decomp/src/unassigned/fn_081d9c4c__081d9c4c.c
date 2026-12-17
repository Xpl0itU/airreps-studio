/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d9c4c — S605 CM4 image, flash 0x081D9C4C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9c4c__081d9c4c.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   ldr r2, [pc, #8]
 *   mov r1, r3
 *   movs r0, #1
 *   b.w ext_081d942c
 *   .word 0x04258368  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d942c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = 0x04258368;
    uint32_t r1 = r3;
    uint32_t r0 = 1;
    return ext_081d942c(r0, r1, r2, r3);
}
