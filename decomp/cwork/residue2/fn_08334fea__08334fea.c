/*
 * fn_08334fea — S865 CM4 image, flash 0x08334fea, 6 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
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

uint32_t fn_08334fea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0; /* r6 is not set on entry: value unknown */

    return r6 >> 0xc;
}
