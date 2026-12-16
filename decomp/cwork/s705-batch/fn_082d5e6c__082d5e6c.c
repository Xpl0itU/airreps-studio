/*
 * fn_082d5e6c — S705 CM4 image, flash 0x082d5e6c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ands.w r0, r0, #1
 *   beq .L82d5e82_082d5e6c
 *   ldr r3, [pc, #0x10]
 *   ldrb.w r0, [r3, #0x357]
 *   cbz r0, .L82d5e82_082d5e6c
 *   subs r0, #1
 *   strb.w r0, [r3, #0x357]
 *   movs r0, #1
 * .L82d5e82_082d5e6c:
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d5e6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & 1;
    if (r0 == 0) {
        return r0;
    }
    uint32_t r3 = 0x04025b98;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x357);
    if (r0 == 0) {
        return r0;
    }
    r0 = r0 - 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x357) = (uint8_t)r0;
    return 1;
}
