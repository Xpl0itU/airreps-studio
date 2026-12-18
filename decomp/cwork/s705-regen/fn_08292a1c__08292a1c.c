/*
 * fn_08292a1c — S705 CM4 image, flash 0x08292A1C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0x142414f4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08292a1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = *(uint32_t *)(uintptr_t)0x08292a28;
    a0 = *(uint32_t *)(uintptr_t)0x142414f4;
    a3 = a0 - 1u;
    a0 = 0u - a3;
    uint32_t c = (a3 == 0u) ? 1u : 0u;
    a0 = a0 + a3 + c;
    return a0;
}
