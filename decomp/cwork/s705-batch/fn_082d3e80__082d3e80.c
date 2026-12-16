/*
 * fn_082d3e80 — S705 CM4 image, flash 0x082d3e80, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r2, r0, r1
 *   uxth r3, r2
 *   lsls r2, r2, #0x10
 *   itt mi
 *   submi r0, r1, r0
 *   uxthmi r3, r0
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d3e80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - a1;
    uint32_t r3 = (uint16_t)r2;
    r2 = r2 << 0x10;
    if ((int32_t)r2 < 0) {
        a0 = a1 - a0;
        r3 = (uint16_t)a0;
    }
    return r3;
}
