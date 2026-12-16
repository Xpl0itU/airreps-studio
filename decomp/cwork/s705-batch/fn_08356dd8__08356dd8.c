/*
 * fn_08356dd8 — S705 CM4 image, flash 0x08356dd8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r0, #8]
 *   tst.w r3, #0xfd
 *   ite eq
 *   moveq r3, #2
 *   movne r3, #1
 *   mov r1, r0
 *   strb r3, [r0, #0xc]
 *   ldr r0, [pc, #8]
 *   bl ext_0833f270
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14245988  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f270(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356dd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    if ((r3 & 0xfd) == 0) {
        r3 = 2;
    } else {
        r3 = 1;
    }
    uint32_t r1 = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r3;
    uint32_t r0 = 0x14245988u;
    (void)ext_0833f270(r0, r1, a2, r3);
    return 0;
}
