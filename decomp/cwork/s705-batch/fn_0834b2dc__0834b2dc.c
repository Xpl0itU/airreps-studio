/*
 * fn_0834b2dc — S705 CM4 image, flash 0x0834b2dc, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   ldr r3, [r3]
 *   cmp r3, r0
 *   beq .L834b2f8_0834b2dc
 *   ldr r2, [pc, #0x18]
 *   ldr r1, [pc, #0x1c]
 *   movw.w r3, #0x1047
 *   str r0, [r2, r3]
 *   mov r3, r0
 *   movs r2, #1
 *   movs r0, #2
 *   b.w ext_0835e6f0
 *   .L834b2f8_0834b2dc:
 *   bx lr
 *   .word 0x04026bdf  @ pool +0x20
 *   .word 0x04025b98  @ pool +0x24
 *   .word 0x0605703c  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e6f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834b2dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x04026bdf;
    if (r3 == a0)
        return a0;
    uint32_t r1 = 0x0605703c;
    r3 = 0x1047;
    *(uint32_t *)((uintptr_t)0x04025b98 + r3) = a0;
    r3 = a0;
    uint32_t r2 = 1;
    uint32_t r0 = 2;
    return ext_0835e6f0(r0, r1, r2, r3);
}
