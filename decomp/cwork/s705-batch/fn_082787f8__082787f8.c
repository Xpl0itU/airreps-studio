/*
 * fn_082787f8 — S705 CM4 image, flash 0x082787f8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [r0, #0xc]
 *   ldrb r3, [r0, #0x1f]
 *   ldrh r0, [r2, #0x16]
 *   orr.w r0, r0, r3, lsl #16
 *   orr.w r0, r0, #0x14000000
 *   b.w ext_0827ef10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827ef10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082787f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1f);
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r2 + 0x16);
    r0 |= r3 << 16;
    r0 |= 0x14000000;
    return ext_0827ef10(r0, a1, a2, a3);
}
