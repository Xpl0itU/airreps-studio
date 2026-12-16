/*
 * fn_08347bcc — S705 CM4 image, flash 0x08347bcc, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [r0, #8]
 *   rev r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08347bcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    return ((v & 0x000000ffu) << 24) |
           ((v & 0x0000ff00u) << 8) |
           ((v & 0x00ff0000u) >> 8) |
           ((v & 0xff000000u) >> 24);
}
