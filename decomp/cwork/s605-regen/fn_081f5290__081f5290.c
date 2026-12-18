/*
 * fn_081f5290 — S605 CM4 image, flash 0x081F5290, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L81f529a_081f5290
 *   ldrh r0, [r3, #6]
 *   bx lr
 *   movw.w r0, #0xffff
 *   bx lr
 *   .word 0x142315c4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f5290(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x081f52a0;
    if (r3 != 0) {
        return *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 6);
    }
    return 0xffff;
}
