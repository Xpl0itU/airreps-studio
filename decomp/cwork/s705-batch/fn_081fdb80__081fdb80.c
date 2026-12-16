/*
 * fn_081fdb80 — S705 CM4 image, flash 0x081fdb80, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08302348
 *   ldr r2, [pc, #0x14]
 *   ldrb r3, [r2]
 *   lsls r1, r3, #0x19
 *   itt mi
 *   bicmi.w r3, r3, #0x40
 *   strbmi r3, [r2]
 *   pop {r3, pc}
 *   .word 0x0605dd38  @ pool +0x1c
 *   .word 0x083309f8  @ pool +0x20
 *   .word 0x14232278  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdb80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0605dd38u;
    uint32_t r0 = 0x083309f8u;
    uint32_t r2 = 0;
    r0 = ext_08302348(r0, r1, r2, a3);
    r2 = 0x14232278u;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2);
    r1 = r3 << 0x19;
    if ((int32_t)r1 < 0) {
        r3 = r3 & ~0x40u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r2) = (uint8_t)r3;
    }
    return r0;
}
