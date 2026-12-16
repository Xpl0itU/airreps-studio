/*
 * fn_08235d50 — S705 CM4 image, flash 0x08235d50, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov.w r4, #0x400
 *   strd.w r1, r4, [sp]
 *   mov r3, r2
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #3
 *   bl ext_08302348
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x06099192  @ pool +0x1c
 *   .word 0x083309a4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08235d50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r1 = 0x06099192u;
    uint32_t r0 = 0x083309a4u;
    uint32_t r2 = 3;
    (void)ext_08302348(r0, r1, r2, r3);
    return 0x400u;
}
