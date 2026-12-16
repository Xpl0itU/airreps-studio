/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082b16f8 — S705 CM4 image, flash 0x082B16F8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b16f8__082b16f8.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   add r0, r3
 *   ldrh.w r3, [r0, #5]
 *   strh r3, [r1, #6]
 *   ldrh.w r3, [r0, #7]
 *   strh r3, [r1, #8]
 *   ldrh.w r3, [r0, #1]
 *   strh r3, [r1, #2]
 *   ldrh.w r3, [r0, #3]
 *   strh r3, [r1, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b16f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3 = *(uint16_t *)(uintptr_t)r0;
    r0 = r0 + r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 5);
    *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 6) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 7);
    *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 8) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 1);
    *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 2) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 3);
    *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 4) = (uint16_t)r3;
    return r0;
}
