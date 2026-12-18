/*
 * fn_081fa542 — S605 CM4 image, flash 0x081FA542, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_08259c98
 *   b ext_081fa530
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259c98(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fa542(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_08259c98(a0, a1, a2, a3);
    return ext_081fa530(a0, a1, a2, a3);
}
