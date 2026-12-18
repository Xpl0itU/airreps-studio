/*
 * fn_08347878 — S605 CM4 image, flash 0x08347878, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrb r2, [r3, #0xc]
 *   strb r2, [r3, #0xd]
 *   strb r0, [r3, #0xc]
 *   b.w ext_08347860
 *   .word 0x0402445c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08347860(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08347878(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x0402445c;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc);

    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xd) = (uint8_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc) = (uint8_t)a0;

    return ext_08347860(a0, a1, r2, r3);
}
