/*
 * fn_0825b108 — S705 CM4 image, flash 0x0825b108, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   cbz r3, .L825b11a_0825b108
 *   ldrb r2, [r3, #7]
 *   cmp r2, r0
 *   beq .L825b11a_0825b108
 *   strb r0, [r3, #7]
 *   b.w ext_08258d9c
 * .L825b11a_0825b108:
 *   bx lr
 *   .word 0x1423aec0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08258d9c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b108(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aec0;
    if (r3 == 0) {
        return a0;
    }
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7);
    if (r2 == a0) {
        return a0;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = (uint8_t)a0;
    return ext_08258d9c(a0, a1, r2, r3);
}
