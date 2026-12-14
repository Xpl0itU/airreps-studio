/*
 * fn_0821338c — S865 CM4 image, flash 0x0821338c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8213392_0821338c
 *   ldrb r0, [r0, #0xe]
 *   bx lr
 * .L8213392_0821338c:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0821338c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8213392_0821338c;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);

L8213392_0821338c:
    return 0xffffffffu;
}
