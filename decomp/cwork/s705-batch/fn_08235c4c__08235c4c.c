/*
 * fn_08235c4c — S705 CM4 image, flash 0x08235c4c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   bic.w r2, r2, #1
 *   strd.w r3, r3, [r0, #0xc]
 *   str r1, [r0, #4]
 *   str r2, [r0, #8]
 *   strh r3, [r0, #0x18]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = a2 & ~1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint16_t)r3;
    return a0;
}
