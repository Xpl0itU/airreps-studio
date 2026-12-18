/*
 * fn_08310ad8 — S705 CM4 image, flash 0x08310AD8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {lr}
 *   adr r3, #4
 *   subs r3, #1
 *   b ext_083104e0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083104e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08310ad8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = (uint32_t)(uintptr_t)0x08310ae0u;
    a3 -= 1u;
    return ext_083104e0(a0, a1, a2, a3);
}
