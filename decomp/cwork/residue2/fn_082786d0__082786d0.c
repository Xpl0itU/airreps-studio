/*
 * fn_082786d0 — S865 CM4 image, flash 0x082786d0, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr.w r3, [r3, #0x1b0]
 *   ldrb r2, [r3, #1]
 *   b.w ext_08277e78
 *   .word 0x14241518  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08277e78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082786d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241518u; /* ldr r3, [pc, #8] — literal pool value */
    uint32_t r2;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1b0);
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    return ext_08277e78(a0, a1, r2, r3);
}
