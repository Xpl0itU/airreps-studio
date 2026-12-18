/*
 * fn_082e51ac — S605 CM4 image, flash 0x082E51AC, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldr r3, [pc, #0x10]
 * vldr.w s15, [r3]
 * vcvt.s32.f32 s15, s15
 * vmov.w r3, s15
 * sxth r0, r3
 * bx lr
 * .word 0x14246198
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e51ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x082e51c0;
    uint32_t s15 = (uint32_t)(int32_t)*(float *)(uintptr_t)r3;
    r3 = s15;
    a0 = (uint32_t)(int16_t)(uint16_t)(r3 & 0xFFFFu);
    return a0;
}
