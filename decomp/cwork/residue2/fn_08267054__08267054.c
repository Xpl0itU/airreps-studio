/*
 * fn_08267054 — S865 CM4 image, flash 0x08267054, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L826705c_08267054
 *   movs r3, #2
 *   str r3, [r0]
 *   movs r0, #1
 * .L826705c_08267054:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08267054(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 == 0) {
        goto L826705c_08267054;
    }
    r3 = 2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0) = r3;
    a0 = 1;

L826705c_08267054:
    return a0;
}
