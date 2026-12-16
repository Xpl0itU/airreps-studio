/*
 * fn_081fd9b0 — S705 CM4 image, flash 0x081fd9b0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   str r3, [r0]
 *   ldr r3, [pc, #8]
 *   ldrb r0, [r3]
 *   bx lr
 *   .word 0x14232144  @ pool +0xc
 *   .word 0x1423216c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fd9b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14232144u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0) = r3;
    r3 = 0x1423216cu;
    return *(uint8_t *)((uint8_t *)(uintptr_t)r3);
}
