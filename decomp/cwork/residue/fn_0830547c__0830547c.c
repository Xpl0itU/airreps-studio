/*
 * fn_0830547c — S865 CM4 image, flash 0x0830547c, 8 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   it lt
 *   rsblt r0, r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0830547c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)a0 < 0) {
        a0 = 0u - a0;
    }
    return a0;
}
