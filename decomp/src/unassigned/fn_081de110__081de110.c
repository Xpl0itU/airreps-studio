/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081de110 — S705 CM4 image, flash 0x081DE110, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081de110__081de110.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [r2, #0x74]
 *   orr.w r3, r3, #1
 *   str r3, [r2, #0x74]
 *   b.w ext_081de09c
 *   .word 0xa2080000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de09c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0xa2080000u;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x74);
    r3 = r3 | 1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x74) = r3;
    return ext_081de09c(a0, a1, r2, r3);
}
