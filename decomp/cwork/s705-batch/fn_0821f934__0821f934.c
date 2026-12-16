/*
 * fn_0821f934 — S705 CM4 image, flash 0x0821f934, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r3, #6
 *   movs r1, #4
 *   b.w ext_0821f11c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f11c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f934(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0821f11c(a0, 4, a1, 6);
}
