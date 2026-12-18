/*
 * fn_082555f8 — S705 CM4 image, flash 0x082555F8, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #0x20
 *   movs r0, #3
 *   bl ext_081f2d6c
 *   b ext_082550a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f2d6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082550a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082555f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081f2d6c(3u, 0x20u, a2, a3);
    return ext_082550a4(r0, 0x20u, a2, a3);
}
