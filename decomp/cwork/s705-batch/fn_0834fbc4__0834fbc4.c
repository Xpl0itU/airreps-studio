/*
 * fn_0834fbc4 — S705 CM4 image, flash 0x0834fbc4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add.w r1, r0, #0x38
 *   adds r0, #0x70
 *   b.w ext_08356a70
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356a70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834fbc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a1 = a0 + 0x38;
    a0 = a0 + 0x70;
    return ext_08356a70(a0, a1, a2, a3);
}
