/*
 * fn_08276ae0 — S705 CM4 image, flash 0x08276ae0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0xc]
 *   ldrh.w r3, [r3, #0x40]
 *   ands.w r0, r3, #0x4000
 *   itt ne
 *   mvnne r3, r3
 *   ubfxne.w r0, r3, #0xf, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08276ae0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x40);
    uint32_t r0 = r3 & 0x4000u;
    if (r0 != 0) {
        r3 = ~r3;
        r0 = (r3 >> 15) & 1u;
    }
    return r0;
}
