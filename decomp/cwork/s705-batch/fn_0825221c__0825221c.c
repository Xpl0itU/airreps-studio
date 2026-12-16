/*
 * fn_0825221c — S705 CM4 image, flash 0x0825221c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * movs r3, #0
 * mov r2, r3
 * b.w ext_08252188
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08252188(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825221c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = r3;
    return ext_08252188(a0, a1, r2, r3);
}
