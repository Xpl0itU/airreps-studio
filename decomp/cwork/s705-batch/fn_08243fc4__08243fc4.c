/*
 * fn_08243fc4 — S705 CM4 image, flash 0x08243fc4, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   strb r0, [r3, #0x14]
 *   bx lr
 *   .word 0x1423a8c0  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08243fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423a8c0u;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = (uint8_t)a0;
    return a0;
}
