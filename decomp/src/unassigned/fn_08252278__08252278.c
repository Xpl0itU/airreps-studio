/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08252278 — S705 CM4 image, flash 0x08252278, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08252278__08252278.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0]
 *   cmp r3, #0x53
 *   bne .L825228a_08252278
 *   ldr r3, [r0, #0x10]
 *   ldr r3, [r3]
 *   str r3, [r1]
 *   ldr r3, [r0, #0x10]
 *   ldr r3, [r3, #4]
 *   str r3, [r2]
 *   .L825228a_08252278:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08252278(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a0;
    if (r3 == 0x53) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
        r3 = *(uint32_t *)(uintptr_t)r3;
        *(uint32_t *)(uintptr_t)a1 = r3;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
        *(uint32_t *)(uintptr_t)a2 = r3;
    }
    return a0;
}
