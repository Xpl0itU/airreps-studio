/*
 * fn_081d9c68 — S705 CM4 image, flash 0x081d9c68, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3, #0x58]
 *   adds r0, #4
 *   bic.w r0, r0, #3
 *   bx lr
 *   .word 0x0424a28c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d9c68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r3;
    r3 = 0x0424a28c;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x58);
    r0 = r0 + 4;
    r0 = r0 & ~(uint32_t)3;
    return r0;
}
