/*
 * fn_0824e57c — S705 CM4 image, flash 0x0824e57c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L824e580_0824e57c
 *   strb r2, [r0]
 * .L824e580_0824e57c:
 *   cbz r1, .L824e586_0824e57c
 *   lsrs r2, r2, #8
 *   strb r2, [r1]
 * .L824e586_0824e57c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824e57c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2;
    if (a0 != 0) {
        *(uint8_t *)(uintptr_t)a0 = (uint8_t)r2;
    }
    if (a1 != 0) {
        r2 >>= 8;
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)r2;
    }
    return a0;
}
