/*
 * fn_08337984 — S705 CM4 image, flash 0x08337984, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   b.w ext_08335a94
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08335a94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08337984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = r3;
    uint32_t r1 = r3;
    return ext_08335a94(a0, r1, r2, r3);
}
