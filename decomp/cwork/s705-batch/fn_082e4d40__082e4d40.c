/*
 * fn_082e4d40 — S705 CM4 image, flash 0x082e4d40, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 * .L82e4d44_082e4d40:
 *   cmp r3, r2
 *   blt .L82e4d4a_082e4d40
 *   pop {r4, pc}
 * .L82e4d4a_082e4d40:
 *   ldrsh.w r4, [r1, r3, lsl #1]
 *   strh.w r4, [r0, r3, lsl #1]
 *   adds r3, #1
 *   b .L82e4d44_082e4d40
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e4d40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
L82e4d44_082e4d40:
    if ((int32_t)r3 < (int32_t)a2) {
        int32_t r4 = *(int16_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 1));
        *(uint16_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 1)) = (uint16_t)r4;
        r3 += 1;
        goto L82e4d44_082e4d40;
    }
    return a0;
}
