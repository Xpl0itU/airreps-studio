/*
 * fn_0835cf90 — S705 CM4 image, flash 0x0835cf90, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x14]
 *   movs r2, #1
 *   ldr.w r3, [r1, #0x2b8]
 *   lsl.w r0, r2, r0
 *   bic.w r3, r3, r0
 *   str.w r3, [r1, #0x2b8]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835cf90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0x04025b98 + 0x2b8);
    uint32_t r0 = 1u << a0;
    r3 &= ~r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)0x04025b98 + 0x2b8) = r3;
    return r0;
}
