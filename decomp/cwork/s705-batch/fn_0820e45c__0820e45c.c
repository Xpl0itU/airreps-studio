/*
 * fn_0820e45c — S705 CM4 image, flash 0x0820e45c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0821a1d0
 *   ldrh r0, [r0, #4]
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a1d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e45c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = ext_0821a1d0(a0, a1, a2, a3);
    return *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
}
