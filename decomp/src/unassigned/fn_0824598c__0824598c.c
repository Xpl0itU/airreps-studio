/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824598c — S705 CM4 image, flash 0x0824598C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824598c__0824598c.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   movs r0, #0
 *   b.w ext_0824595c
 *   .word 0x082454b9  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824595c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824598c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x082454b9u;
    uint32_t r0 = 0;
    return ext_0824595c(r0, r1, a2, a3);
}
