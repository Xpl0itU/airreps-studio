/*
 * fn_08312868 — S605 CM4 image, flash 0x08312868, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, r0
 *   lsls r0, r0, #4
 *   lsls r2, r0, #0xc
 *   movs r5, r1
 *   lsrs r0, r0, #0x18
 *   movs r0, r0
 *   asrs r0, r0, #0xb
 *   movs r0, r0
 *   movs r5, #0x80
 *   movs r0, r0
 *   ldr r3, [pc, #0]
 *   movs r0, r0
 *   b ext_08312a88
 *   .word 0x00009600
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08312a88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08312868(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;

    a0 = a0;
    a0 = a0 << 4;
    a2 = a0 << 12;
    r5 = a1;
    a0 = a0 >> 24;
    a0 = a0;
    a0 = (uint32_t)((int32_t)a0 >> 11);
    a0 = a0;
    r5 = 0x80;
    a0 = a0;
    a3 = 0x00009600;
    a0 = a0;
    return ext_08312a88(a0, a1, a2, a3);
}
