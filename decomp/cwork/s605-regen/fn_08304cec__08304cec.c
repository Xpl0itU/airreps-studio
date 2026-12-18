/*
 * fn_08304cec — S605 CM4 image, flash 0x08304CEC, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   b.w ext_08303cf2
 *   .word 0x14246eb4
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_08303cf2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08304cec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = *(uint32_t *)(uintptr_t)0x08304cf4;
    return ext_08303cf2(a0, a1, a2, a3);
}
