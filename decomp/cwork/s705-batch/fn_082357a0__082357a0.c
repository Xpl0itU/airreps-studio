/*
 * fn_082357a0 — S705 CM4 image, flash 0x082357a0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   movs r4, #0
 *   mov.w r2, #0x100
 *   strh r2, [r3, #6]
 *   ldr r0, [r3]
 *   strb r4, [r3, #8]
 *   mov.w r2, #0x1c00
 *   mov r1, r4
 *   bl ext_08262838
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x142358ec  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082357a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r3 = 0x142358ec;
    uint32_t r2 = 0x100;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 6) = (uint16_t)r2;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r4;
    r2 = 0x1c00;
    uint32_t r1 = r4;
    (void)ext_08262838(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
