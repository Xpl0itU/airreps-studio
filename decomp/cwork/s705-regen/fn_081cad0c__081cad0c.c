/*
 * fn_081cad0c — S705 CM4 image, flash 0x081cad0c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   orrs.w r2, r0, r1
 *   it eq
 *   bxeq lr
 *   mov.w r3, #0
 *   b ext_081cad30
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cad30(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cad0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 | a1;
    if (r2 == 0) {
        return a0;
    }
    return ext_081cad30(a0, a1, r2, 0);
}
