/*
 * fn_08277480 — S865 CM4 image, flash 0x08277480, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   and.w r0, r0, #0x7c
 *   strb.w r0, [r3, #0x1c2]
 *   bx lr
 *   .word 0x14241518  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08277480(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    /* ldr r3, [pc, #8] loads the literal-pool word at +0xc */
    uint32_t r3 = 0x14241518u;

    a0 = a0 & 0x7cu;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1c2) = (uint8_t)a0;
    return a0;
}
