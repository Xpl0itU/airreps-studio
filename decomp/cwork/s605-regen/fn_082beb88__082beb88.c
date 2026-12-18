/*
 * fn_082beb88 — S605 CM4 image, flash 0x082BEB88, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov.w r0, #0x21c
 *   b ext_082beb44
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_082beb44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082beb88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 0x21c;
    return ext_082beb44(a0, a1, a2, a3);
}
