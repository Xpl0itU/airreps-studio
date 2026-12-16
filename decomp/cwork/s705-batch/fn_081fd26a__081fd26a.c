/*
 * fn_081fd26a — S705 CM4 image, flash 0x081fd26a, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r0, #2
 *   b.w ext_081d6b70
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d6b70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd26a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d6b70(2, a0, a2, a3);
}
