/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 74 seeded input cases (54 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082ab0e8 — S705 CM4 image, flash 0x082AB0E8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ab0e8__082ab0e8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   str.w r0, [r3, #0x230]
 *   str.w r1, [r3, #0x234]
 *   str.w r2, [r3, #0x238]
 *   movs r2, #1
 *   str.w r2, [r3, #0x244]
 *   .L82ab0fc_082ab0e8:
 *   ldr.w r2, [r3, #0x24c]
 *   lsls r2, r2, #0x1e
 *   bmi .L82ab0fc_082ab0e8
 *   bx lr
 *   .word 0xb0010000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ab0e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x230) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x234) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x238) = a2;
    uint32_t r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x244) = r2;
L82ab0fc_082ab0e8:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x24c);
    r2 <<= 30;
    if ((r2 & 0x80000000u) != 0) {
        goto L82ab0fc_082ab0e8;
    }
    return a0;
}
