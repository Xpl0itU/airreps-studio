/*
 * fn_0826561c — S705 CM4 image, flash 0x0826561c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #4
 *   movs r0, #0
 *   b.w ext_081d0528
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0528(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826561c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 4;
    uint32_t r0 = 0;
    return ext_081d0528(r0, r1, a2, a3);
}
