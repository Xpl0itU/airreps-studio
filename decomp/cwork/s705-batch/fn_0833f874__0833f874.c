/*
 * fn_0833f874 — S705 CM4 image, flash 0x0833f874, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movs r2, #1
 *   str.w r2, [r3, #0x66c]
 *   movs r2, #0
 *   ldr.w r0, [r3, #0x670]
 *   str.w r2, [r3, #0x66c]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833f874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000;
    uint32_t r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x66c) = r2;
    r2 = 0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x670);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x66c) = r2;
    return r0;
}
