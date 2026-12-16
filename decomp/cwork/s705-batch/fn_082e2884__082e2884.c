/*
 * fn_082e2884 — S705 CM4 image, flash 0x082e2884, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r2, [r0, #8]
 *   ldrh r3, [r0, #6]
 *   cmp r2, #0x87
 *   bne .L82e289a_082e2884
 *   sub.w r0, r3, #8
 *   cmp r0, #1
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 * .L82e289a_082e2884:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2884(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 6);
    if (r2 != 0x87) {
        return 0;
    }
    uint32_t r0 = r3 - 8;
    if (r0 > 1) {
        return 0;
    }
    return 1;
}
