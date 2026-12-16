/*
 * fn_081e1cdc — S705 CM4 image, flash 0x081e1cdc, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [pc, #0x18]
 *   ldr r3, [r3]
 *   str.w r2, [r3, #0x100]
 *   movs r2, #0
 *   str.w r2, [r3, #0x104]
 *   str.w r2, [r3, #0x108]
 *   bx lr
 *   .word 0x14206d90  @ pool +0x18
 *   .word 0x30557c33  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e1cdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d90;
    uint32_t r2 = 0x30557c33;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x100) = r2;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x104) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x108) = r2;
    return a0;
}
