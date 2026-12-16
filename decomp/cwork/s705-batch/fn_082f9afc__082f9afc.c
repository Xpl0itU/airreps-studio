/*
 * fn_082f9afc — S705 CM4 image, flash 0x082f9afc, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   bl ext_082f5468
 *   ldr r3, [pc, #0x10]
 *   ldrh r0, [r3, #4]
 *   str r0, [sp, #4]
 *   bl ext_082f5490
 *   ldr r0, [sp, #4]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   b.w ext_082f8cc8
 *   .word 0x14246bc0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f5468(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f5490(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f8cc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f9afc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack[3] = {0, 0, 0};
    (void)ext_082f5468(a0, a1, a2, a3);
    uint32_t r3 = 0x14246bc0;
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)0x14246bc0 + 4);
    stack[1] = r0;
    (void)ext_082f5490(r0, a1, a2, r3);
    r0 = stack[1];
    return r0;
    return ext_082f8cc8(r0, a1, a2, r3);
}
