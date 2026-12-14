/*
 * fn_082d7c08 — S865 CM4 image, flash 0x082d7c08, 16 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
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

uint32_t fn_082d7c08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = a0 - a1;
    uint32_t r3 = r2 & 0xffffu; /* uxth r3, r2 */

    r2 = r2 << 0x10;
    if ((int32_t)r2 < 0) {
        r0 = a1 - a0;
        r3 = r0 & 0xffffu;
    }
    r0 = r3;
    return r0;
}
