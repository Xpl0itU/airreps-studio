/*
 * fn_0822a538 — S705 CM4 image, flash 0x0822a538, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldr r3, [r4, #4]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldr r0, [r4, #4]
 *   pop {r4, pc}
 *   .word 0x14235680  @ pool +0x14
 *   .word 0x06090af1  @ pool +0x18
 *   .word 0x083306b0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822a538(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14235680u;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    (void)ext_08302348(0x083306b0u, 0x06090af1u, 1, r3);
    return *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
}
