/*
 * fn_081d0528 — S705 CM4 image, flash 0x081d0528, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r0, .L81d0532_081d0528
 *   ldr r3, [pc, #0xc]
 *   str r1, [r3]
 * .L81d052e_081d0528:
 *   mov r0, r1
 *   bx lr
 * .L81d0532_081d0528:
 *   mov.w r1, #-1
 *   b .L81d052e_081d0528
 *   .word 0x0428fcdc  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d0528(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return 0xffffffffu;
    }
    *(uint32_t *)(uintptr_t)0x0428fcdc = a1;
    return a1;
}
