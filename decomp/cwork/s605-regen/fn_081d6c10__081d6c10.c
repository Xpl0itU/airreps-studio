/*
 * fn_081d6c10 — S605 CM4 image, flash 0x081D6C10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r2, [r3, #0x10]
 *   str r2, [r0]
 *   ldrb r3, [r3]
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 *   .word 0x040243d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d6c10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x040243d4;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x10);

    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x0) = r2;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x0);
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x0) = r3;
    return 0;
}
