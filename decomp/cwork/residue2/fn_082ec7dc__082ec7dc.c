/*
 * fn_082ec7dc — S865 CM4 image, flash 0x082ec7dc, 22 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 * .L82ec7e0_082ec7dc:
 *   cmp r3, r2
 *   blt .L82ec7e6_082ec7dc
 *   pop {r4, pc}
 * .L82ec7e6_082ec7dc:
 *   ldrsh.w r4, [r1, r3, lsl #1]
 *   strh.w r4, [r0, r3, lsl #1]
 *   adds r3, #1
 *   b .L82ec7e0_082ec7dc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ec7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;

L82ec7e0_082ec7dc:
    if ((int32_t)r3 < (int32_t)a2) {
        goto L82ec7e6_082ec7dc;
    }
    return a0;

L82ec7e6_082ec7dc:
    r4 = (uint32_t)(int32_t)*(int16_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 1));
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 1)) = (uint16_t)r4;
    r3 = r3 + 1;
    goto L82ec7e0_082ec7dc;
}
