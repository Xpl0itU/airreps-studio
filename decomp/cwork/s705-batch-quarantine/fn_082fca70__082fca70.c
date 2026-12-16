/*
 * fn_082fca70 — S705 CM4 image, flash 0x082fca70, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   vsqrt.f32 s0, s0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082fca70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    union {
        uint32_t u;
        float f;
    } s0;
    s0.u = a0;
    s0.f = __builtin_sqrtf(s0.f);
    return s0.u;
}
