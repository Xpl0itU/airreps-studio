/*
 * fn_0824592c — S705 CM4 image, flash 0x0824592c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #0
 *   mov r0, r1
 *   b.w ext_08245564
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08245564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824592c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0;
    uint32_t r0 = r1;
    return ext_08245564(r0, r1, a2, a3);
}
