/*
 * fn_082bbe74 — S605 CM4 image, flash 0x082BBE74, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *    ldrb r3, [r6, #5]
 *    str r3, [sp]
 *    movs r2, #1
 *    movs r3, #0x2e
 *    mov r1, r5
 *    mov r0, r8
 *    bl ext_082d15a0
 *    movs r3, #0x13
 *    b ext_082bbce6
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082bbce6(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082d15a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bbe74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r8 = 0;
    uint32_t sp = 0;
    uint32_t r0 = 0;
    uint32_t r1 = 0;
    uint32_t r2 = 0;
    uint32_t r3 = 0;
    r3 = *(uint8_t *)((uint8_t *)r6 + 5);
    *(uint32_t *)((uint8_t *)&sp + 0) = r3;
    r2 = 1;
    r3 = 0x2e;
    r1 = r5;
    r0 = r8;
    r0 = ext_082d15a0(r0, r1, r2, r3);
    r3 = 0x13;
    return ext_082bbce6(r0, r1, r2, r3);
}
