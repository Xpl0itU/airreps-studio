/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081e68d8 — S705 CM4 image, flash 0x081E68D8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e68d8__081e68d8.c.
 *
 * Original disassembly:
 *   cbz r1, .L81e68f0_081e68d8
 *   cbz r0, .L81e68f0_081e68d8
 *   ldrb r3, [r1]
 *   strb r3, [r0]
 *   ldr r3, [r1, #0x10]
 *   strb r3, [r0, #4]
 *   ldrh r3, [r1, #4]
 *   strh r3, [r0, #2]
 *   ldrb r3, [r1, #1]
 *   strb r3, [r0, #1]
 *   movs r0, #0
 *   bx lr
 *   .L81e68f0_081e68d8:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e68d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == 0) {
        goto L81e68f0_081e68d8;
    }
    if (a0 == 0) {
        goto L81e68f0_081e68d8;
    }
    uint32_t r3 = *(uint8_t *)(uintptr_t)a1;
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x10);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 2) = (uint16_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)r3;
    return 0;
L81e68f0_081e68d8:
    return (uint32_t)-1;
}
