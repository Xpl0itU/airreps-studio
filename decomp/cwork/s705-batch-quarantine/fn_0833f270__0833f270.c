/*
 * fn_0833f270 — S705 CM4 image, flash 0x0833f270, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r1
 *   mov r5, lr
 *   movs r2, #0
 *   bl ext_0833f1a8
 *   str.w r5, [r4, #-0x8]
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f1a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833f270(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r5 = (uint32_t)(uintptr_t)__builtin_return_address(0);
    uint32_t r0 = ext_0833f1a8(a0, r4, 0, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 - 0x8) = r5;
    return r0;
}
