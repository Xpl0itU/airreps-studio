/*
 * fn_08263254 — S705 CM4 image, flash 0x08263254, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   adds r0, #0x48
 *   add.w r3, r3, r0, lsl #2
 *   ldr r0, [r3, #4]
 *   bx lr
 *   .word 0x14240070  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08263254(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14240070u;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = a0 + 0x48u;
    r3 = r3 + (r0 << 2);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    return r0;
}
