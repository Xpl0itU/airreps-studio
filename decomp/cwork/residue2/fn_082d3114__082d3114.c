/*
 * fn_082d3114 — S865 CM4 image, flash 0x082d3114, 26 bytes.
 * Module: bt/dm2l/dm2l_core [bt/dm2l/dm2l_core]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   strb r3, [r0, #0xf]
 *   ldrb.w r3, [sp, #8]
 *   strb r3, [r0, #0x10]
 *   movs r4, #2
 *   movs r3, #0
 *   strb r4, [r0, #0xc]
 *   strb r1, [r0, #0xd]
 *   strb r2, [r0, #0xe]
 *   strb r3, [r0, #0x11]
 *   strb r3, [r0, #0x12]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d3114(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a3;
    uint32_t r4;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)r3;
    r3 = 0; /* ldrb.w r3, [sp, #8] — incoming stack argument, not in the signature */
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint8_t)r3;
    r4 = 2;
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x11) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x12) = (uint8_t)r3;
    return a0;
}
