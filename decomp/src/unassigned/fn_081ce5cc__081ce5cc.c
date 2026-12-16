/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ce5cc — S705 CM4 image, flash 0x081CE5CC, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ce5cc__081ce5cc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3, #0x18]
 *   bfi.w r2, r0, #0x10, #9
 *   str r2, [r3, #0x18]
 *   ldr r2, [r3, #0x18]
 *   orr.w r2, r2, #1
 *   str r2, [r3, #0x18]
 *   bx lr
 *   .word 0xa2060000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ce5cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r3 = 0xa2060000u;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    r2 = (r2 & ~(0x1ffu << 16)) | ((a0 & 0x1ffu) << 16);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    r2 = r2 | 1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = r2;
    return a0;
}
