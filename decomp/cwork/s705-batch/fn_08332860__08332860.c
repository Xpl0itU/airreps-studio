/*
 * fn_08332860 — S705 CM4 image, flash 0x08332860, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r3, [r0, #0xb0]
 *   movs r2, #1
 *   ldrb r1, [r3, #1]
 *   b.w ext_08332830
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08332830(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08332860(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1, r2, r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0xb0);
    r2 = 1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    return ext_08332830(r0, r1, r2, r3);
}
