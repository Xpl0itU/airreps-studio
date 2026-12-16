/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08335780 — S705 CM4 image, flash 0x08335780, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08335780__08335780.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #4]
 *   str r3, [r1, #4]
 *   ldr r2, [r3, #8]
 *   str r2, [r1, #8]
 *   str r1, [r2, #4]
 *   str r1, [r3, #8]
 *   str r0, [r1, #0x10]
 *   ldr r3, [r0]
 *   adds r3, #1
 *   str r3, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08335780(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    (void)a3;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = r3;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x10) = a0;
    r3 = *(uint32_t *)(uintptr_t)a0;
    r3 = r3 + 1;
    *(uint32_t *)(uintptr_t)a0 = r3;
    return a0;
}
