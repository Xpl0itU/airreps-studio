/*
 * fn_08287ec8 — S705 CM4 image, flash 0x08287ec8, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   b.w ext_08281b78
 *   .word 0x0828626d  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281b78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08287ec8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0828626dU;
    return ext_08281b78(a0, r1, a2, a3);
}
