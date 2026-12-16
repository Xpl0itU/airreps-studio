/*
 * fn_0822adba — S705 CM4 image, flash 0x0822adba, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L822adc0_0822adba
 *   b.w ext_08301c48
 *   .L822adc0_0822adba:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822adba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        return a0;
    return ext_08301c48(a0, a1, a2, a3);
}
