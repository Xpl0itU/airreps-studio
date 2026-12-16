/*
 * fn_08353538 — S705 CM4 image, flash 0x08353538, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_083534a4
 *   ldr r2, [pc, #0x10]
 *   movs r3, #0xff
 *   str r3, [r2, #0x1c]
 *   movs r3, #0
 *   str r3, [r2, #0x14]
 *   ldr r2, [pc, #8]
 *   str r3, [r2]
 *   str r3, [r2, #4]
 *   pop {r3, pc}
 *   .word 0x0402445c  @ pool +0x18
 *   .word 0xb0010700  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083534a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08353538(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_083534a4(a0, a1, a2, a3);
    a2 = 0x0402445c;
    a3 = 0xff;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x1c) = a3;
    a3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x14) = a3;
    a2 = 0xb0010700;
    *(uint32_t *)(uintptr_t)a2 = a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = a3;
    return a0;
}
