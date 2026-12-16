/*
 * fn_08261ae0 — S705 CM4 image, flash 0x08261ae0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x14]
 *   bl ext_081ff798
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .word 0x08261965  @ pool +0x18
 *   .word 0x060c09ca  @ pool +0x1c
 *   .word 0x083311a0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261ae0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x08261965;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    r0 = ext_081ff798(r0, a1, a2, a3);
    r3 = r0;
    r1 = 0x060c09ca;
    r0 = 0x083311a0;
    r2 = 1;
    return ext_08302348(r0, r1, r2, r3);
}
