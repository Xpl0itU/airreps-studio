/*
 * fn_0835b028 — S865 CM4 image, flash 0x0835b028, 14 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, r1
 *   it ge
 *   movge r0, r1
 *   bic.w r0, r0, r0, asr #31
 *   uxtb r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835b028(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if ((int32_t)r0 >= (int32_t)a1) {
        r0 = a1;
    }
    r0 = r0 & ~(uint32_t)((int32_t)r0 >> 31); /* bic.w r0, r0, r0, asr #31 */
    r0 = r0 & 0xffu; /* uxtb r0, r0 */
    return r0;
}
