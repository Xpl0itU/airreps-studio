/*
 * fn_08342c3e — S705 CM4 image, flash 0x08342c3e, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r1
 *   mov r1, r2
 *   lsls r1, r1, #2
 *   mov r2, r0
 *   mov r0, r3
 *   b.w ext_08342bd4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342bd4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08342c3e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint32_t r1 = a2 << 2;
    uint32_t r2 = a0;
    uint32_t r0 = r3;
    return ext_08342bd4(r0, r1, r2, r3);
}
