/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 30 seeded input cases (98 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083322e8 — S705 CM4 image, flash 0x083322E8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083322e8__083322e8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   movs r2, #1
 *   strb r2, [r3]
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r3, #0x44]
 *   bic.w r2, r2, #0x3000000
 *   str r2, [r3, #0x44]
 *   .L83322f8_083322e8:
 *   ldr r2, [r3, #0x44]
 *   tst.w r2, #0x18000000
 *   bne .L83322f8_083322e8
 *   bx lr
 *   .word 0x14209a46  @ pool +0x1c
 *   .word 0xa0070000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083322e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;
    r3 = 0x14209a46;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 = 0xa0070000;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x44);
    r2 &= ~0x3000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x44) = r2;
L83322f8_083322e8:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x44);
    if ((r2 & 0x18000000u) != 0) goto L83322f8_083322e8;
    return a0;
}
