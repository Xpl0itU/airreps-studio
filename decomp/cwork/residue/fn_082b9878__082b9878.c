/*
 * fn_082b9878 — S865 CM4 image, flash 0x082b9878, 26 bytes.
 * Module: bt/dm2l/ll [bt/dm2l/ll]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmn.w r0, #0x1f
 *   blt .L82b9888_082b9878
 *   cmp r0, #0x1f
 *   bgt .L82b988e_082b9878
 *   lsls r0, r0, #1
 *   sxtb r0, r0
 *   bx lr
 * .L82b9888_082b9878:
 *   mvn.w r0, #0x3e
 *   bx lr
 * .L82b988e_082b9878:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b9878(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if ((int32_t)(a0 + 0x1fu) < 0) {
        goto L82b9888_082b9878;
    }
    if ((int32_t)a0 > 0x1f) {
        goto L82b988e_082b9878;
    }
    r0 = a0 << 1;
    r0 = (uint32_t)(int32_t)(int8_t)(uint8_t)r0;
    return r0;
L82b9888_082b9878:
    r0 = ~0x3eu;
    return r0;
L82b988e_082b9878:
    r0 = 0x3f;
    return r0;
}
