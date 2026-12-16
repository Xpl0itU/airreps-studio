/*
 * fn_08353160 — S705 CM4 image, flash 0x08353160, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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

uint32_t fn_08353160(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)a0 >= (int32_t)a1) {
        a0 = a1;
    }
    a0 = a0 & ~(uint32_t)((int32_t)a0 >> 31);
    a0 = a0 & 0xff;
    return a0;
}
