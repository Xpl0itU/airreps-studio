/*
 * fn_082c5156 — S705 CM4 image, flash 0x082c5156, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r5
 *   movs r0, #4
 *   b ext_082c513a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c513a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c5156(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    return ext_082c513a(4, r5, a2, a3);
}
