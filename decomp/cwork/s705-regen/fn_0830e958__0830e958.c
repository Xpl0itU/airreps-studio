/*
 * fn_0830e958 — S705 CM4 image, flash 0x0830E958, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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
 *   b ext_0830eb78
 *   .word 0x00009600
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_0830eb78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0830e958(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r5 = 0;

    r0 = r0;
    r0 = r0 << 4;
    r2 = r0 << 12;
    r5 = r1;
    r0 = r0 >> 24;
    r0 = r0;
    r0 = (uint32_t)((int32_t)r0 >> 11);
    r0 = r0;
    r5 = 0x80;
    r0 = r0;
    r3 = *(uint32_t *)(uintptr_t)0x0830e970;
    r0 = r0;
    return ext_0830eb78(r0, r1, r2, r3);
}
