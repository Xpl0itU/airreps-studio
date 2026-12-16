/*
 * fn_081fa15c — S705 CM4 image, flash 0x081fa15c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08301c48
 *   .word 0x06026c87  @ pool +0x1c
 *   .word 0x08330af4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fa15c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r4 = a0;
    uint32_t r1 = 0x06026c87;
    uint32_t r0 = 0x08330af4;
    r0 = ext_08302348(r0, r1, 1, r3);
    r0 = r4;
    return ext_08301c48(r0, r1, 1, r3);
}
