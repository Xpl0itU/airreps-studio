/*
 * fn_08283ee0 — S705 CM4 image, flash 0x08283ee0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r1, .L8283ef4_08283ee0
 *   cbz r0, .L8283ef4_08283ee0
 *   ldrb r2, [r1, #0x1c]
 *   cmp r2, #2
 *   mov.w r2, #0
 *   strb r2, [r1, #0x1c]
 *   bne .L8283ef4_08283ee0
 *   b.w ext_08283e5c
 * .L8283ef4_08283ee0:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283e5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283ee0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    if (a1 == 0)
        goto L8283ef4_08283ee0;
    if (a0 == 0)
        goto L8283ef4_08283ee0;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0x1c);
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0x1c) = 0;
    if (r2 != 2)
        goto L8283ef4_08283ee0;
    return ext_08283e5c(a0, a1, 0, a3);
L8283ef4_08283ee0:
    return a0;
}
