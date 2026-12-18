/*
 * fn_082e3064 — S705 CM4 image, flash 0x082E3064, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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
 *   .word 0x142461b8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e3064(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t s15 = 0;
    s15 = a0;
    s15 = (uint32_t)(float)(int32_t)s15;
    *(uint32_t *)(uintptr_t)0x142461b8 = s15;
}

