/*
 * fn_08336f9c — S705 CM4 image, flash 0x08336f9c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r0, [pc, #0xc]
 *   ldr r1, [r0]
 *   orr.w r1, r1, #0xf00000
 *   str r1, [r0]
 *   bx lr
 *   .word 0xe000ed88  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08336f9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r0 = 0xe000ed88;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r0;
    r1 = r1 | 0xf00000;
    *(uint32_t *)(uintptr_t)r0 = r1;
    return r0;
}
