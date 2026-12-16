/*
 * fn_08253d34 — S705 CM4 image, flash 0x08253d34, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r0, [r3]
 *   cbz r0, .L8253d44_08253d34
 *   ldr r3, [pc, #0x10]
 *   subs r0, #1
 *   movs r2, #0x1c
 *   mla.w r0, r2, r0, r3
 *   .L8253d44_08253d34:
 *   bx lr
 *   .word 0x1423acb8  @ pool +0x14
 *   .word 0x1423aba0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08253d34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x1423acb8;
    r0 = *(uint8_t *)(uintptr_t)r3;
    if (r0 == 0) {
        return r0;
    }
    r3 = 0x1423aba0;
    r0 = 0x1c * (r0 - 1) + r3;
    return r0;
}
