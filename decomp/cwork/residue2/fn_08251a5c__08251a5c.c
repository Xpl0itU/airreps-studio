/*
 * fn_08251a5c — S865 CM4 image, flash 0x08251a5c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8251a60_08251a5c
 *   strb r2, [r0]
 * .L8251a60_08251a5c:
 *   cbz r1, .L8251a66_08251a5c
 *   lsrs r2, r2, #8
 *   strb r2, [r1]
 * .L8251a66_08251a5c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08251a5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2;

    if (a0 == 0) {
        goto L8251a60_08251a5c;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0) = (uint8_t)r2;

L8251a60_08251a5c:
    if (a1 == 0) {
        goto L8251a66_08251a5c;
    }
    r2 = r2 >> 8;
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0) = (uint8_t)r2;

L8251a66_08251a5c:
    return a0;
}
