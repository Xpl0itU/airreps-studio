/*
 * fn_08281b4c — S865 CM4 image, flash 0x08281b4c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r2, [r0, #1]
 *   ldrb r0, [r0]
 *   orr.w r0, r0, r2, lsl #8
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08281b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0);

    r0 = r0 | (r2 << 8);
    return r0;
}
