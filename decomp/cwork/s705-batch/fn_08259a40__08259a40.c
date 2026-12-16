/*
 * fn_08259a40 — S705 CM4 image, flash 0x08259a40, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   cmp r3, r0
 *   bne .L8259a50_08259a40
 *   ldr r3, [pc, #0x14]
 *   .L8259a4a_08259a40:
 *   movs r2, #0
 *   strb r2, [r3]
 *   .L8259a4e_08259a40:
 *   bx lr
 *   .L8259a50_08259a40:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   cmp r3, r0
 *   bne .L8259a4e_08259a40
 *   ldr r3, [pc, #0xc]
 *   b .L8259a4a_08259a40
 *   .word 0x1423ae28  @ pool +0x1c
 *   .word 0x1423ae2c  @ pool +0x20
 *   .word 0x1423ae30  @ pool +0x24
 *   .word 0x1423ae2d  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08259a40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (*(uint32_t *)(uintptr_t)0x1423ae28 == a0) {
        *(uint8_t *)(uintptr_t)0x1423ae2c = 0;
    } else if (*(uint32_t *)(uintptr_t)0x1423ae30 == a0) {
        *(uint8_t *)(uintptr_t)0x1423ae2d = 0;
    }
    return a0;
}
