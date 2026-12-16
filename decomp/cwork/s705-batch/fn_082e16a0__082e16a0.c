/*
 * fn_082e16a0 — S705 CM4 image, flash 0x082e16a0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0
 *   strb.w r2, [r3, #0x705]
 *   strb.w r2, [r3, #0x68d]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e16a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;

    r3 = 0xb0010000u;
    r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x705) = r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x68d) = r2;
    return a0;
}
