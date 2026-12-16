/*
 * fn_08240400 — S705 CM4 image, flash 0x08240400, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r3]
 *   cmp r2, r0
 *   bne .L8240416_08240400
 *   movs r3, #0
 *   str r3, [sp]
 *   ldr r4, [r2, #0x10]
 *   mov r1, r3
 *   movs r2, #4
 *   blx r4
 * .L8240416_08240400:
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x1423a3d0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08240400(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x1423a3d0u;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    if (r2 == r0) {
        r3 = 0;
        uint32_t sp0 = r3;
        uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x10);
        uint32_t r1 = r3;
        r2 = 4;
        r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r4)(r0, r1, r2, r3);
        (void)sp0;
    }
    return r0;
}
