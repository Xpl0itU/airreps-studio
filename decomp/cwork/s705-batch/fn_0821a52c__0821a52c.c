/*
 * fn_0821a52c — S705 CM4 image, flash 0x0821a52c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L821a532_0821a52c
 *   b.w ext_0821a468
 * .L821a532_0821a52c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a468(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821a52c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return ext_0821a468(a0, a1, a2, a3);
    }
    return a0;
}
