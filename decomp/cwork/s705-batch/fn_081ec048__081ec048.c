/*
 * fn_081ec048 — S705 CM4 image, flash 0x081ec048, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   ldr r1, [pc, #0x18]
 *   add r2, sp, #4
 *   bl ext_081e2b8c
 *   cbnz r0, .L81ec05c_081ec048
 *   ldr r0, [sp, #4]
 * .L81ec056_081ec048:
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 * .L81ec05c_081ec048:
 *   mov.w r0, #-1
 *   b .L81ec056_081ec048
 *   .word 0x083064ae  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ec048(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp4 = a1;
    uint32_t r0 = ext_081e2b8c(a0, 0x083064ae, (uint32_t)(uintptr_t)&sp4, a3);
    if (r0 != 0) {
        return 0xffffffffu;
    }
    return sp4;
}
