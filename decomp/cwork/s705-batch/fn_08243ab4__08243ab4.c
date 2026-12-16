/*
 * fn_08243ab4 — S705 CM4 image, flash 0x08243ab4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0
 *   strb r2, [r3, #0xb]
 *   b.w ext_08243a40
 *   .word 0x1423a8c0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08243a40(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08243ab4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423a8c0u;
    uint32_t r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xb) = 0;
    return ext_08243a40(a0, a1, r2, r3);
}
