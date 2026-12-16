/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081db92c — S705 CM4 image, flash 0x081DB92C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081db92c__081db92c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   ldr r3, [r3, #0x6c]
 *   lsls r0, r0, #2
 *   lsr.w r0, r3, r0
 *   and.w r0, r0, #7
 *   bx lr
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db92c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x6c);
    a0 = a0 << 2;
    return (r3 >> a0) & 7;
}
