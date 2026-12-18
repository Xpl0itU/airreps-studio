/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d3090 — S605 CM4 image, flash 0x082D3090, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d3090__082d3090.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #8]
 *   movs r2, #0
 *   movs r0, #2
 *   b.w ext_081fde44
 *   .word 0x060ccd6b  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d3090(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060ccd6bu;
    uint32_t r2 = 0;
    uint32_t r0 = 2;
    return ext_081fde44(r0, r1, r2, a3);
}
