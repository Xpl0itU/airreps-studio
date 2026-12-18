/*
 * fn_082d1678 — S605 CM4 image, flash 0x082D1678, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1, #4]
 *   .L82d167a_082d1678:
 *   cmp r1, r3
 *   beq .L82d168e_082d1678
 *   ldr r2, [r3, #8]
 *   cmp r2, r0
 *   bne .L82d168a_082d1678
 *   add.w r0, r3, #8
 *   bx lr
 *   .L82d168a_082d1678:
 *   ldr r3, [r3, #4]
 *   b .L82d167a_082d1678
 *   .L82d168e_082d1678:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d1678(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);

L82d167a_082d1678:
    if (a1 == a3)
        goto L82d168e_082d1678;
    a2 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 8);
    if (a2 != a0)
        goto L82d168a_082d1678;
    a0 = a3 + 8;
    return a0;

L82d168a_082d1678:
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 4);
    goto L82d167a_082d1678;

L82d168e_082d1678:
    a0 = 0;
    return a0;
}
