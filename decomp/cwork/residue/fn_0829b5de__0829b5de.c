/*
 * fn_0829b5de — S865 CM4 image, flash 0x0829b5de, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0]
 *   cmp r3, #0x48
 *   bne .L829b5f6_0829b5de
 *   ldrb r3, [r0, #1]
 *   cmp r3, #0x44
 *   bne .L829b5f6_0829b5de
 *   ldrb r0, [r0, #2]
 *   sub.w r3, r0, #0x54
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 * .L829b5f6_0829b5de:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0829b5de(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a0;
    uint32_t r0;

    if (r3 != 0x48) {
        goto L829b5f6_0829b5de;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    if (r3 != 0x44) {
        goto L829b5f6_0829b5de;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    r3 = r0 - 0x54;
    {
        uint32_t carry = (r3 == 0) ? 1u : 0u;   /* rsbs: C set when no borrow, i.e. r3 == 0 */
        uint32_t t = 0u - r3;

        r0 = t + r3 + carry;
    }
    return r0;
L829b5f6_0829b5de:
    return 0;
}
