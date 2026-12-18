/*
 * fn_08257fbe — S605 CM4 image, flash 0x08257FBE, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0825b814
 *   b ext_08257aa8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08257aa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b814(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08257fbe(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_0825b814(a0, a1, a2, a3);
    return ext_08257aa8(a0, a1, a2, a3);
}
