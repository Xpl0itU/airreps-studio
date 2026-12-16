/*
 * fn_0821f958 — S705 CM4 image, flash 0x0821f958, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   movs r1, #0
 *   pop.w {r3, lr}
 *   mov r0, r1
 *   b.w ext_0821f23c
 *   .word 0x06082da0  @ pool +0x18
 *   .word 0x08330a30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f23c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f958(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x06082da0;
    uint32_t r0 = 0x08330a30;
    uint32_t r2 = 0;
    (void)ext_08302348(r0, r1, r2, a3);
    return ext_0821f23c(0, 0, 0, a3);
}
