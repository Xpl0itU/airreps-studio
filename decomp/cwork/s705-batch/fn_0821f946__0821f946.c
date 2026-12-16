/*
 * fn_0821f946 — S705 CM4 image, flash 0x0821f946, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r1, #1
 *   b.w ext_0821f784
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f784(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f946(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0821f784(a0, 1, a1, a3);
}
