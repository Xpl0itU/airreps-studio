/*
 * fn_082cf264 — S705 CM4 image, flash 0x082cf264, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   bl ext_082cf214
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf214(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf264(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 1;
    uint32_t r0 = ext_082cf214(a0, a1, r2, a3);
    return (r0 != 0) ? 1u : 0u;
}
