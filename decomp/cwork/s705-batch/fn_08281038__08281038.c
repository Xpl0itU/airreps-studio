/*
 * fn_08281038 — S705 CM4 image, flash 0x08281038, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0827f548
 *   ldr r3, [pc, #0x10]
 *   movs r2, #1
 *   strb.w r2, [r3, #0x134]
 *   bl ext_0827f564
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14241034  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827f548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281038(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0827f548(a0, a1, a2, a3);
    uint32_t r3 = 0x14241034;
    uint32_t r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x134) = (uint8_t)r2;
    (void)ext_0827f564(r0, a1, r2, r3);
    return 0;
}
