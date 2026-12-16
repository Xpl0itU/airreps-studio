/*
 * fn_08297846 — S705 CM4 image, flash 0x08297846, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0xc
 *   strh r3, [r2]
 *   strb r0, [r2, #0xa]
 *   strb r1, [r2, #0xb]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08297846(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint16_t *)(uintptr_t)a2 = 0xc;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xa) = (uint8_t)a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xb) = (uint8_t)a1;
    return a0;
}
