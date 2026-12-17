/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08253c6c — S605 CM4 image, flash 0x08253C6C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08253c6c__08253c6c.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0]
 *   cmp r3, #0x53
 *   bne .L8253c7e_08253c6c
 *   ldr r3, [r0, #0x10]
 *   ldr r3, [r3]
 *   str r3, [r1]
 *   ldr r3, [r0, #0x10]
 *   ldr r3, [r3, #4]
 *   str r3, [r2]
 *   .L8253c7e_08253c6c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08253c6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a0;
    if (r3 != 0x53) {
        return a0;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    r3 = *(uint32_t *)(uintptr_t)r3;
    *(uint32_t *)(uintptr_t)a1 = r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    *(uint32_t *)(uintptr_t)a2 = r3;
    return a0;
}
