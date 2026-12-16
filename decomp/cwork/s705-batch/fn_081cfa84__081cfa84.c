/*
 * fn_081cfa84 — S705 CM4 image, flash 0x081cfa84, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   cmp r0, r3
 *   bne .L81cfa96_081cfa84
 *   movs r0, #0
 *   bl ext_081cfdb0
 *   movs r0, #0
 *   .L81cfa94_081cfa84:
 *   pop {r3, pc}
 *   .L81cfa96_081cfa84:
 *   mov.w r0, #-1
 *   b .L81cfa94_081cfa84
 *   .word 0xdeadcafe  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cfdb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cfa84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xdeadcafeu;
    uint32_t r0;
    if (a0 != r3) {
        goto L81cfa96_081cfa84;
    }
    r0 = 0;
    r0 = ext_081cfdb0(0, a1, a2, r3);
    r0 = 0;
L81cfa94_081cfa84:
    return r0;
L81cfa96_081cfa84:
    r0 = 0xFFFFFFFFu;
    goto L81cfa94_081cfa84;
}
