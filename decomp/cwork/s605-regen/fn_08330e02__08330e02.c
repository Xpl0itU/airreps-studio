/*
 * fn_08330e02 — S605 CM4 image, flash 0x08330E02, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r1, r2, r3, r4, lr}
 *   lsrs r0, r6, #0xc
 *   pop {r3, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08330e02(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r6 = 0;
    uint32_t r0;

    r0 = r6 >> 12;
    r3 = a1;
    r6 = a2;
    return r0;
}
