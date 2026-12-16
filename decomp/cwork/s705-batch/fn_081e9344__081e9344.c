/*
 * fn_081e9344 — S705 CM4 image, flash 0x081e9344, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   bls .L81e935a_081e9344
 *   subs r3, r0, #4
 *   cmp r3, #1
 *   bls .L81e935e_081e9344
 *   subs r0, #6
 *   cmp r0, #4
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #2
 *   bx lr
 * .L81e935a_081e9344:
 *   movs r0, #0
 *   bx lr
 * .L81e935e_081e9344:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e9344(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 3) {
        return 0;
    }
    uint32_t r3 = a0 - 4;
    if (r3 <= 1) {
        return 1;
    }
    a0 -= 6;
    return (a0 > 4) ? 0 : 2;
}
