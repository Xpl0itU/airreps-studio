/*
 * fn_0821336c — S705 CM4 image, flash 0x0821336c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8213372_0821336c
 *   ldrb r0, [r0, #0xe]
 *   bx lr
 * .L8213372_0821336c:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0821336c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 == 0) {
        goto L8213372_0821336c;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);
L8213372_0821336c:
    return 0xffffffffu;
}
