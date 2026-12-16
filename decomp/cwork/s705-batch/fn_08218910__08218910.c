/*
 * fn_08218910 — S705 CM4 image, flash 0x08218910, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   str r0, [sp]
 *   mov r4, r0
 *   ldr r3, [r5, #4]
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #2
 *   bl ext_08302348
 *   str r4, [r5, #4]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x14233500  @ pool +0x1c
 *   .word 0x0607ba48  @ pool +0x20
 *   .word 0x0833122c  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08218910(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x14233500;
    uint32_t stack0 = a0;
    uint32_t r4 = a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    uint32_t r1 = 0x0607ba48;
    uint32_t r0_next = 0x0833122c;
    (void)stack0;
    uint32_t r0 = ext_08302348(r0_next, r1, 2, r3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r4;
    return r0;
}
