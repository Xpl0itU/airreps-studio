/*
 * fn_0828307e — S705 CM4 image, flash 0x0828307E, 16 bytes.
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
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r0 = r6;
    r1 = 0;
    r0 = ext_08282aa4(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_0827611a(r0, r1, r2, r3);
    return ext_08282ea4(r0, r1, r2, r3);
}
