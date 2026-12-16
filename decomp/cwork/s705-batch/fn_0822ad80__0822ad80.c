/*
 * fn_0822ad80 — S705 CM4 image, flash 0x0822ad80, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L822ad94_0822ad80
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3, #4]
 *   ubfx.w r3, r3, #0, #9
 *   cbnz r3, .L822ad96_0822ad80
 *   bl ext_08302778
 *   .L822ad92_0822ad80:
 *   uxth r0, r0
 *   .L822ad94_0822ad80:
 *   pop {r3, pc}
 *   .L822ad96_0822ad80:
 *   bl ext_083026c8
 *   b .L822ad92_0822ad80
 *   .word 0xe000ed00  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083026c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302778(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822ad80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    if (a0 == 0)
        return a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0xe000ed00u + 4);
    r3 &= 0x1ffu;
    if (r3 != 0)
        r0 = ext_083026c8(a0, a1, a2, a3);
    else
        r0 = ext_08302778(a0, a1, a2, a3);
    return r0 & 0xffffu;
}
