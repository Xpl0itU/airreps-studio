/*
 * fn_08336b70 — S705 CM4 image, flash 0x08336b70, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r1
 *   b.w ext_083369fc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083369fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08336b70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    return ext_083369fc(a1, a1, a2, a3);
}
