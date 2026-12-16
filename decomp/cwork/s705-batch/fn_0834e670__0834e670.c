/*
 * fn_0834e670 — S705 CM4 image, flash 0x0834e670, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   mov r4, r0
 *   mov r2, r5
 *   mov r0, r1
 *   movs r1, #0
 *   bl ext_083567a4
 *   mov r1, r4
 *   mov r0, r5
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08356a70
 *   .word 0x14244f38  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083567a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08356a70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834e670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = 0x14244f38;
    uint32_t r2 = r5;
    uint32_t r0 = a1;
    uint32_t r1 = 0;
    r0 = ext_083567a4(r0, r1, r2, a3);
    r1 = r4;
    r0 = r5;
    return ext_08356a70(r0, r1, r2, a3);
}
