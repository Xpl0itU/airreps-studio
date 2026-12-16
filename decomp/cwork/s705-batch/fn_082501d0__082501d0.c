/*
 * fn_082501d0 — S705 CM4 image, flash 0x082501d0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrb r2, [r3]
 *   b.w ext_08250094
 *   .word 0x1423ab66  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08250094(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082501d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ab66;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    return ext_08250094(a0, a1, r2, r3);
}
