/*
 * fn_081f7784 — S705 CM4 image, flash 0x081f7784, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   push {r3, lr}
 *   bne .L81f779c_081f7784
 *   cmp r1, #0x40
 *   bne .L81f779c_081f7784
 *   movs r0, #8
 *   bl ext_081fa654
 *   ldr r3, [pc, #8]
 *   movs r2, #0
 *   strb r2, [r3]
 *   strb r2, [r3, #1]
 * .L81f779c_081f7784:
 *   pop {r3, pc}
 *   .word 0x142316dc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa654(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7784(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 1 && a1 == 0x40) {
        uint32_t r0 = ext_081fa654(8, a1, a2, a3);
        uint32_t r3 = 0x142316dc;
        *(uint8_t *)(uintptr_t)r3 = 0;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = 0;
        return r0;
    }
    return a0;
}
