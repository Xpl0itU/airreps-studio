/*
 * fn_08241d24 — S705 CM4 image, flash 0x08241d24, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082423b0
 *   cbnz r0, .L8241d3a_08241d24
 *   ldr r3, [pc, #0xc]
 *   movs r0, #1
 *   strh r0, [r3]
 *   pop.w {r3, lr}
 *   b.w ext_08241bf4
 * .L8241d3a_08241d24:
 *   pop {r3, pc}
 *   .word 0x1423a86a  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08241bf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082423b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241d24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082423b0(a0, a1, a2, a3);
    if (r0 != 0) {
        return r0;
    }
    *(uint16_t *)(uintptr_t)0x1423a86a = 1;
    return ext_08241bf4(1, a1, a2, a3);
}
