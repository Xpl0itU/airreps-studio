/*
 * fn_081f2b44 — S705 CM4 image, flash 0x081F2B44, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r1
 *   mov r4, r1
 *   movs r2, #2
 *   ldrh r1, [r0, #4]
 *   movs r0, #0x5b
 *   bl ext_081f4204
 *   ldr r3, [pc, #8]
 *   strb r4, [r3]
 *   cbz r0, .L81f2b5e_081f2b44
 *   movs r3, #0xff
 *   strb r3, [r0]
 * .L81f2b5e_081f2b44:
 *   pop {r4, pc}
 *   .word 0x142311f0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4204(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f2b44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = ext_081f4204(0x5b, r1, 2, a1);
    *(uint8_t *)(uintptr_t)0x142311f0 = (uint8_t)a1;
    if (r0 != 0) {
        *(uint8_t *)(uintptr_t)r0 = 0xff;
    }
    return r0;
}
