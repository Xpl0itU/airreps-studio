/*
 * fn_0820e5d0 — S705 CM4 image, flash 0x0820e5d0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xf
 *   it hs
 *   movhs r0, #0xf
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0820e5d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 >= 0xf) r0 = 0xf;
    return r0;
}
