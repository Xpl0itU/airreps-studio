/*
 * fn_08336d84 — S705 CM4 image, flash 0x08336d84, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r1
 *   mov r1, r2
 *   b.w ext_08336cb4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08336cb4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08336d84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    return ext_08336cb4(a1, a2, a2, a3);
}
