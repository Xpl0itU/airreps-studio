/*
 * fn_0821edb2 — S705 CM4 image, flash 0x0821EDB2, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r3, [r5, #0xbc]
 *   b ext_0821edae
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821edae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821edb2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 0xbc);
    return ext_0821edae(a0, a1, a2, r3);
}
