/*
 * fn_0835e60c — S605 CM4 image, flash 0x0835E60C, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   str r0, [r2, r6]
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835e60c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0;

    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + r6) = a0;
    return a0;
}
