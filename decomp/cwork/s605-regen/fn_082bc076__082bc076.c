/*
 * fn_082bc076 — S605 CM4 image, flash 0x082BC076, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r4, #0
 *   b ext_082bbfb2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bbfb2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bc076(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;

    r4 = 0;
    return ext_082bbfb2(a0, a1, a2, a3);
}
