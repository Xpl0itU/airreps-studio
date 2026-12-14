/*
 * fn_08252500 — S865 CM4 image, flash 0x08252500, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r1, .L8252504_08252500
 *   strb r0, [r1]
 * .L8252504_08252500:
 *   cbz r2, .L825250a_08252500
 *   lsrs r0, r0, #0x10
 *   strb r0, [r2]
 * .L825250a_08252500:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08252500(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (a1 == 0) {
        goto L8252504_08252500;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0) = (uint8_t)r0;

L8252504_08252500:
    if (a2 == 0) {
        goto L825250a_08252500;
    }
    r0 = r0 >> 0x10;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0) = (uint8_t)r0;

L825250a_08252500:
    return r0;
}
