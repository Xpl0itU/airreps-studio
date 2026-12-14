/*
 * fn_082786e0 — S865 CM4 image, flash 0x082786e0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   movs r3, #0
 *   strb r3, [r0, #0x19]
 *   str.w r3, [r2, #0x1b4]
 *   str.w r3, [r2, #0x1bc]
 *   bx lr
 *   .word 0x14241518  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082786e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14241518u; /* ldr r2, [pc, #0xc] — literal pool value */
    uint32_t r3 = 0;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x19) = (uint8_t)r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x1b4) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x1bc) = r3;
    return a0;
}
