/*
 * fn_08276c88 — S605 CM4 image, flash 0x08276C88, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [sp, #0xc]
 *   ldrh r3, [r3, #0x16]
 *   strh r3, [r4]
 *   movs r3, #1
 *   strb r3, [r4, #2]
 *   b ext_08276bba
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08276bba(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08276c88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t sp_0c = 0;
    uint32_t r3 = sp_0c;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x16);
    *(uint16_t *)((uint8_t *)(uintptr_t)r4) = (uint16_t)r3;
    r3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint8_t)r3;
    return ext_08276bba(a0, a1, a2, r3);
}
