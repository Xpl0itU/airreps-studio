/*
 * fn_0833ef34 — S705 CM4 image, flash 0x0833ef34, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L833ef3c_0833ef34
 *   ldrh.w r0, [r0, #-0x4]
 *   bx lr
 * .L833ef3c_0833ef34:
 *   movw.w r0, #0xffff
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ef34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return *(uint16_t *)((uint8_t *)(uintptr_t)a0 - 0x4);
    }
    return 0xffff;
}
