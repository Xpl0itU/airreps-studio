/*
 * fn_0831b23e — S865 CM4 image, flash 0x0831b23e, 8 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   add r7, sp, #0x3f8
 *   add r6, sp, #0x3fc
 *   pop {r0, r1, r2, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0831b23e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r6;
    uint32_t r7;
    uint32_t sp = 0; /* stack pointer after push {r0-r7, lr}, not modelled */

    /* push {r0, r1, r2, r3, r4, r5, r6, r7, lr} keeps the entry registers */
    r7 = sp + 0x3f8;
    r6 = sp + 0x3fc;
    (void)r6;
    (void)r7;

    /* pop {r0, r1, r2, r3, r4, r5, r6, r7, pc} restores r0 and returns */
    return r0;
}
