/*
 * fn_08216f34 — S705 CM4 image, flash 0x08216f34, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   mov r5, r0
 *   bl ext_08218690
 *   str r5, [sp]
 *   ldr r3, [r0]
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   movs r2, #2
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   str r5, [r4]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x0607a05a  @ pool +0x20
 *   .word 0x0833122c  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08218690(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08216f34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r0 = ext_08218690(a0, a1, a2, a3);
    uint32_t stack0 = r5;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r0;
    uint32_t r1 = 0x0607a05a;
    uint32_t r4 = r0;
    uint32_t r0_next = 0x0833122c;
    (void)stack0;
    r0 = ext_08302348(r0_next, r1, 2, r3);
    *(uint32_t *)(uintptr_t)r4 = r5;
    return r0;
}
