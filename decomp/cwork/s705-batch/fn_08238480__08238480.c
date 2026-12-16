/*
 * fn_08238480 — S705 CM4 image, flash 0x08238480, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3]
 *   cbz r2, .L823848c_08238480
 *   movs r0, #0
 *   strb r0, [r3]
 *   bx lr
 * .L823848c_08238480:
 *   mov.w r0, #-1
 *   bx lr
 *   .word 0x14235c15  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08238480(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14235c15u;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == 0u)
        return 0xffffffffu;
    *(uint8_t *)(uintptr_t)r3 = 0u;
    return 0u;
}
