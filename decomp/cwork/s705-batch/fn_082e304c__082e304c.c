/*
 * fn_082e304c — S705 CM4 image, flash 0x082e304c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   vldr.w s15, [r3]
 *   vcvt.s32.f32 s15, s15
 *   vmov.w r3, s15
 *   sxth r0, r3
 *   bx lr
 *   .word 0x142461b8  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e304c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142461b8;
    float f = *(float *)(uintptr_t)r3;
    int32_t v = (int32_t)f;
    r3 = (uint32_t)v;
    return (uint32_t)(int32_t)(int16_t)r3;
}
