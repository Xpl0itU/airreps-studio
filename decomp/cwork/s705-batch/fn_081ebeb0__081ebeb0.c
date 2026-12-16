/*
 * fn_081ebeb0 — S705 CM4 image, flash 0x081ebeb0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 * .L81ebeb2_081ebeb0:
 *   ldr r3, [r3]
 *   cbnz r3, .L81ebeba_081ebeb0
 *   mov r0, r3
 *   bx lr
 * .L81ebeba_081ebeb0:
 *   ldrb r2, [r3, #4]
 *   cmp r2, r0
 *   bne .L81ebeb2_081ebeb0
 *   adds r0, r3, #4
 *   bx lr
 *   .word 0x142311a4  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ebeb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142311a4;
    for (;;) {
        r3 = *(uint32_t *)(uintptr_t)r3;
        if (r3 == 0) {
            return 0;
        }
        uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
        if (r2 == a0) {
            return r3 + 4;
        }
    }
}
