/*
 * fn_082d17c8 — S705 CM4 image, flash 0x082d17c8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   movs r2, #0
 *   movs r0, #1
 *   bl ext_081fd324
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0xb6
 *   b.w ext_0826404c
 *   .word 0x08328e16  @ pool +0x1c
 *   .word 0x08328df9  @ pool +0x20
 *   .word 0x0832677d  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d17c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fd324(1, 0x08328e16, 0, a3);
    return ext_0826404c(0x0832677d, 0x08328df9, 0xb6, a3);
}
