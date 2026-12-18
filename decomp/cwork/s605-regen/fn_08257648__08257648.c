/*
 * fn_08257648 — S605 CM4 image, flash 0x08257648, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #0x20
 *   movs r0, #3
 *   bl ext_081f38f4
 *   b ext_082570dc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f38f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082570dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08257648(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 3u;
    uint32_t r1 = 0x20u;
    r0 = ext_081f38f4(r0, r1, a2, a3);
    return ext_082570dc(r0, r1, a2, a3);
}
