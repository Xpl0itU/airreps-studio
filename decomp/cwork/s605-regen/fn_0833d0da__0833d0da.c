/*
 * fn_0833d0da — S605 CM4 image, flash 0x0833D0DA, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   asrs r2, r0, #0x20
 *   subs r5, r0, r0
 *   lsrs r2, r7, #0x18
 *   lsls r0, r0, #4
 *   movs r0, r0
 *   movs r0, r0
 *   movs r0, r0
 *   movs r0, r0
 *   movs r6, r0
 *   lsls r3, r0, #0xa
 *   ldrb r0, [r0, #9]
 *   movs r6, r0
 *   movs r0, r0
 *   pop {pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833d0da(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r2, r3, r5 = 0, r6 = 0, r7 = 0;
    (void)a1;
    (void)a2;
    (void)a3;

    r2 = ((int32_t)a0 < 0) ? 0xFFFFFFFFu : 0u;
    r5 = a0 - a0;
    r2 = r7 >> 0x18;
    r0 = a0 << 4;
    r0 = r0;
    r0 = r0;
    r0 = r0;
    r0 = r0;
    r6 = r0;
    r3 = r0 << 0xa;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 9);
    r6 = r0;
    r0 = r0;
    return r0;
}
