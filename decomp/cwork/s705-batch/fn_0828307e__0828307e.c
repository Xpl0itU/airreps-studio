/*
 * fn_0828307e — S705 CM4 image, flash 0x0828307e, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r6
 *   movs r1, #0
 *   bl ext_08282aa4
 *   mov r0, r6
 *   bl ext_0827611a
 *   b ext_08282ea4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827611a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282aa4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282ea4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828307e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0;
    uint32_t r1 = 0;
    uint32_t r0 = ext_08282aa4(r6, r1, a2, a3);
    r0 = r6;
    r0 = ext_0827611a(r6, r1, a2, a3);
    return ext_08282ea4(r0, r1, a2, a3);
}
