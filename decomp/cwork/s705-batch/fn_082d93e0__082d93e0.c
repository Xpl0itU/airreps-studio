/*
 * fn_082d93e0 — S705 CM4 image, flash 0x082d93e0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r3, [r3, #0xb5c]
 *   cbz r3, .L82d93f6_082d93e0
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   ldrh r3, [r3, #0x30]
 *   movs r2, #1
 *   mov r0, r2
 *   b.w ext_081fd324
 * .L82d93f6_082d93e0:
 *   bx lr
 *   .word 0x04026c30  @ pool +0x18
 *   .word 0x14245812  @ pool +0x1c
 *   .word 0x060ce166  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d93e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04026c30;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xb5c);
    if (r3 == 0) {
        return a0;
    }
    r3 = 0x14245812;
    uint32_t r1 = 0x060ce166;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x30);
    uint32_t r2 = 1;
    uint32_t r0 = r2;
    return ext_081fd324(r0, r1, r2, r3);
}
