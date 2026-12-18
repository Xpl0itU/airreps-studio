/*
 * fn_0831429c — S705 CM4 image, flash 0x0831429C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   stc2.w p11, c11, [r0, #-0]
 *   bkpt #0
 *   cmp r4, #0
 *   lsrs r0, r0, #0x20
 *   svc #0
 *   adds r1, #0xff
 *   lsls r0, r0, #0x10
 *   bge .L83142b0_0831429c
 *   .L83142b0_0831429c:
 *   str r7, [r7, r3]
 *   lsls r7, r7, #0xf
 *   ble .L83142b8_0831429c
 *   ldrb r7, [r7, #0xb]
 *   .L83142b8_0831429c:
 *   b ext_08313ebc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08313ebc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0831429c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r7 = 0;
    uint32_t n = 0;
    uint32_t z = 0;
    uint32_t v = 0;

    /* stc2.w p11, c11, [r0, #-0] */
    /* bkpt #0 */

    n = (r4 >> 31) & 1u;
    z = (r4 == 0);
    v = 0;

    a0 = 0;
    n = 0;
    z = 1;

    /* svc #0 */

    {
        uint32_t old = a1;
        a1 = a1 + 0xffu;
        n = (a1 >> 31) & 1u;
        z = (a1 == 0);
        v = ((old ^ a1) & (0xffu ^ a1)) >> 31;
    }

    a0 = a0 << 0x10;
    n = (a0 >> 31) & 1u;
    z = (a0 == 0);

    if (n == v) {
        goto L83142b0_0831429c;
    }

L83142b0_0831429c:
    *(uint32_t *)((uint8_t *)(uintptr_t)r7 + a3) = r7;

    r7 = r7 << 0xf;
    n = (r7 >> 31) & 1u;
    z = (r7 == 0);

    if (z || (n != v)) {
        goto L83142b8_0831429c;
    }

    r7 = *(uint8_t *)((uint8_t *)(uintptr_t)r7 + 0xb);

L83142b8_0831429c:
    return ext_08313ebc(a0, a1, a2, a3);
}
