/*
 * fn_081f7bec — S605 CM4 image, flash 0x081F7BEC, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   mov r1, r0
 *   ldr r0, [r3]
 *   cbz r0, .L81f7bfa_081f7bec
 *   adds r0, #0xc8
 *   b.w ext_081ecfce
 *   movs r0, #1
 *   bx lr
 *   .word 0x14231650
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_081ecfce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f7bec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    r0 = a0;
    r1 = r0;
    r2 = a2;
    r3 = 0x081f7c00;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    if (r0 == 0) goto L81f7bfa_081f7bec;
    r0 = r0 + 0xc8;
    return ext_081ecfce(r0, r1, r2, r3);
L81f7bfa_081f7bec:
    r0 = 1;
    return r0;
}
