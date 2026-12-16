/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082369bc — S705 CM4 image, flash 0x082369BC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082369bc__082369bc.c.
 *
 * Original disassembly:
 *   mov r3, r0
 *   cmp r3, #9
 *   mov r0, r1
 *   bne .L82369ca_082369bc
 *   ldr r3, [r1, #0x1c]
 *   movs r1, #0x86
 *   .L82369c8_082369bc:
 *   bx r3
 *   .L82369ca_082369bc:
 *   cmp r3, #0x10
 *   bne .L82369d4_082369bc
 *   ldr r3, [r1, #0x1c]
 *   movs r1, #0x87
 *   b .L82369c8_082369bc
 *   .L82369d4_082369bc:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082369bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = a1;
    if (r3 == 9) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x1c);
        uint32_t r1 = 0x86;
        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, a2, r3);
    }
    if (r3 == 0x10) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x1c);
        uint32_t r1 = 0x87;
        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, a2, r3);
    }
    return r0;
}
