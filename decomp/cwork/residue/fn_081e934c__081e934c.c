/*
 * fn_081e934c — S865 CM4 image, flash 0x081e934c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   bls .L81e9362_081e934c
 *   subs r3, r0, #4
 *   cmp r3, #1
 *   bls .L81e9366_081e934c
 *   subs r0, #6
 *   cmp r0, #4
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #2
 *   bx lr
 * .L81e9362_081e934c:
 *   movs r0, #0
 *   bx lr
 * .L81e9366_081e934c:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e934c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 <= 3) {
        goto L81e9362_081e934c;
    }
    r3 = a0 - 4;
    if (r3 <= 1) {
        goto L81e9366_081e934c;
    }
    a0 = a0 - 6;
    if (a0 > 4) {
        a0 = 0;
    } else {
        a0 = 2;
    }
    return a0;
L81e9362_081e934c:
    return 0;
L81e9366_081e934c:
    return 1;
}
