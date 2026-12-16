/*
 * fn_08240e14 — S705 CM4 image, flash 0x08240e14, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8240e1a_08240e14
 *   b.w ext_08240da8
 * .L8240e1a_08240e14:
 *   b.w ext_08240dd0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08240da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240dd0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240e14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return ext_08240da8(a0, a1, a2, a3);
    }
L8240e1a_08240e14:
    return ext_08240dd0(a0, a1, a2, a3);
}
