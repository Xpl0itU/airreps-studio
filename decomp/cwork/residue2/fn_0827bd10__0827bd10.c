/*
 * fn_0827bd10 — S865 CM4 image, flash 0x0827bd10, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #9
 *   it ne
 *   movne r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827bd10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = a0 - 9u;
    if (a0 != 0u) {
        a0 = 1u;
    }
    return a0;
}
