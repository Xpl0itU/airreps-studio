/*
 * fn_0833ef2c — S705 CM4 image, flash 0x0833ef2c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L833ef32_0833ef2c
 *   ldr.w r0, [r0, #-0xc]
 * .L833ef32_0833ef2c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ef2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0) {
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 - 0xc);
    }
    return r0;
}
