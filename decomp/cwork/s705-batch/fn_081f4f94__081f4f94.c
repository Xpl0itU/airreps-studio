/*
 * fn_081f4f94 — S705 CM4 image, flash 0x081f4f94, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cmp r0, #1
 *   mov r4, r1
 *   it ne
 *   movne r0, #0
 *   bl ext_0822ad18
 *   movs r3, #0
 *   strb r3, [r4]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ad18(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f4f94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = a0;
    if (r0 != 1) {
        r0 = 0;
    }
    r0 = ext_0822ad18(r0, a1, a2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4) = 0;
    return r0;
}
