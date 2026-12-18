/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082d21c8 — S605 CM4 image, flash 0x082D21C8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d21c8__082d21c8.c.
 *
 * Original disassembly:
 *   ldr.w r0, [r0, #0x2ac]
 *   cbz r0, .L82d21e4_082d21c8
 *   ldrb.w r3, [r0, #0x31]
 *   cmp r3, #1
 *   bne .L82d21e2_082d21c8
 *   ldrb r3, [r0]
 *   cmp r3, #3
 *   ite eq
 *   ldrbeq r0, [r0, #0xe]
 *   ldrbne r0, [r0, #0xd]
 *   bx lr
 *   .L82d21e2_082d21c8:
 *   movs r0, #0
 *   .L82d21e4_082d21c8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d21c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x2ac);
    if (r0 == 0) goto L82d21e4_082d21c8;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x31);
    if (r3 != 1) goto L82d21e2_082d21c8;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0);
    if (r3 == 3) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
    } else {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xd);
    }
    return r0;
L82d21e2_082d21c8:
    r0 = 0;
L82d21e4_082d21c8:
    return r0;
}
