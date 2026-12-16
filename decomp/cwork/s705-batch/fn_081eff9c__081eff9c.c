/*
 * fn_081eff9c — S705 CM4 image, flash 0x081EFF9C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [r3]
 *   cbz r0, .L81effaa_081eff9c
 *   ldrb r0, [r0, #1]
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 * .L81effaa_081eff9c:
 *   bx lr
 *   .word 0x142311d8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081eff9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142311d8;
    if (r0 == 0) {
        return r0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    uint32_t r3 = r0 - 1;
    uint32_t c = (r3 == 0) ? 1u : 0u;
    r0 = (0u - r3) + r3 + c;
    return r0;
}
