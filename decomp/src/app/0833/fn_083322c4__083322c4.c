/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 30 seeded input cases (98 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083322c4 — S705 CM4 image, flash 0x083322C4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083322c4__083322c4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   movs r2, #0
 *   strb r2, [r3]
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r3, #0x44]
 *   bic.w r2, r2, #0x3000000
 *   str r2, [r3, #0x44]
 *   .L83322d4_083322c4:
 *   ldr r2, [r3, #0x44]
 *   tst.w r2, #0x18000000
 *   bne .L83322d4_083322c4
 *   bx lr
 *   .word 0x14209a45  @ pool +0x1c
 *   .word 0xa0070000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083322c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;
    r3 = 0x14209a45;
    r2 = 0;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 = 0xa0070000;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x44);
    r2 &= ~0x3000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x44) = r2;
L83322d4_083322c4:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x44);
    if ((r2 & 0x18000000u) != 0) goto L83322d4_083322c4;
    return a0;
}
