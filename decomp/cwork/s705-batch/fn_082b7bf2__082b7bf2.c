/*
 * fn_082b7bf2 — S705 CM4 image, flash 0x082b7bf2, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r0, #1
 *   strb.w r0, [r1, #0x80]
 *   b.w ext_082b7b18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b7b18(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b7bf2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x80) = (uint8_t)r0;
    return ext_082b7b18(r0, r1, a2, a3);
}
