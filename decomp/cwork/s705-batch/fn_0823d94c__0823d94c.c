/*
 * fn_0823d94c — S705 CM4 image, flash 0x0823d94c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L823d958_0823d94c
 *   cmp r0, #1
 *   ite ne
 *   movne r0, #0xff
 *   moveq r0, #4
 *   bx lr
 * .L823d958_0823d94c:
 *   movs r0, #3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823d94c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 == 0) {
        goto L823d958_0823d94c;
    }
    if (r0 != 1) {
        r0 = 0xff;
    } else {
        r0 = 4;
    }
    return r0;
L823d958_0823d94c:
    r0 = 3;
    return r0;
}
