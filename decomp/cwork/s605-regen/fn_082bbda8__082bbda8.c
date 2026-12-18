/*
 * fn_082bbda8 — S605 CM4 image, flash 0x082BBDA8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #1
 *   mov r1, r5
 *   mov r0, r8
 *   bl ext_082d16b4
 *   movs r3, #0xa
 *   b ext_082bbce6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bbce6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d16b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bbda8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r8 = 0;
    a1 = r5;
    a0 = r8;
    a2 = 1;
    a0 = ext_082d16b4(a0, a1, a2, a3);
    a3 = 0xa;
    return ext_082bbce6(a0, a1, a2, a3);
}
