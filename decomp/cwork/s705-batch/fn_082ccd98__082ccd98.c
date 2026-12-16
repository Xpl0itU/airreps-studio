/*
 * fn_082ccd98 — S705 CM4 image, flash 0x082ccd98, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #7
 *   bhi .L82ccda4_082ccd98
 *   ldr r3, [pc, #0x10]
 *   ldrb.w r0, [r3, r0, lsl #3]
 *   bx lr
 *   .L82ccda4_082ccd98:
 *   subs r0, #0x1a
 *   cmp r0, #3
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .word 0x14242aa8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ccd98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r3;
    if (a0 > 7) {
        goto L82ccda4_082ccd98;
    }
    r3 = 0x14242aa8;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 3));
    return r0;
L82ccda4_082ccd98:
    r0 = a0 - 0x1a;
    if (r0 <= 3) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
