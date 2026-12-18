/*
 * fn_08314be4 — S605 CM4 image, flash 0x08314BE4, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   ldrh r0, [r7, #0x1e]
 *   pop {r0, r1, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08314be4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t stack[8];

    stack[0] = r0;
    stack[1] = r1;
    stack[2] = r2;
    stack[3] = r3;
    stack[4] = r4;
    stack[5] = r5;
    stack[6] = r6;
    stack[7] = r7;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r7 + 0x1e);
    r0 = stack[0];
    r1 = stack[1];
    r3 = stack[2];
    r4 = stack[3];
    r5 = stack[4];
    r6 = stack[5];
    r7 = stack[6];
    return r0;
}
