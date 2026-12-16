/*
 * fn_081fd2ea — S705 CM4 image, flash 0x081fd2ea, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0x1a
 *   moveq r0, #0x17
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fd2ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (a0 != 0) ? 0x1a : 0x17;
}
