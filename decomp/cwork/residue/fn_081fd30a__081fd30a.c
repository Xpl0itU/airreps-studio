/*
 * fn_081fd30a — S865 CM4 image, flash 0x081fd30a, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0x1a
 *   moveq r0, #0x17
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fd30a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        a0 = 0x1a;
    } else {
        a0 = 0x17;
    }
    return a0;
}
