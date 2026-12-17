/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e4f3c — S605 CM4 image, flash 0x082E4F3C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e4f3c__082e4f3c.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x10]
 *   ldr r0, [r2, #8]
 *   movw.w r3, #0x271
 *   muls r3, r0, r3
 *   ldrh r0, [r2, #0xc]
 *   add.w r0, r0, r3, lsr #1
 *   bx lr
 *   .word 0x14246198  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e4f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14246198u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 8);
    uint32_t r3 = 0x271u;
    r3 = r0 * r3;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r2 + 0xc);
    r0 = r0 + (r3 >> 1);
    return r0;
}
