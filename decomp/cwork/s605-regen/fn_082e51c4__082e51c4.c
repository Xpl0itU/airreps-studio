/*
 * fn_082e51c4 — S605 CM4 image, flash 0x082E51C4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   vmov.w s15, r0
 *   ldr r3, [pc, #8]
 *   vcvt.f32.s32 s15, s15
 *   vstr.w s15, [r3]
 *   bx lr
 *   .word 0x14246198
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e51c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    float s15 = (float)a0;
    *(float *)(uintptr_t)0x14246198 = s15;
    return a0;
}
