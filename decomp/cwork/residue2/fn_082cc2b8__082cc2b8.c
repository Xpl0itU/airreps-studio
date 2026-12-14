/*
 * fn_082cc2b8 — S865 CM4 image, flash 0x082cc2b8, 14 bytes.
 * Module: bt/dm2l/lm [bt/dm2l/lm]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L82cc2c4_082cc2b8
 *   ldrb r3, [r3]
 *   cmp r3, r2
 *   it eq
 *   strbeq r1, [r0, #4]
 * .L82cc2c4_082cc2b8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cc2b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);

    if (r3 == 0) {
        goto L82cc2c4_082cc2b8;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0);
    if (r3 == a2) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)a1;
    }

L82cc2c4_082cc2b8:
    return a0;
}
