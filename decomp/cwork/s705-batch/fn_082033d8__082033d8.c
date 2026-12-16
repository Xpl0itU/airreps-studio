/*
 * fn_082033d8 — S705 CM4 image, flash 0x082033d8, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #4
 *   bne .L82033ec_082033d8
 *   ldrb r3, [r1]
 *   cmp r3, #2
 *   bne .L82033ec_082033d8
 *   ldr r3, [r1, #4]
 *   cbnz r3, .L82033ec_082033d8
 *   movs r0, #3
 *   b.w ext_082030bc
 * .L82033ec_082033d8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082030bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082033d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 != 4)
        goto L82033ec_082033d8;
    r3 = *(uint8_t *)(uintptr_t)a1;
    if (r3 != 2)
        goto L82033ec_082033d8;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    if (r3 != 0)
        goto L82033ec_082033d8;
    return ext_082030bc(3, a1, a2, 0);
L82033ec_082033d8:
    return a0;
}
