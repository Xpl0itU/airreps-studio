/*
 * fn_081f6d04 — S705 CM4 image, flash 0x081F6D04, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   mov r1, r0
 *   ldr r0, [r3]
 *   adds r0, #0xa0
 *   b.w ext_081ecf6c
 *   .word 0x142316c8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecf6c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6d04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142316c8u;
    uint32_t r1 = a0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142316c8;
    r0 += 0xa0u;
    return ext_081ecf6c(r0, r1, a2, r3);
}
