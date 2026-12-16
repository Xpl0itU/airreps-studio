/*
 * fn_0835b068 — S705 CM4 image, flash 0x0835b068, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0835ae5c
 *   pop.w {r3, lr}
 *   b.w ext_0835b028
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ae5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835b028(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835b068(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_0835ae5c(r0, r1, r2, r3);
    return ext_0835b028(r0, r1, r2, r3);
}
