/*
 * fn_081fb320 — S865 CM4 image, flash 0x081fb320, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   asrs r2, r1, #5
 *   movs r3, #1
 *   ldr.w r0, [r0, r2, lsl #2]
 *   and.w r1, r1, #0x1f
 *   lsl.w r1, r3, r1
 *   ands r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb320(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = (uint32_t)((int32_t)a1 >> 5);
    uint32_t r3 = 1;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r2 << 2));
    uint32_t r1 = a1 & 0x1fu;

    r1 = r3 << (r1 & 0xff);
    return r0 & r1; /* ands r0, r1 */
}
