/*
 * fn_082bbe4a — S605 CM4 image, flash 0x082BBE4A, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r6, #5]
 *   str r3, [sp]
 *   movs r2, #0
 *   movs r3, #7
 *   mov r1, r5
 *   mov r0, r8
 *   bl ext_082d15a0
 *   movs r3, #0x11
 *   b ext_082bbce6
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082bbce6(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082d15a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bbe4a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r8 = 0;
    uint32_t sp = 0;
    uint32_t r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 5);
    *(uint32_t *)(uintptr_t)sp = r3;
    a2 = 0;
    a3 = 7;
    a1 = r5;
    a0 = r8;
    ext_082d15a0(a0, a1, a2, a3);
    a3 = 0x11;
    return ext_082bbce6(a0, a1, a2, a3);
}
