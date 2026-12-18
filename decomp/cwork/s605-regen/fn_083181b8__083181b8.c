/*
 * fn_083181b8 — S605 CM4 image, flash 0x083181B8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 * stc2.w p11, c11, [r0, #-0]
 * bkpt #0
 * cmp r4, #0
 * lsrs r0, r0, #0x20
 * svc #0
 * adds r1, #0xff
 * lsls r0, r0, #0x10
 * bge .L83181cc_083181b8
 * .L83181cc_083181b8:
 * str r7, [r7, r3]
 * lsls r7, r7, #0xf
 * ble .L83181d4_083181b8
 * ldrb r7, [r7, #0xb]
 * .L83181d4_083181b8:
 * b ext_08317dd8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08317dd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083181b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r7 = 0;

    /* stc2.w p11, c11, [r0, #-0] */
    /* bkpt #0 */
    (void)r4;
    a0 = (a0 >> 0x10) >> 0x10;
    /* svc #0 */
    a1 += 0xff;
    a0 = a0 << 0x10;
    if ((int32_t)a0 >= 0) {
        goto L83181cc_083181b8;
    }
L83181cc_083181b8:
    *(uint32_t *)((uint8_t *)(uintptr_t)r7 + a3) = r7;
    r7 = r7 << 0xf;
    if ((int32_t)r7 <= 0) {
        goto L83181d4_083181b8;
    }
    r7 = *(uint8_t *)((uint8_t *)(uintptr_t)r7 + 0xb);
L83181d4_083181b8:
    return ext_08317dd8(a0, a1, a2, a3);
}
