/*
 * fn_08233de4 — S605 CM4 image, flash 0x08233de4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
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

uint32_t fn_08233de4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uintptr_t sp = 0;
    a1 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0);
    a2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0) = a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 4) = a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = a2;
    return a0;
}
