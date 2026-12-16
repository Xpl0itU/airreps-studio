/*
 * fn_082c8380 — S705 CM4 image, flash 0x082c8380, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   str r3, [r0, #0xc]
 *   movs r3, #0
 *   strd.w r3, r3, [r0]
 *   strb r3, [r0, #8]
 *   bx lr
 *   .word 0x082c8289  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c8380(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x082c8289u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    r3 = 0;
    *(uint32_t *)(uintptr_t)a0 = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint8_t)r3;
    return a0;
}
