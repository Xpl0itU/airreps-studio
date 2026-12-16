/*
 * fn_082219bc — S705 CM4 image, flash 0x082219bc, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   mov r1, r0
 *   str r0, [sp, #4]
 *   movs r0, #1
 *   bl ext_0821e618
 *   ldr r1, [sp, #4]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #6
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_08301508
 *   .word 0x14234bd2  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e618(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082219bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t sp1 = a0;
    (void)ext_0821e618(1, r1, a2, a3);
    r1 = sp1;
    return ext_08301508(0x14234bd2, r1, 6, a3);
}
