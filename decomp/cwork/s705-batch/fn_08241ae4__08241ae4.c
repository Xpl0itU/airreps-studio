/*
 * fn_08241ae4 — S705 CM4 image, flash 0x08241ae4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r3, [r4]
 *   cbnz r3, .L8241afc_08241ae4
 *   ldr r2, [pc, #0x14]
 *   str r2, [sp]
 *   ldr r0, [pc, #0x14]
 *   mov r2, r3
 *   movs r1, #0xa
 *   bl ext_08301fd8
 *   str r0, [r4]
 * .L8241afc_08241ae4:
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x1423a85c  @ pool +0x1c
 *   .word 0x08241c45  @ pool +0x20
 *   .word 0x0830ea67  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301fd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241ae4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a85c;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    if (r3 != 0) {
        goto L8241afc_08241ae4;
    }
    {
        uint32_t sp0 = 0x08241c45;
        uint32_t r0 = ext_08301fd8(0x0830ea67, 0xa, r3, r3);
        (void)sp0;
        *(uint32_t *)(uintptr_t)r4 = r0;
        return r0;
    }
L8241afc_08241ae4:
    return a0;
}
