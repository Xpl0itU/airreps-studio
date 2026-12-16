/*
 * fn_082ce87c — S705 CM4 image, flash 0x082ce87c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   adds r2, r0, r3
 *   ldrb.w r2, [r2, #-0x8]
 *   cmp r2, #0xe
 *   bne .L82ce892_082ce87c
 *   ldrb r3, [r0, r3]
 *   subs r3, r3, r1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 * .L82ce892_082ce87c:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ce87c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    uint32_t r2 = a0 + r3;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 - 0x8);
    if (r2 != 0xe) {
        return 0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r3 = r3 - a1;
    return (r3 == 0) ? 1u : 0u;
}
