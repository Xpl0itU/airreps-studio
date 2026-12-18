/*
 * fn_082d1358 — S605 CM4 image, flash 0x082D1358, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1, #4]
 *   cmp r1, r3
 *   beq .L82d136e_082d1358
 *   ldr r2, [r3, #0x1c]
 *   cmp r2, r0
 *   bne .L82d136a_082d1358
 *   add.w r0, r3, #8
 *   bx lr
 *   ldr r3, [r3, #4]
 *   b .L82d135a_082d1358
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d1358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r2;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    if (a1 == r3) {
        goto L82d136e;
    }
L82d135a:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c);
    if (r2 != a0) {
        goto L82d136a;
    }
    a0 = r3 + 8;
    return a0;
L82d136a:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    goto L82d135a;
L82d136e:
    a0 = 0;
    return a0;
}
