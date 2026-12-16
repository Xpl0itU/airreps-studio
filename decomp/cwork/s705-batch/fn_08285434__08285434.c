/*
 * fn_08285434 — S705 CM4 image, flash 0x08285434, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r0, [r1, #2]
 *   cbnz r0, .L828543e_08285434
 *   ldrb r3, [r1]
 *   strb r3, [r2]
 *   bx lr
 * .L828543e_08285434:
 *   ldr r0, [pc, #4]
 *   bx lr
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08285434(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
    if (r0 != 0) {
        return 0x03fffff1U;
    }
    *(uint8_t *)(uintptr_t)a2 = *(uint8_t *)(uintptr_t)a1;
    return 0;
}
