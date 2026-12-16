/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d1a4c — S705 CM4 image, flash 0x082D1A4C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d1a4c__082d1a4c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movw.w r2, #0x101c
 *   ldr r2, [r3, r2]
 *   ldr r1, [r2, #8]
 *   movw.w r2, #0x104b
 *   str r1, [r3, r2]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d1a4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98;
    uint32_t r2 = 0x101c;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r2);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 8);
    r2 = 0x104b;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r2) = r1;
    return a0;
}
