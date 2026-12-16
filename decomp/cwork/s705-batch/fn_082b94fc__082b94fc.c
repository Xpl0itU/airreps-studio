/*
 * fn_082b94fc — S705 CM4 image, flash 0x082b94fc, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_08301ba8
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   movs r2, #1
 *   strb.w r4, [r3, #0xc0]
 *   strb.w r2, [r3, #0x251]
 *   pop {r4, pc}
 *   .word 0x142428e8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b94fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_08301ba8(a0, a1, a2, a3);
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142428e8u;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc0) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x251) = (uint8_t)r2;
    return r0;
}
