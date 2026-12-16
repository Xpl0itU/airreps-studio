/*
 * fn_082c82b0 — S705 CM4 image, flash 0x082c82b0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   movs r2, #0
 *   .L82c82b4_082c82b0:
 *   cmp r2, #0x11
 *   bne .L82c82bc_082c82b0
 *   movs r0, #0
 *   bx lr
 *   .L82c82bc_082c82b0:
 *   ldrb.w r1, [r3, r2, lsl #3]
 *   cmp r1, r0
 *   bne .L82c82ca_082c82b0
 *   add.w r0, r3, r2, lsl #3
 *   bx lr
 *   .L82c82ca_082c82b0:
 *   adds r2, #1
 *   b .L82c82b4_082c82b0
 *   .word 0x08328460  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c82b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = 0;
    uint32_t r3 = 0x08328460u;
    uint32_t r1;
L82c82b4_082c82b0:
    if (r2 == 0x11) {
        return 0;
    }
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + (r2 << 3));
    if (r1 == r0) {
        return r3 + (r2 << 3);
    }
    r2 = r2 + 1;
    goto L82c82b4_082c82b0;
}
