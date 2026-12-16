/*
 * fn_08243054 — S705 CM4 image, flash 0x08243054, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r3, #1
 *   mov r4, r1
 *   add r2, sp, #4
 *   movs r1, #0xf
 *   bl ext_08242efc
 *   ldrb.w r3, [sp, #4]
 *   strb r3, [r4]
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242efc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08243054(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t stack[8];
    uint32_t r4 = a1;
    stack[0] = (uint8_t)a0;
    stack[4] = (uint8_t)a1;
    uint32_t r3 = 1;
    uint32_t r2 = (uint32_t)(uintptr_t)&stack[4];
    uint32_t r1 = 0xf;
    uint32_t r0 = ext_08242efc(a0, r1, r2, r3);
    r3 = stack[4];
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    return r0;
}
