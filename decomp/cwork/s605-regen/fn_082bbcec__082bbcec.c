/*
 * fn_082bbcec — S605 CM4 image, flash 0x082BBCEC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r7]
 *   movs r2, #0
 *   strb.w r2, [r6, #0x33]
 *   ldrb r3, [r3, #5]
 *   str r3, [sp]
 *   mov r1, r5
 *   movs r3, #2
 *   mov r0, r8
 *   bl ext_082d15a0
 *   movs r3, #5
 *   b ext_082bbce6
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082bbce6(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082d15a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bbcec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t sp = 0;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r7 + 0);
    r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 0x33) = (uint8_t)r2;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0) = r3;
    r1 = r5;
    r3 = 2;
    r0 = r8;
    r0 = ext_082d15a0(r0, r1, r2, r3);
    r3 = 5;
    return ext_082bbce6(r0, r1, r2, r3);
}
