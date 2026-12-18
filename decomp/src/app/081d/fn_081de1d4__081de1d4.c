/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081de1d4 — S705 CM4 image, flash 0x081DE1D4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081de1d4__081de1d4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   mov.w r2, #0x5800
 *   str r2, [r3]
 *   b.w ext_081de110
 *   .word 0xa2080000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de110(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de1d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2080000u;
    uint32_t r2 = 0x5800u;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return ext_081de110(a0, a1, r2, r3);
}
