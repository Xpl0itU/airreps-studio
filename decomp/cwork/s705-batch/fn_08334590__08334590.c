/*
 * fn_08334590 — S705 CM4 image, flash 0x08334590, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   ldr r3, [r2]
 *   adds r3, #1
 *   str r3, [r2]
 *   bx lr
 *   .word 0x1420b5e4  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08334590(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;
    r2 = 0x1420b5e4;
    r3 = *(uint32_t *)(uintptr_t)r2;
    r3 += 1;
    *(uint32_t *)(uintptr_t)r2 = r3;
    return a0;
}
