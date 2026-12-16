/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082d0068 — S705 CM4 image, flash 0x082D0068, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d0068__082d0068.c.
 *
 * Original disassembly:
 *   ldr.w r0, [r0, #0x2ac]
 *   cbz r0, .L82d0084_082d0068
 *   ldrb.w r3, [r0, #0x31]
 *   cmp r3, #1
 *   bne .L82d0082_082d0068
 *   ldrb r3, [r0]
 *   cmp r3, #3
 *   ite eq
 *   ldrbeq r0, [r0, #0xe]
 *   ldrbne r0, [r0, #0xd]
 *   bx lr
 *   .L82d0082_082d0068:
 *   movs r0, #0
 *   .L82d0084_082d0068:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d0068(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x2ac);
    uint32_t r3;
    if (r0 != 0) {
        r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x31);
        if (r3 == 1) {
            r3 = *(uint8_t *)(uintptr_t)r0;
            if (r3 == 3) {
                r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
            } else {
                r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xd);
            }
        } else {
            r0 = 0;
        }
    }
    return r0;
}
