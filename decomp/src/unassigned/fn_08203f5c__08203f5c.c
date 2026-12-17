/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08203f5c — S605 CM4 image, flash 0x08203F5C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08203f5c__08203f5c.c.
 *
 * Original disassembly:
 *   cmp r0, #4
 *   bne .L8203f6e_08203f5c
 *   ldrb r0, [r1]
 *   cmp r0, #2
 *   bne .L8203f6e_08203f5c
 *   ldr r3, [r1, #4]
 *   cbnz r3, .L8203f6e_08203f5c
 *   b.w ext_08203bdc
 *   .L8203f6e_08203f5c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08203bdc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203f5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    if (r0 != 4) {
        goto L8203f6e_08203f5c;
    }
    r0 = *(uint8_t *)(uintptr_t)r1;
    if (r0 != 2) {
        goto L8203f6e_08203f5c;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 4);
    if (r3 != 0) {
        goto L8203f6e_08203f5c;
    }
    return ext_08203bdc(r0, r1, r2, r3);
L8203f6e_08203f5c:
    return r0;
}
