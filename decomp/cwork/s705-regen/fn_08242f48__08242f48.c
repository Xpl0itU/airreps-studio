/*
 * fn_08242f48 — S705 CM4 image, flash 0x08242F48, 18 bytes.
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

uint32_t fn_08242f48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t s15 = 0;
    uint32_t s0 = 0;
    s15 = a0;
    s0 = (uint32_t)(float)(int32_t)s15;
    s15 = *(uint32_t *)(uintptr_t)0x08242f58;
    s0 = (uint32_t)((float)s0 * *(float *)(uintptr_t)0x08242f58);
    return s0;
}
