/*
 * fn_082486fe — S705 CM4 image, flash 0x082486FE, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   strd.w r0, r0, [sp, #8]
 *   strd.w r0, r0, [sp]
 *   movs r3, #8
 *   movs r2, #1
 *   movs r1, #4
 *   bl ext_0824071c
 *   b ext_0824852e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824071c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824852e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082486fe(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack[4];

    a0 = 0;
    stack[2] = a0;
    stack[3] = a0;
    stack[0] = a0;
    stack[1] = a0;
    a3 = 8;
    a2 = 1;
    a1 = 4;
    a0 = ext_0824071c(a0, a1, a2, a3);
    return ext_0824852e(a0, a1, a2, a3);
}
