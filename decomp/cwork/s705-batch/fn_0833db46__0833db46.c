/*
 * fn_0833db46 — S705 CM4 image, flash 0x0833db46, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   uxtb r0, r0
 *   bl ext_0833b280
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833b280(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833db46(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0833b280(a0 & 0xffu, a1, a2, a3);
}
