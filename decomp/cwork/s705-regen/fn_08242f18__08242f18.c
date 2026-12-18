/*
 * fn_08242f18 — S705 CM4 image, flash 0x08242F18, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   vmov.w s15, r0
 *   vcvt.f32.s32 s0, s15
 *   vldr.w s15, [pc, #8]
 *   vmul.f32 s0, s0, s15
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08242f18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    union {
        uint32_t u;
        float f;
    } bits;
    float s0;
    float s15;

    s0 = (float)(int32_t)a0;
    bits.u = *(uint32_t *)(uintptr_t)0x08242f2c;
    s15 = bits.f;
    s0 = s0 * s15;
    bits.f = s0;
    return bits.u;
}
