/*
 * fn_082cbd0c — S705 CM4 image, flash 0x082CBD0C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   .L82cbd10_082cbd0c:
 *   mov r0, r4
 *   bl ext_083019e8
 *   cbnz r0, .L82cbd1a_082cbd0c
 *   pop {r4, pc}
 *   .L82cbd1a_082cbd0c:
 *   bl ext_08301ba8
 *   b .L82cbd10_082cbd0c
 *   .word 0x14242a3c
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_083019e8(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cbd0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r0 = a0;

    r4 = 0x14242a3c;
L82cbd10_082cbd0c:
    r0 = r4;
    r0 = ext_083019e8(r0, a1, a2, a3);
    if (r0 != 0) {
        goto L82cbd1a_082cbd0c;
    }
    return r0;
L82cbd1a_082cbd0c:
    r0 = ext_08301ba8(r0, a1, a2, a3);
    goto L82cbd10_082cbd0c;
}
