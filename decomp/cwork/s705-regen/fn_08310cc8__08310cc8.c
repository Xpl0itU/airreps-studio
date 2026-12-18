/*
 * fn_08310cc8 — S705 CM4 image, flash 0x08310CC8, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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

uint32_t fn_08310cc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t s0 = r0;
    uint32_t s1 = r1;
    uint32_t s2 = r2;
    uint32_t s3 = r3;
    uint32_t s4 = r4;
    uint32_t s5 = r5;
    uint32_t s6 = r6;
    uint32_t s7 = r7;

    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r7 + 0x1e);

    r0 = s0;
    r1 = s1;
    r3 = s2;
    r4 = s3;
    r5 = s4;
    r6 = s5;
    r7 = s6;
    (void)r1;
    (void)r2;
    (void)r3;
    (void)r4;
    (void)r5;
    (void)r6;
    (void)r7;
    return r0;
}
