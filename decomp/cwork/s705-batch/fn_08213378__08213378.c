/*
 * fn_08213378 — S705 CM4 image, flash 0x08213378, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   movs r2, #0
 * .L821337e_08213378:
 *   uxtb r3, r2
 *   add.w r3, r3, r3, lsl #2
 *   add r3, r4
 *   adds r2, #1
 *   ldr.w r1, [r3, #1]
 *   cmp r0, r1
 *   bne .L821337e_08213378
 *   ldrb r0, [r3]
 *   pop {r4, pc}
 *   .word 0x08309050  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08213378(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x08309050;
    uint32_t r2 = 0;
    uint32_t r3;
    uint32_t r1;
    (void)a1;
    (void)a2;
    (void)a3;
    while (1) {
        r3 = r2 & 0xff;
        r3 = r3 + (r3 << 2);
        r3 += r4;
        r2 += 1;
        r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 1);
        if (a0 == r1) {
            break;
        }
    }
    return *(uint8_t *)(uintptr_t)r3;
}
