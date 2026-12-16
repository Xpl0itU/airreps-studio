/*
 * fn_08356d90 — S705 CM4 image, flash 0x08356d90, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   mov r1, r0
 *   ldrb.w r0, [r3, #-0x2]
 *   ldr r3, [pc, #0x10]
 *   add.w r0, r0, r0, lsl #1
 *   add.w r0, r3, r0, lsl #2
 *   bl ext_0833f270
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14245850  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f270(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356d90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    r3 = r3 + a0;
    uint32_t r1 = a0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 2);
    uint32_t r3_2 = 0x14245850u;
    r0 = r0 + (r0 << 1);
    r0 = r3_2 + (r0 << 2);
    (void)ext_0833f270(r0, r1, a2, r3_2);
    return 0;
}
