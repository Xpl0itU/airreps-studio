/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828b5fc — S605 CM4 image, flash 0x0828B5FC, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828b5fc__0828b5fc.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   b.w ext_08283cd8
 *   .word 0x0828b0ed  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283cd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828b5fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = *(uint32_t *)(uintptr_t)0x0828b604;
    return ext_08283cd8(a0, r1, a2, a3);
}
