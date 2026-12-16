/*
 * fn_081ece5c — S705 CM4 image, flash 0x081ece5c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081ecbe4
 *   pop.w {r3, lr}
 *   b.w ext_081ec048
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec048(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ecbe4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ece5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081ecbe4(a0, a1, a2, a3);
    return ext_081ec048(r0, a1, a2, a3);
}
