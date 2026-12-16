/*
 * fn_08237220 — S705 CM4 image, flash 0x08237220, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0x14]
 *   mov r4, r0
 *   movs r2, #0
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08226e5c
 *   .word 0x0609a0ae  @ pool +0x18
 *   .word 0x083311f4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08226e5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08237220(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r1 = 0x0609a0aeu;
    uint32_t r2 = 0;
    (void)ext_08302348(0x083311f4u, r1, r2, a3);
    return ext_08226e5c(r4, r1, r2, a3);
}
