/*
 * fn_0834c522 — S605 CM4 image, flash 0x0834C522, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   strb.w r3, [r5, #0x30e]
 *   movs r3, #0
 *   strb.w r3, [r5, #0x311]
 *   b ext_0834c03c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834c03c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834c522(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x30e) = (uint8_t)r3;
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x311) = (uint8_t)r3;
    return ext_0834c03c(a0, a1, a2, r3);
}
