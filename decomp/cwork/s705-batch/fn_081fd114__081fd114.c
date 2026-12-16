/*
 * fn_081fd114 — S705 CM4 image, flash 0x081fd114, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r0, #0x1a
 *   b.w ext_081cc4e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc4e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd114(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081cc4e8(0x1a, a0, a2, a3);
}
