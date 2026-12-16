/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08280f3c — S705 CM4 image, flash 0x08280F3C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08280f3c__08280f3c.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   movs r3, #0xbd
 *   movs r1, #0x28
 *   movs r0, #0
 *   b.w ext_0827e55c
 *   .word 0x083250d1  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e55c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08280f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x083250d1;
    uint32_t r3 = 0xbd;
    uint32_t r1 = 0x28;
    uint32_t r0 = 0;
    return ext_0827e55c(r0, r1, r2, r3);
}
