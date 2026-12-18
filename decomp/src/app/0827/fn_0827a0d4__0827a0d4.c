/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827a0d4 — S605 CM4 image, flash 0x0827A0D4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827a0d4__0827a0d4.c.
 *
 * Original disassembly:
 *   sub.w r1, r0, #0x1c
 *   ldr r2, [pc, #8]
 *   movw.w r3, #0x9fb
 *   movs r0, #0
 *   b.w ext_08280888
 *   .word 0x08328785  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08280888(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a0d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08280888(0, a0 - 0x1c, 0x08328785, 0x9fb);
}
