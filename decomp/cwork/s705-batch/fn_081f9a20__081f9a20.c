/*
 * fn_081f9a20 — S705 CM4 image, flash 0x081f9a20, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0825b040
 *   b ext_081f9a14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f9a14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b040(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f9a20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0825b040(a0, a1, a2, a3);
    return ext_081f9a14(r0, a1, a2, a3);
}
