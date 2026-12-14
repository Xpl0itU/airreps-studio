/*
 * fn_082ec3ac — S865 CM4 image, flash 0x082ec3ac, 10 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mvn.w r3, #0x80000000
 *   sdiv.w r0, r3, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ec3ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = ~0x80000000u;

    return (uint32_t)((int32_t)r3 / (int32_t)a0);
}
