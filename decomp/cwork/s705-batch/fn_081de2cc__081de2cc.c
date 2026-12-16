/*
 * fn_081de2cc — S705 CM4 image, flash 0x081DE2CC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_081de298
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08301a38
 *   .word 0x06011119  @ pool +0x18
 *   .word 0x083310c0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301a38(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de2cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081de298(a0, a1, a2, a3);
    uint32_t r3 = r0;
    uint32_t r1 = 0x06011119;
    r0 = 0x083310c0;
    uint32_t r2 = 1;
    return ext_08301a38(r0, r1, r2, r3);
}
