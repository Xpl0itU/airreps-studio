/*
 * fn_082038b4 — S605 CM4 image, flash 0x082038B4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   str r0, [sp]
 *   mov r4, r0
 *   ldrb r3, [r5]
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #2
 *   bl ext_08305298
 *   strb r4, [r5]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082038b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t sp = 0;
    r5 = 0x08334b78;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0) = a0;
    r4 = a0;
    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0);
    a1 = 0x14232339;
    a0 = 0x06062ee4;
    a2 = 2;
    a0 = ext_08305298(a0, a1, a2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0) = r4;
    sp += 0xc;
    return a0;
}
