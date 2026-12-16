/*
 * fn_08272294 — S705 CM4 image, flash 0x08272294, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0x18]
 *   mov r4, r0
 *   movs r2, #0
 *   ldr r0, [pc, #0x14]
 *   bl ext_081fc2c4
 *   mov r0, r4
 *   movs r1, #0x13
 *   pop.w {r4, lr}
 *   b.w ext_08272194
 *   .word 0x0604c2c0  @ pool +0x1c
 *   .word 0x08307987  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272194(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08272294(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_081fc2c4(0x08307987u, 0x0604c2c0u, 0, a3);
    return ext_08272194(r4, 0x13u, 0, a3);
}
