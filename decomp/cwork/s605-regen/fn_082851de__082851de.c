/*
 * fn_082851de — S605 CM4 image, flash 0x082851DE, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r6
 *   movs r1, #0
 *   bl ext_08284c04
 *   mov r0, r6
 *   bl ext_0827827a
 *   b ext_08285004
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827827a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08284c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285004(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082851de(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0;

    a0 = r6;
    a1 = 0;
    a0 = ext_08284c04(a0, a1, a2, a3);
    a0 = r6;
    a0 = ext_0827827a(a0, a1, a2, a3);
    return ext_08285004(a0, a1, a2, a3);
}
