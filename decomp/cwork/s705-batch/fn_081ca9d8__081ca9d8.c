/*
 * fn_081ca9d8 — S705 CM4 image, flash 0x081ca9d8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, lr}
 *   bl ext_081ca94c
 *   cmp r0, #0
 *   it mi
 *   cmnmi.w r0, #0
 *   pop {r0, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ca94c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ca9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081ca94c(a0, a1, a2, a3);
}
