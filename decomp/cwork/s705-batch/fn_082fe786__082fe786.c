/*
 * fn_082fe786 — S705 CM4 image, flash 0x082fe786, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r0
 * .L82fe788_082fe786:
 *   ldrb.w r2, [r1], #1
 *   strb.w r2, [r3], #1
 *   cmp r2, #0
 *   bne .L82fe788_082fe786
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082fe786(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3 = a0;
L82fe788_082fe786:
    r2 = *(uint8_t *)(uintptr_t)r1;
    r1 += 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 += 1;
    if (r2 != 0) {
        goto L82fe788_082fe786;
    }
    return a0;
}
