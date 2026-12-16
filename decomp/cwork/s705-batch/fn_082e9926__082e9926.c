/*
 * fn_082e9926 — S705 CM4 image, flash 0x082e9926, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r4, r0
 *   movs r0, #0
 *   mov r3, r0
 * .L82e992e_082e9926:
 *   cmp r3, r2
 *   blt .L82e9934_082e9926
 *   pop {r4, r5, r6, pc}
 * .L82e9934_082e9926:
 *   ldrh.w r6, [r4, r3, lsl #1]
 *   ldrh.w r5, [r1, r3, lsl #1]
 *   adds r3, #1
 *   smlabb.w r0, r6, r5, r0
 *   b .L82e992e_082e9926
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e9926(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = 0;
    uint32_t r3 = r0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
L82e992e_082e9926:
    if ((int32_t)r3 >= (int32_t)a2) {
        return r0;
    }
L82e9934_082e9926:
    r6 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + (r3 << 1));
    r5 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 1));
    r3 = r3 + 1;
    r0 = r0 + (uint32_t)((int32_t)(int16_t)r6 * (int32_t)(int16_t)r5);
    goto L82e992e_082e9926;
}
