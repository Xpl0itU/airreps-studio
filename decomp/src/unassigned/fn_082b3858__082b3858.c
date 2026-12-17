/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082b3858 — S605 CM4 image, flash 0x082B3858, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b3858__082b3858.c.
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

uint32_t fn_082b3858(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    uint32_t r0 = a0 + r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 5);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 6) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 7);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 8) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 1);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 3);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 4) = (uint16_t)r3;
    return r0;
}
