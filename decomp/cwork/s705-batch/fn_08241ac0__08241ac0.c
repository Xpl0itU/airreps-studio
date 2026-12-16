/*
 * fn_08241ac0 — S705 CM4 image, flash 0x08241ac0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   ldr r0, [pc, #0x14]
 *   str r4, [sp]
 *   mov r3, r4
 *   mov r2, r4
 *   movs r1, #3
 *   ldr r0, [r0]
 *   bl ext_08301f68
 *   ldr r3, [pc, #8]
 *   strb r4, [r3]
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x1423a85c  @ pool +0x1c
 *   .word 0x1423a859  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301f68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241ac0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t sp0 = r4;
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x1423a85c;
    (void)sp0;
    r0 = ext_08301f68(r0, 3, 0, 0);
    *(uint8_t *)(uintptr_t)0x1423a859 = (uint8_t)r4;
    return r0;
}
