/*
 * fn_0833b3ae — S705 CM4 image, flash 0x0833b3ae, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r5, r0
 *   mov r4, r1
 *   mov r6, r2
 *   orrs r4, r6
 *   bl ext_0833b398
 *   movw.w r3, #0x301
 *   str r4, [r5, #8]
 *   str r3, [r5]
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833b398(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833b3ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r4 = a1;
    uint32_t r6 = a2;
    r4 = r4 | r6;
    uint32_t r0 = ext_0833b398(a0, a1, a2, a3);
    uint32_t r3 = 0x301;
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 8) = r4;
    *(uint32_t *)(uintptr_t)r5 = r3;
    return r0;
}
