/*
 * fn_081d1f60 — S705 CM4 image, flash 0x081d1f60, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r0
 *   movs r2, #0xb
 *   movs r1, #0x1f
 *   movs r0, #0xe
 *   b.w ext_081d1588
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d1f60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d1588(0xe, 0x1f, 0xb, a0);
}
