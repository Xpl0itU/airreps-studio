/*
 * fn_083397c2 — S705 CM4 image, flash 0x083397C2, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, r4
 *   movs r0, r0
 *   movs r0, r0
 *   adds r5, #0
 *   b ext_08339196
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08339196(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083397c2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r0;

    r0 = r4;
    r0 = r0;
    r0 = r0;
    r5 = r5 + 0;
    return ext_08339196(r0, a1, a2, a3);
}
