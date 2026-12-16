/*
 * fn_08287fe0 — S705 CM4 image, flash 0x08287fe0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #9
 *   itte ls
 *   addls r0, #0x30
 *   uxtbls r0, r0
 *   movhi r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08287fe0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 9) {
        uint32_t r0 = a0 + 0x30;
        r0 = (uint8_t)r0;
        return r0;
    }
    return 0;
}
