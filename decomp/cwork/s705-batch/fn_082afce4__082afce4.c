/*
 * fn_082afce4 — S705 CM4 image, flash 0x082afce4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movw.w r1, #0xffff
 *   b ext_082afcdc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082afcdc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082afce4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0xffff;
    uint32_t r3 = 0;
    (void)a1;
    return ext_082afcdc(a0, r1, a2, r3);
}
