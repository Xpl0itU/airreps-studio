/*
 * fn_08334c10 — S705 CM4 image, flash 0x08334c10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   str r3, [r0]
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   str r3, [r0, #4]
 *   bx lr
 *   .word 0x1420b620  @ pool +0x10
 *   .word 0x1420b668  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08334c10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = *(uint32_t *)(uintptr_t)0x1420b620;
    *(uint32_t *)(uintptr_t)a0 = r3;
    r3 = *(uint32_t *)(uintptr_t)0x1420b668;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r3;
    return a0;
}
