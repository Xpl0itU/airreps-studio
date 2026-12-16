/*
 * fn_082d9e6c — S705 CM4 image, flash 0x082d9e6c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   movs r3, #0
 *   str r3, [r2]
 *   ldr r2, [pc, #0xc]
 *   str r3, [r2]
 *   ldr r2, [pc, #0xc]
 *   str r3, [r2]
 *   bx lr
 *   .word 0x14245b14  @ pool +0x10
 *   .word 0x14245b10  @ pool +0x14
 *   .word 0x14245b0c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d9e6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14245b14;
    uint32_t r3 = 0;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r2 = 0x14245b10;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r2 = 0x14245b0c;
    *(uint32_t *)(uintptr_t)r2 = r3;
    return a0;
}
