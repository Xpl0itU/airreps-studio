/*
 * fn_082444c4 — S705 CM4 image, flash 0x082444c4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldrb r3, [r4, #1]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldrb r0, [r4, #1]
 *   pop {r4, pc}
 *   .word 0x1423a8f4  @ pool +0x14
 *   .word 0x060a2061  @ pool +0x18
 *   .word 0x08330db0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082444c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a8f4u;
    uint32_t r1 = 0x060a2061u;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1);
    uint32_t r0 = 0x08330db0u;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    return *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1);
}
