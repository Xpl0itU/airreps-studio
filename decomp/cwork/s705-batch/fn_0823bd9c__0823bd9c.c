/*
 * fn_0823bd9c — S705 CM4 image, flash 0x0823bd9c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L823bda4_0823bd9c
 *   movs r1, #0x6c
 *   b.w ext_0823bd80
 * .L823bda4_0823bd9c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bd80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823bd9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    if (r0 == 0) {
        goto L823bda4_0823bd9c;
    }
    r1 = 0x6c;
    return ext_0823bd80(r0, r1, a2, a3);
L823bda4_0823bd9c:
    return r0;
}
