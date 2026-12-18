/*
 * fn_08255938 — S605 CM4 image, flash 0x08255938, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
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
 *   .word 0x1423acd0
 *   .word 0x1423ac88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08255938(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)0x1423acd0;
    if (r3 == 1) {
        uint32_t r2 = *(uint32_t *)(uintptr_t)0x1423ac88;
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x44);
        r2 = *(uint8_t *)(uintptr_t)r2;
        *(uint8_t *)(uintptr_t)a0 = (uint8_t)r2;
        return r3;
    } else {
        return 0;
    }
}
