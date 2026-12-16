/*
 * fn_08221a24 — S705 CM4 image, flash 0x08221a24, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r0, [r3, #0x1c]
 *   adds r2, r3, #6
 *   cmp r0, #0x20
 *   ite eq
 *   moveq r0, r2
 *   movne r0, r3
 *   bx lr
 *   .word 0x14234bd2  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08221a24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14234bd2;
    uint32_t r0 = *(uint8_t *)(uintptr_t)(r3 + 0x1c);
    uint32_t r2 = r3 + 6;
    if (r0 == 0x20) {
        r0 = r2;
    } else {
        r0 = r3;
    }
    return r0;
}
