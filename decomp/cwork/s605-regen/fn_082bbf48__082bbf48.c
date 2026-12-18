/*
 * fn_082bbf48 — S605 CM4 image, flash 0x082BBF48, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [r6, #0xc0]
 *   strb.w r3, [r6, #0x244]
 *   ldr r3, [r7]
 *   ldrb r3, [r3, #5]
 *   str r3, [sp]
 *   movs r2, #0
 *   movs r3, #0x4b
 *   b ext_082bbf28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bbf28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bbf48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r6 = 0, r7 = 0;
    uint32_t sp = 0;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 0xc0);
    *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 0x244) = (uint8_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r7);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    *(uint32_t *)((uint8_t *)(uintptr_t)sp) = r3;
    r2 = 0;
    r3 = 0x4b;
    return ext_082bbf28(r0, r1, r2, r3);
}
