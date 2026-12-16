/*
 * fn_081d03fc — S705 CM4 image, flash 0x081d03fc, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3, #4]
 *   orr.w r2, r2, #1
 *   str r2, [r3, #4]
 *   ldr r2, [r3, #4]
 *   ldr r3, [pc, #8]
 *   movs r0, #0
 *   str r2, [r3]
 *   bx lr
 *   .word 0xe000ed90  @ pool +0x14
 *   .word 0x040245d8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d03fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xe000ed90u;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 = r2 | 1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = 0x040245d8u;
    uint32_t r0 = 0;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return r0;
}
