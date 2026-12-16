/*
 * fn_08294d98 — S705 CM4 image, flash 0x08294d98, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08302728
 *   ldrb r3, [r0]
 *   ldr r2, [pc, #0xc]
 *   movs r1, #0xc
 *   subs r3, #0x30
 *   mla.w r3, r1, r3, r2
 *   ldrb r0, [r3, #8]
 *   pop {r3, pc}
 *   .word 0x142415d0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294d98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08302728(a0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)(uintptr_t)r0;
    uint32_t r2 = 0x142415d0;
    uint32_t r1 = 0xc;
    r3 = r3 - 0x30;
    r3 = r1 * r3 + r2;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    return r0;
}
