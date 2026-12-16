/*
 * fn_08248068 — S705 CM4 image, flash 0x08248068, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bhi .L824807e_08248068
 *   ldr r3, [pc, #0x14]
 *   movs r2, #0x4c
 *   mla.w r0, r2, r0, r3
 *   ldrb r0, [r0, #0x12]
 *   subs r3, r0, #3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 * .L824807e_08248068:
 *   movs r0, #0
 *   bx lr
 *   .word 0x1423a970  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08248068(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r2;
    uint32_t r0;

    if (a0 > 2) {
        goto L824807e_08248068;
    }
    r3 = 0x1423a970;
    r2 = 0x4c;
    r0 = r2 * a0 + r3;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x12);
    r3 = r0 - 3;
    r0 = 0u - r3;
    r0 = r0 + r3 + (r3 == 0);
    return r0;
L824807e_08248068:
    return 0;
}
