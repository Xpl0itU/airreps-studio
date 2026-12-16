/*
 * fn_082ccd28 — S705 CM4 image, flash 0x082ccd28, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #7
 *   bhi .L82ccd3e_082ccd28
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r2, [r3, r0, lsl #3]
 *   cmp r2, #1
 *   bne .L82ccd3e_082ccd28
 *   add.w r0, r3, r0, lsl #3
 *   ldr r0, [r0, #4]
 *   bx lr
 *   .L82ccd3e_082ccd28:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14242aa8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ccd28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r2, r3;
    if (a0 > 7) {
        return 0;
    }
    r3 = 0x14242aa8;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 3));
    if (r2 != 1) {
        return 0;
    }
    r0 = r3 + (a0 << 3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    return r0;
}
