/*
 * fn_08221da8 — S705 CM4 image, flash 0x08221da8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   ldr r1, [pc, #0x1c]
 *   ldrb r3, [r4, #0x1d]
 *   str r3, [sp]
 *   ldr r3, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   ldrb.w r3, [r3, #0x27]
 *   movs r2, #2
 *   bl ext_08302348
 *   ldrb r0, [r4, #0x1d]
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x14234bd2  @ pool +0x20
 *   .word 0x060857b8  @ pool +0x24
 *   .word 0x14234ba2  @ pool +0x28
 *   .word 0x08330a30  @ pool +0x2c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221da8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14234bd2;
    uint32_t r1 = 0x060857b8;
    uint32_t r3 = *(uint8_t *)(uintptr_t)(r4 + 0x1d);
    uint32_t sp0 = r3;
    (void)sp0;
    uint32_t r3p = 0x14234ba2;
    uint32_t r3b = *(uint8_t *)(uintptr_t)(r3p + 0x27);
    (void)ext_08302348(0x08330a30, r1, 2, r3b);
    return *(uint8_t *)(uintptr_t)(r4 + 0x1d);
}
