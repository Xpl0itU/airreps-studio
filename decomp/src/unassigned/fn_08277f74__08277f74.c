/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08277f74 — S705 CM4 image, flash 0x08277F74, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08277f74__08277f74.c.
 *
 * Original disassembly:
 *   sub.w r1, r0, #0x1c
 *   ldr r2, [pc, #8]
 *   movw.w r3, #0x9fb
 *   movs r0, #0
 *   b.w ext_0827e728
 *   .word 0x08324869  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08277f74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0827e728(0, a0 - 0x1c, 0x08324869, 0x9fb);
}
