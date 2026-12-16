/*
 * fn_081fa270 — S705 CM4 image, flash 0x081fa270, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   ldr r1, [pc, #0x1c]
 *   ldr r0, [pc, #0x20]
 *   movs r2, #0
 *   bl ext_08302348
 *   ldr r0, [r4, #0x24]
 *   bl ext_081fa224
 *   ldr r0, [r4, #0x28]
 *   pop.w {r4, lr}
 *   b.w ext_081fa224
 *   .word 0x14231c40  @ pool +0x20
 *   .word 0x06026db0  @ pool +0x24
 *   .word 0x08330af4  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa224(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fa270(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14231c40;
    uint32_t r1 = 0x06026db0;
    uint32_t r0 = 0x08330af4;
    uint32_t r2 = 0;
    r0 = ext_08302348(r0, r1, r2, a3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x24);
    r0 = ext_081fa224(r0, r1, r2, a3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28);
    return ext_081fa224(r0, r1, r2, a3);
}
