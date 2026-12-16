/*
 * fn_0823358c — S705 CM4 image, flash 0x0823358c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08233554
 *   pop.w {r3, lr}
 *   b.w ext_082331c6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082331c6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08233554(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823358c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08233554(a0, a1, a2, a3);
    return ext_082331c6(r0, a1, a2, a3);
}
