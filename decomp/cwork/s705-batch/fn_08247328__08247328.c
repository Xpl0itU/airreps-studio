/*
 * fn_08247328 — S705 CM4 image, flash 0x08247328, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #2
 *   b.w ext_0824713c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824713c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08247328(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0824713c(2, a0, a1, a3);
}
