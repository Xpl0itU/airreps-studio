/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f0ed4 — S605 CM4 image, flash 0x081F0ED4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f0ed4__081f0ed4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   strh r0, [r3]
 *   ldr r3, [pc, #8]
 *   movs r0, #0
 *   strh r1, [r3]
 *   bx lr
 *   .word 0x14230ca8  @ pool +0xc
 *   .word 0x14230c84  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f0ed4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14230ca8;
    *(uint16_t *)(uintptr_t)r3 = (uint16_t)a0;
    r3 = 0x14230c84;
    *(uint16_t *)(uintptr_t)r3 = (uint16_t)a1;
    return 0;
}
