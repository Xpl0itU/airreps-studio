/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e6918 — S605 CM4 image, flash 0x081E6918, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e6918__081e6918.c.
 *
 * Original disassembly:
 *   cbz r1, .L81e6930_081e6918
 *   cbz r0, .L81e6930_081e6918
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
 *   .L81e6930_081e6918:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e6918(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3;
    if (r1 == 0u) {
        goto L81e6930_081e6918;
    }
    if (r0 == 0u) {
        goto L81e6930_081e6918;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r1);
    *(uint8_t *)((uint8_t *)(uintptr_t)r0) = (uint8_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0x10);
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 4);
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 2) = (uint16_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1) = (uint8_t)r3;
    r0 = 0u;
    return r0;
L81e6930_081e6918:
    r0 = 0xffffffffu;
    return r0;
}
