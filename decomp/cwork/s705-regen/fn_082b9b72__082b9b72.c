/*
 * fn_082b9b72 — S705 CM4 image, flash 0x082B9B72, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r7]
 *   ldrb r3, [r3, #5]
 *   str r3, [sp]
 *   movs r2, #0
 *   movs r3, #1
 *   mov r1, r5
 *   mov r0, r8
 *   bl ext_082cf440
 *   movs r3, #4
 *   strb r3, [r5]
 *   movs r4, #1
 *   b ext_082b9a8e
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082b9a8e(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082cf440(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9b72(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t stack_slot;
    uintptr_t sp = (uintptr_t)&stack_slot;

    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)r7 + 0);
    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 5);
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0) = a3;
    a2 = 0;
    a3 = 1;
    a1 = r5;
    a0 = r8;
    a0 = ext_082cf440(a0, a1, a2, a3);
    a3 = 4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0) = (uint8_t)a3;
    r4 = 1;
    return ext_082b9a8e(a0, a1, a2, a3);
}
