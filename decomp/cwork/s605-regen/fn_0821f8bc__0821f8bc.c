/*
 * fn_0821f8bc — S605 CM4 image, flash 0x0821F8BC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0xa0
 *   add.w r1, r5, #0x18
 *   mov r0, r4
 *   bl ext_08305718
 *   b ext_0821f86c
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_0821f86c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821f8bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r2 = 0xa0;
    uint32_t r1 = r5 + 0x18;
    uint32_t r0 = r4;
    r0 = ext_08305718(r0, r1, r2, a3);
    return ext_0821f86c(r0, r1, r2, a3);
}
