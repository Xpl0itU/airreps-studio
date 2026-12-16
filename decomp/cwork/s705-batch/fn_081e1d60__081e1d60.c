/*
 * fn_081e1d60 — S705 CM4 image, flash 0x081e1d60, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   ldr r3, [r3]
 *   movw.w r2, #0xffe0
 *   str.w r2, [r3, #0xa8]
 *   str.w r2, [r3, #0x88]
 *   mov.w r2, #0x9800
 *   str.w r2, [r3, #0xa4]
 *   str.w r2, [r3, #0x84]
 *   bx lr
 *   .word 0x14206d94  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e1d60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d94;
    uint32_t r2 = 0xffe0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xa8) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x88) = r2;
    r2 = 0x9800;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xa4) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x84) = r2;
    return a0;
}
