/*
 * fn_08253990 — S705 CM4 image, flash 0x08253990, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldr r2, [pc, #0x1c]
 * movs r3, #0xb
 * movs r1, #0
 * .L8253996_08253990:
 * subs r3, #1
 * ands.w r3, r3, #0xff
 * add.w r2, r2, #0x1c
 * bne .L82539a8_08253990
 * ldr r2, [pc, #0x10]
 * strb r3, [r2]
 * bx lr
 * .L82539a8_08253990:
 * strh.w r1, [r2, #-0x18]
 * b .L8253996_08253990
 * .word 0x1423aba0  @ pool +0x20
 * .word 0x1423acb8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08253990(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1423aba0;
    uint32_t r3 = 0xb;
    uint32_t r1 = 0;
L8253996_08253990:
    r3 = r3 - 1;
    r3 = r3 & 0xff;
    r2 = r2 + 0x1c;
    if (r3 != 0) {
        *(uint16_t *)((uint8_t *)(uintptr_t)r2 - 0x18) = (uint16_t)r1;
        goto L8253996_08253990;
    }
    r2 = 0x1423acb8;
    *(uint8_t *)(uintptr_t)r2 = (uint8_t)r3;
    return a0;
}
