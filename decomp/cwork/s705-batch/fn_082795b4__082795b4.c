/*
 * fn_082795b4 — S705 CM4 image, flash 0x082795b4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   ldrh.w r4, [r0, #0x40]
 *   ands.w r3, r4, #4
 *   beq .L82795cc_082795b4
 *   bic.w r4, r4, #4
 *   strh.w r4, [r0, #0x40]
 *   pop {r4, r5}
 *   bx lr
 *   .L82795cc_082795b4:
 *   pop {r4, r5}
 *   b.w ext_0827952c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827952c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082795b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x40);
    uint32_t r3 = r4 & 4;
    if (r3 == 0) {
        goto L82795cc_082795b4;
    }
    r4 &= ~4;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x40) = (uint16_t)r4;
    return a0;
L82795cc_082795b4:
    return ext_0827952c(a0, a1, a2, r3);
}
