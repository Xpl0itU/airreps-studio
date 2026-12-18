/*
 * fn_082d09dc — S605 CM4 image, flash 0x082D09DC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldrh r3, [r0]
 * adds r2, r0, r3
 * ldrb.w r2, [r2, #-0x8]
 * cmp r2, #0xe
 * bne .L82d09f2_082d09dc
 * ldrb r3, [r0, r3]
 * subs r3, r3, r1
 * rsbs r0, r3, #0
 * adcs r0, r3
 * bx lr
 * .L82d09f2_082d09dc:
 * movs r0, #0
 * bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d09dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r2;
    uint32_t r3;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0);
    r2 = a0 + r3;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 - 8);
    if (r2 != 0xe) {
        return 0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r3 = r3 - a1;
    r0 = (uint32_t)(0u - r3) + r3 + (uint32_t)(r3 == 0u);
    return r0;
}
