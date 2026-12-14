/*
 * fn_0820e5f0 — S865 CM4 image, flash 0x0820e5f0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xf
 *   it hs
 *   movhs r0, #0xf
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0820e5f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 >= 0xf) {
        a0 = 0xf;
    }
    return a0;
}
