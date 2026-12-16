/*
 * fn_08253f44 — S705 CM4 image, flash 0x08253f44, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r3, [r3]
 *   cmp r3, #1
 *   itttt eq
 *   ldreq r2, [pc, #0x10]
 *   ldreq r2, [r2, #0x44]
 *   ldrbeq r2, [r2]
 *   strbeq r2, [r0]
 *   ite eq
 *   moveq r0, r3
 *   movne r0, #0
 *   bx lr
 *   .word 0x1423ad04  @ pool +0x18
 *   .word 0x1423acbc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08253f44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x1423ad04;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == 1) {
        r2 = 0x1423acbc;
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x44);
        r2 = *(uint8_t *)(uintptr_t)r2;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r2;
        r0 = r3;
    } else {
        r0 = 0;
    }
    return r0;
}
