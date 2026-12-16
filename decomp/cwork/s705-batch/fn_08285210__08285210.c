/*
 * fn_08285210 — S705 CM4 image, flash 0x08285210, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r1, #2]
 *   cmp r3, #1
 *   push {r4, lr}
 *   mov r4, r2
 *   bne .L828522a_08285210
 *   ldrb r3, [r1]
 *   strb r3, [r2]
 *   ldr r0, [r1, #0x10]
 *   bl ext_082fd80c
 *   strb r0, [r4, #4]
 *   movs r0, #0
 * .L8285228_08285210:
 *   pop {r4, pc}
 * .L828522a_08285210:
 *   ldr r0, [pc, #4]
 *   b .L8285228_08285210
 *   .word 0x03fffff1  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082fd80c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08285210(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
    uint32_t r4 = a2;
    if (r3 != 1) {
        return 0x03fffff1U;
    }
    r3 = *(uint8_t *)(uintptr_t)a1;
    *(uint8_t *)(uintptr_t)a2 = (uint8_t)r3;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x10);
    r0 = ext_082fd80c(r0, a1, a2, r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 4) = (uint8_t)r0;
    return 0;
}
