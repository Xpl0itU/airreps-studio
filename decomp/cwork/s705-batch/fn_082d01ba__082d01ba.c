/*
 * fn_082d01ba — S705 CM4 image, flash 0x082d01ba, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r0, #4]
 *   bfc.w r3, #1, #1
 *   strb r3, [r0, #4]
 *   bl ext_082d0088
 *   pop.w {r3, lr}
 *   b.w ext_082d0150
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d0088(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d01ba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x4);
    r3 &= ~(1u << 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x4) = (uint8_t)r3;
    r0 = ext_082d0088(a0, a1, a2, r3);
    return ext_082d0150(r0, a1, a2, r3);
}
