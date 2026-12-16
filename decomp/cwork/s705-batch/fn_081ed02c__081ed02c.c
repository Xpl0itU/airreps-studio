/*
 * fn_081ed02c — S705 CM4 image, flash 0x081ed02c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r3, r1, r0
 *   cmp r1, r0
 *   it lo
 *   addlo.w r3, r3, #0x7d00000
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ed02c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 - a0;
    if (a1 < a0) {
        r3 = r3 + 0x7d00000u;
    }
    return r3;
}
