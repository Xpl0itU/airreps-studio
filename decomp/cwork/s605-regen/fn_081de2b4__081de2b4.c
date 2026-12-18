/*
 * fn_081de2b4 — S605 CM4 image, flash 0x081DE2B4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #1
 *   b.w ext_081de224
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_081de224(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081de2b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 1;
    return ext_081de224(a0, r1, r2, a3);
}
