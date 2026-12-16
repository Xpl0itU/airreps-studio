/*
 * fn_0820dfb4 — S705 CM4 image, flash 0x0820dfb4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r2, #4
 *   ldr r0, [pc, #4]
 *   b.w ext_0820e48a
 *   .word 0x1423308c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e48a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820dfb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3 = a3;
    r1 = a0;
    r2 = 4;
    r0 = 0x1423308c;
    return ext_0820e48a(r0, r1, r2, r3);
}
