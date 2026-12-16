/*
 * fn_082dc3fc — S705 CM4 image, flash 0x082dc3fc, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldrb.w r3, [r3, #0x154]
 *   cbz r3, .L82dc40e_082dc3fc
 *   str r0, [sp, #4]
 *   bl ext_082dc06c
 *   ldr r0, [sp, #4]
 *   .L82dc40e_082dc3fc:
 *   movs r1, #0
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_083017d8
 *   .word 0x04025b98  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082dc06c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083017d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082dc3fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t saved;

    r3 = 0x04025b98u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x154);
    if (r3 == 0) {
        goto L82dc40e_082dc3fc;
    }
    saved = r0;
    r0 = ext_082dc06c(r0, r1, r2, r3);
    r0 = saved;
L82dc40e_082dc3fc:
    r1 = 0;
    return ext_083017d8(r0, r1, r2, r3);
}
