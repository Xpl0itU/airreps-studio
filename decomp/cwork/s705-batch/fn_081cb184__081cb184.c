/*
 * fn_081cb184 — S705 CM4 image, flash 0x081cb184, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r0
 *   .L81cb186_081cb184:
 *   ldrb.w r2, [r3], #1
 *   cmp r2, #0
 *   bne .L81cb186_081cb184
 *   subs r0, r3, r0
 *   subs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cb184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0, r2;
    for (;;) {
        r2 = *(uint8_t *)(uintptr_t)r3; r3 += 1;
        if (r2 == 0)
            break;
    }
    return r3 - a0 - 1;
}
