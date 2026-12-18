/*
 * fn_082bbdc6 — S605 CM4 image, flash 0x082BBDC6, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strb.w r3, [r6, #0xce]
 *   movs r3, #2
 *   strb.w r3, [r6, #0xd0]
 *   movs r2, #3
 *   mov r1, r5
 *   mov r0, r8
 *   bl ext_082d16b4
 *   movs r3, #0xe
 *   b ext_082bbce6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bbce6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d16b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bbdc6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r8 = 0;

    a3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 0xce) = a3;
    a3 = 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 0xd0) = a3;
    a2 = 3;
    a1 = r5;
    a0 = r8;
    a0 = ext_082d16b4(a0, a1, a2, a3);
    a3 = 0xe;
    return ext_082bbce6(a0, a1, a2, a3);
}
