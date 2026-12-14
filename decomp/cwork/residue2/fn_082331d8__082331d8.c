/*
 * fn_082331d8 — S865 CM4 image, flash 0x082331d8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [sp]
 *   movs r2, #0
 *   str r2, [r3]
 *   str r2, [r1]
 *   str r2, [r3, #4]
 *   str r2, [r1, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082331d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t arg4 = 0; /* ldr r1, [sp] — incoming stack argument, not in the signature */
    uint32_t r1 = arg4;
    uint32_t r2 = 0;

    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 4) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 4) = r2;
    return a0;
}
