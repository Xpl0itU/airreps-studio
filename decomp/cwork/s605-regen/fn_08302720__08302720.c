/*
 * fn_08302720 — S605 CM4 image, flash 0x08302720, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * movs r3, #1
 * b.w ext_083026d0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083026d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08302720(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 1;
    return ext_083026d0(a0, a1, a2, a3);
}
