/*
 * fn_0828d1bc — S705 CM4 image, flash 0x0828d1bc, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L828d1c8_0828d1bc
 *   subs r3, r0, #1
 *   tst r3, r0
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 * .L828d1c8_0828d1bc:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828d1bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    (void)a1;
    (void)a2;
    (void)a3;
    if (r0 != 0) {
        uint32_t r3 = r0 - 1;
        if ((r3 & r0) == 0) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    }
    return r0;
}
