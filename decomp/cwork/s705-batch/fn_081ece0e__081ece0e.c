/*
 * fn_081ece0e — S705 CM4 image, flash 0x081ece0e, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xff
 *   it ne
 *   andne.w r0, r0, #0x7f
 *   b.w ext_081ec048
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec048(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ece0e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0xff) {
        r0 = r0 & 0x7f;
    }
    return ext_081ec048(r0, a1, a2, a3);
}
