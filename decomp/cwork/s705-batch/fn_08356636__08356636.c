/*
 * fn_08356636 — S705 CM4 image, flash 0x08356636, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r1, r2, r3}
 *   push {r0, r1, lr}
 *   add r3, sp, #0xc
 *   mov r1, r0
 *   ldr.w r2, [r3], #4
 *   str r3, [sp, #4]
 *   movs r0, #2
 *   bl ext_0835650c
 *   add sp, #8
 *   ldr.w lr, [sp], #4
 *   add sp, #0xc
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835650c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356636(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack[6];
    stack[0] = a0;
    stack[1] = a1;
    stack[2] = 0;
    stack[3] = a1;
    stack[4] = a2;
    stack[5] = a3;
    a3 = (uint32_t)(uintptr_t)&stack[3];
    a1 = a0;
    a2 = stack[3];
    a3 = a3 + 4;
    stack[1] = a3;
    a0 = 2;
    (void)ext_0835650c(a0, a1, a2, a3);
    return a0;
}
