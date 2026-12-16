/*
 * fn_0833f3f0 — S705 CM4 image, flash 0x0833f3f0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L833f402_0833f3f0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movw.w r2, #0x454
 *   bl ext_0835ebb0
 * .L833f402_0833f3f0:
 *   ldrb r0, [r4, #8]
 *   pop {r4, pc}
 *   .word 0x08326813  @ pool +0x18
 *   .word 0x0832677d  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ebb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833f3f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 == 0) {
        (void)ext_0835ebb0(0x0832677d, 0x08326813, 0x454, a3);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 8);
}
