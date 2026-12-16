/*
 * fn_08228f14 — S705 CM4 image, flash 0x08228f14, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3, #8]
 *   cbz r2, .L8228f22_08228f14
 *   movs r0, #0
 *   strb r0, [r3]
 *   strb r0, [r3, #8]
 *   bx lr
 *   .L8228f22_08228f14:
 *   mov.w r0, #-1
 *   bx lr
 *   .word 0x14235664  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08228f14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t base = 0x14235664u;
    uint8_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)base + 8);
    if (r2 == 0)
        return 0xffffffffu;
    *(uint8_t *)(uintptr_t)base = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)base + 8) = 0;
    return 0;
}
