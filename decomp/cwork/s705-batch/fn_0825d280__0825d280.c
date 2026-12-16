/*
 * fn_0825d280 — S705 CM4 image, flash 0x0825d280, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldr r0, [r3, #0x20]
 *   b.w ext_08222314
 *   .word 0x1423af8c  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08222314(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825d280(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423af8c;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x20);
    return ext_08222314(r0, a1, a2, r3);
}
