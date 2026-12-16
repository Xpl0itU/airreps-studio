/*
 * fn_081fb2cc — S705 CM4 image, flash 0x081fb2cc, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   mov r4, r3
 * .L81fb2d2_081fb2cc:
 *   sxtb r2, r3
 *   cmp r1, r2
 *   bgt .L81fb2da_081fb2cc
 *   pop {r4, pc}
 * .L81fb2da_081fb2cc:
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fb2d2_081fb2cc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb2cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4 = r3;

L81fb2d2_081fb2cc:
    {
        int32_t r2 = (int32_t)(int8_t)(r3 & 0xff);
        if ((int32_t)a1 > r2) {
            goto L81fb2da_081fb2cc;
        }
        return a0;
    }
L81fb2da_081fb2cc:
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 += 1;
    goto L81fb2d2_081fb2cc;
}
