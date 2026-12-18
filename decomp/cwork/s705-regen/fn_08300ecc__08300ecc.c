/*
 * fn_08300ecc — S705 CM4 image, flash 0x08300ECC, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   b.w ext_082ffed2
 *   .word 0x14246e78
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_082ffed2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08300ecc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x08300ed4;
    return ext_082ffed2(r0, a1, a2, a3);
}
