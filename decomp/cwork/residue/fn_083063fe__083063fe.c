/*
 * fn_083063fe — S865 CM4 image, flash 0x083063fe, 16 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r0
 * .L8306400_083063fe:
 *   ldrb.w r2, [r1], #1
 *   strb.w r2, [r3], #1
 *   cmp r2, #0
 *   bne .L8306400_083063fe
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083063fe(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r1 = a1;
    uint32_t r2;

L8306400_083063fe:
    r2 = *(uint8_t *)(uintptr_t)r1;
    r1 = r1 + 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 = r3 + 1;
    if (r2 != 0) {
        goto L8306400_083063fe;
    }
    return a0;
}
