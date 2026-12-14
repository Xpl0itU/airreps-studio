/*
 * fn_081e48f8 — S865 CM4 image, flash 0x081e48f8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #8
 *   cmp r0, #1
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e48f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 8;

    if (r0 > 1) {
        r0 = 0;
    } else {
        r0 = 1;
    }
    return r0;
}
