/*
 * fn_081e1d10 — S705 CM4 image, flash 0x081e1d10, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   mvn.w r2, #0xff000000
 *   str.w r2, [r3, #0x98]
 *   movs r2, #0xb6
 *   str.w r2, [r3, #0x94]
 *   bx lr
 *   .word 0x14206d94  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e1d10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d94;
    uint32_t r2 = ~0xff000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x98) = r2;
    r2 = 0xb6;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x94) = r2;
    return a0;
}
