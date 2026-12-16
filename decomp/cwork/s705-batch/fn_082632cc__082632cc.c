/*
 * fn_082632cc — S705 CM4 image, flash 0x082632cc, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L82632d4_082632cc
 *   movs r3, #2
 *   str r3, [r0]
 *   movs r0, #1
 * .L82632d4_082632cc:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082632cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0) {
        uint32_t r3 = 2;
        *(uint32_t *)(uintptr_t)r0 = r3;
        r0 = 1;
    }
    return r0;
}
