/*
 * fn_081d9cb4 — S705 CM4 image, flash 0x081d9cb4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   movw.w r3, #0xfe6c
 *   str r0, [r2, r3]
 *   movs r0, #0
 *   bx lr
 *   .word 0x0424a3c0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d9cb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r2, r3;
    r2 = 0x0424a3c0;
    r3 = 0xfe6c;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + r3) = r0;
    r0 = 0;
    return r0;
}
