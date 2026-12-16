/*
 * fn_082b5af0 — S705 CM4 image, flash 0x082b5af0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmn.w r0, #0x1f
 *   blt .L82b5b00_082b5af0
 *   cmp r0, #0x1f
 *   bgt .L82b5b06_082b5af0
 *   lsls r0, r0, #1
 *   sxtb r0, r0
 *   bx lr
 * .L82b5b00_082b5af0:
 *   mvn.w r0, #0x3e
 *   bx lr
 * .L82b5b06_082b5af0:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b5af0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)a0 < -0x1f) {
        return ~0x3eu;
    }
    if ((int32_t)a0 > 0x1f) {
        return 0x3f;
    }
    uint32_t r0 = a0 << 1;
    r0 = (uint32_t)(int32_t)(int8_t)r0;
    return r0;
}
