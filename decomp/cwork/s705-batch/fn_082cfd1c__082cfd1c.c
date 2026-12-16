/*
 * fn_082cfd1c — S705 CM4 image, flash 0x082cfd1c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #4]
 *   bfc.w r3, #0, #1
 *   strb r3, [r0, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cfd1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x4);
    r3 &= ~(1u << 0);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x4) = (uint8_t)r3;
    return a0;
}
