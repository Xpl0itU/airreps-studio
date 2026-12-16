/*
 * fn_082361a0 — S705 CM4 image, flash 0x082361a0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, lr}
 *   ldr r4, [sp, #0x18]
 *   ldrb r4, [r4]
 *   strd.w r0, r1, [sp]
 *   strd.w r2, r4, [sp, #8]
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #5
 *   bl ext_08302348
 *   add sp, #0x10
 *   pop {r4, pc}
 *   .word 0x06099474  @ pool +0x1c
 *   .word 0x083309a4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082361a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp[8] = { a0, a1, a2, a3, 0, 0, 0, 0 };
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0x18);
    r4 = *(uint8_t *)(uintptr_t)r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 4) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 8) = a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 12) = r4;
    return ext_08302348(0x083309a4u, 0x06099474u, 5, a3);
}
