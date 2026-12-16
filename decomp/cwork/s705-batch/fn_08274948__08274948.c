/*
 * fn_08274948 — S705 CM4 image, flash 0x08274948, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr.w r3, [r3, #0x1b0]
 *   ldrb r2, [r3, #1]
 *   b.w ext_082740f0
 *   .word 0x14241034  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082740f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274948(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241034;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1b0);
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    return ext_082740f0(a0, a1, r2, r3);
}
