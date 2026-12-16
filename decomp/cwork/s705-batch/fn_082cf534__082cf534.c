/*
 * fn_082cf534 — S705 CM4 image, flash 0x082cf534, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r1
 *   ldr r1, [pc, #0x14]
 *   ldrb r1, [r1, r2]
 *   adds r1, #2
 *   add.w r1, r0, r1, lsl #3
 *   mov r0, r3
 *   bl ext_082cf518
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 *   .word 0x08328669  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf518(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf534(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint32_t r1;
    uint32_t r0;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)0x08328669 + a2);
    r1 = r1 + 2;
    r1 = a0 + (r1 << 3);
    r0 = r3;
    r0 = ext_082cf518(r0, r1, a2, r3);
    return (r0 != 0) ? 1u : 0u;
}
