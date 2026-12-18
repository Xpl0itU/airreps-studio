/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0822c8e4 — S605 CM4 image, flash 0x0822C8E4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822c8e4__0822c8e4.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   movs r1, #0x26
 *   b.w ext_0822bb84
 *   .word 0x0830d808  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822bb84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822c8e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x0830d808u;
    uint32_t r1 = 0x26u;
    return ext_0822bb84(r0, r1, a2, a3);
}
