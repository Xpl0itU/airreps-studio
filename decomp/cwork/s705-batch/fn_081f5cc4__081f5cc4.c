/*
 * fn_081f5cc4 — S705 CM4 image, flash 0x081f5cc4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov r0, r1
 *   bl ext_081f7414
 *   cbz r4, .L81f5cd8_081f5cc4
 *   cbz r0, .L81f5cd6_081f5cc4
 *   ldrb r3, [r0, #1]
 *   adds r0, r4, r3
 *   .L81f5cd6_081f5cc4:
 *   pop {r4, pc}
 *   .L81f5cd8_081f5cc4:
 *   mov r0, r4
 *   b .L81f5cd6_081f5cc4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f7414(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f5cc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081f7414(a1, a1, a2, a3);
    if (r4 == 0) {
        return r4;
    }
    if (r0 == 0) {
        return r0;
    }
    r0 = r4 + *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    return r0;
}
