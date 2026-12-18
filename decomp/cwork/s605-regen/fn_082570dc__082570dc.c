/*
 * fn_082570dc — S605 CM4 image, flash 0x082570DC, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #1
 *   b ext_08257056
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_08257056(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082570dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 1;
    return ext_08257056(a0, a1, a2, a3);
}
