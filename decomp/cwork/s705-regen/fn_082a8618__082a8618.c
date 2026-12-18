/*
 * fn_082a8618 — S705 CM4 image, flash 0x082A8618, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_082a9168
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082a9168(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a8618(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r0 = r4;
    return ext_082a9168(r0, a1, a2, r3);
}
