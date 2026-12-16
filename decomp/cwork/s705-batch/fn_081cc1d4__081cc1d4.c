/*
 * fn_081cc1d4 — S705 CM4 image, flash 0x081cc1d4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   str r3, [r0, #0x48]
 *   movs r3, #1
 *   strb.w r3, [r0, #0x20]
 *   movs r3, #3
 *   strb r3, [r0, #0x19]
 *   strb r3, [r0, #0xf]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc1d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x48) = r3;
    r3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x20) = (uint8_t)r3;
    r3 = 3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x19) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)r3;
    return a0;
}
