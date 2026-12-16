/*
 * fn_082ccfe8 — S705 CM4 image, flash 0x082ccfe8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082adbcc
 *   cbz r0, .L82cd000_082ccfe8
 *   ldr r3, [pc, #0x10]
 *   adds r4, #0xb2
 *   ldr.w r3, [r3, r4, lsl #2]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   .L82cd000_082ccfe8:
 *   pop {r4, pc}
 *   .word 0x14241f20  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082adbcc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ccfe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r3, r4;
    r4 = a0;
    r0 = ext_082adbcc(a0, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r3 = 0x14241f20;
    r4 = r4 + 0xb2;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (r4 << 2));
    if (r3 == 0) {
        r0 = 0;
    }
    return r0;
}
