/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081de444 — S705 CM4 image, flash 0x081DE444, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081de444__081de444.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3, #0x74]
 *   and.w r0, r0, #0x600
 *   sub.w r3, r0, #0x600
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0xa2080000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081de444(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)0xa2080000 + 0x74);
    r0 &= 0x600;
    uint32_t r3 = r0 - 0x600;
    r0 = 0 - r3;
    uint32_t c = (r3 == 0) ? 1u : 0u;
    r0 = r0 + r3 + c;
    return r0;
}
