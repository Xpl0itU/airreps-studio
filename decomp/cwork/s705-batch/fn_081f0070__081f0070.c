/*
 * fn_081f0070 — S705 CM4 image, flash 0x081F0070, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   cbz r3, .L81f008a_081f0070
 *   ldrb r1, [r3, #5]
 *   cmp r1, r0
 *   beq .L81f008a_081f0070
 *   subs r2, r0, #1
 *   uxtb r2, r2
 *   cmp r2, #0xfd
 *   ite hi
 *   strbhi r0, [r3, #4]
 *   strbls r1, [r3, #4]
 *   strb r0, [r3, #5]
 * .L81f008a_081f0070:
 *   bx lr
 *   .word 0x142311d8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f0070(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142311d8;
    if (r3 == 0) {
        return a0;
    }
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    if (r1 == a0) {
        return a0;
    }
    uint32_t r2 = (uint8_t)(a0 - 1);
    if (r2 > 0xfd) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)a0;
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)r1;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5) = (uint8_t)a0;
    return a0;
}
