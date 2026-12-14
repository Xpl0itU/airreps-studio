/*
 * fn_08279c94 — S865 CM4 image, flash 0x08279c94, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r0
 *   cbz r0, .L8279cac_08279c94
 *   movs r0, #0
 * .L8279c9a_08279c94:
 *   cbz r0, .L8279c9e_08279c94
 *   bx lr
 * .L8279c9e_08279c94:
 *   ldrb.w r3, [r2, #0x37]
 *   adds r3, #1
 *   uxtb r0, r3
 *   strb.w r0, [r2, #0x37]
 *   b .L8279c9a_08279c94
 * .L8279cac_08279c94:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08279c94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = a0;
    uint32_t r3;

    if (a0 == 0) {
        goto L8279cac_08279c94;
    }
    r0 = 0;

L8279c9a_08279c94:
    if (r0 == 0) {
        goto L8279c9e_08279c94;
    }
    return r0;

L8279c9e_08279c94:
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37);
    r3 = r3 + 1;
    r0 = r3 & 0xffu; /* uxtb r0, r3 */
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37) = (uint8_t)r0;
    goto L8279c9a_08279c94;

L8279cac_08279c94:
    return r0;
}
