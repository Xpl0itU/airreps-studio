/*
 * fn_081ecc6e — S705 CM4 image, flash 0x081ecc6e, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   bls .L81ecc84_081ecc6e
 *   subs r3, r0, #4
 *   cmp r3, #1
 *   bls .L81ecc88_081ecc6e
 *   subs r0, #0xa
 *   cmp r0, #5
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #6
 *   bx lr
 * .L81ecc84_081ecc6e:
 *   movs r0, #1
 *   bx lr
 * .L81ecc88_081ecc6e:
 *   movs r0, #5
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ecc6e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 3) {
        return 1;
    }
    uint32_t r3 = a0 - 4;
    if (r3 <= 1) {
        return 5;
    }
    a0 -= 0xa;
    return (a0 > 5) ? 0 : 6;
}
