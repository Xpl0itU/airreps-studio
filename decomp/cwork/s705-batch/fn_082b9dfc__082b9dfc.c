/*
 * fn_082b9dfc — S705 CM4 image, flash 0x082b9dfc, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #2
 *   movs r1, #0x1a
 *   mov r0, r5
 *   bl ext_082cf3ac
 *   movs r3, #0x18
 *   b ext_082b9d0e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b9d0e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf3ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9dfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r5;

    r3 = 0;
    r2 = 2;
    r1 = 0x1a;
    r0 = r5;
    r0 = ext_082cf3ac(r0, r1, r2, r3);
    r3 = 0x18;
    return ext_082b9d0e(r0, r1, r2, r3);
}
