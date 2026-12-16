/*
 * fn_081df22c — S705 CM4 image, flash 0x081DF22C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movw.w r1, #0xffff
 *   b.w ext_081d0ef6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0ef6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081df22c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0xffff;
    return ext_081d0ef6(a0, r1, r2, a3);
}
