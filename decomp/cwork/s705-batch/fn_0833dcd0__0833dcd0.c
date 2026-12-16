/*
 * fn_0833dcd0 — S705 CM4 image, flash 0x0833dcd0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0835e4c0
 *   bl ext_0835e7f0
 *   pop.w {r3, lr}
 *   ldr r0, [r0]
 *   b.w ext_0833e420
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833e420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e4c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e7f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833dcd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0835e4c0(a0, a1, a2, a3);
    r0 = ext_0835e7f0(r0, a1, a2, a3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    return ext_0833e420(r0, a1, a2, a3);
}
