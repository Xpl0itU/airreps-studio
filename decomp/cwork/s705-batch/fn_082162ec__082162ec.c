/*
 * fn_082162ec — S705 CM4 image, flash 0x082162ec, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   movs r4, #0
 * .L82162f2_082162ec:
 *   cmp r4, #8
 *   bne .L82162f8_082162ec
 *   pop {r3, r4, r5, pc}
 * .L82162f8_082162ec:
 *   movs r0, #0
 *   bl ext_08221fb0
 *   str.w r0, [r5, r4, lsl #3]
 *   adds r4, #1
 *   b .L82162f2_082162ec
 *   .word 0x1423348c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221fb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082162ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x1423348c;
    uint32_t r4 = 0;
    uint32_t r0 = a0;
    while (1) {
        if (r4 == 8) {
            return r0;
        }
        r0 = ext_08221fb0(0, a1, a2, a3);
        *(uint32_t *)((uint8_t *)(uintptr_t)r5 + (r4 << 3)) = r0;
        r4 += 1;
    }
}
