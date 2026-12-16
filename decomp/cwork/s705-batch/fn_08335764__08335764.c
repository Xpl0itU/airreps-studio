/*
 * fn_08335764 — S705 CM4 image, flash 0x08335764, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add.w r3, r0, #8
 *   mov.w r2, #-1
 *   strd.w r2, r3, [r0, #8]
 *   str r3, [r0, #4]
 *   str r3, [r0, #0x10]
 *   movs r3, #0
 *   str r3, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08335764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 8;
    uint32_t r2 = 0xffffffffu;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r3;
    r3 = 0;
    *(uint32_t *)(uintptr_t)a0 = r3;
    return a0;
}
