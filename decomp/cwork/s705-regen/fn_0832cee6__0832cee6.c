/*
 * fn_0832cee6 — S705 CM4 image, flash 0x0832CEE6, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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

uint32_t fn_0832cee6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r6 = 0;

    r0 = r6 >> 0xc;
    r6 = a2;
    return r0;
}
