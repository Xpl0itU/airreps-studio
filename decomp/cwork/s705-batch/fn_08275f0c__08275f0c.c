/*
 * fn_08275f0c — S705 CM4 image, flash 0x08275f0c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r0
 *   cbz r0, .L8275f24_08275f0c
 *   movs r0, #0
 *   .L8275f12_08275f0c:
 *   cbz r0, .L8275f16_08275f0c
 *   bx lr
 *   .L8275f16_08275f0c:
 *   ldrb.w r3, [r2, #0x37]
 *   adds r3, #1
 *   uxtb r0, r3
 *   strb.w r0, [r2, #0x37]
 *   b .L8275f12_08275f0c
 *   .L8275f24_08275f0c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08275f0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = a0;
    if (r0 == 0)
        return r0;
    r0 = 0;
L8275f12_08275f0c:
    if (r0 != 0)
        return r0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37);
    r3 += 1;
    r0 = r3 & 0xffu;
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37) = (uint8_t)r0;
    goto L8275f12_08275f0c;
}
