/*
 * fn_082d17a0 — S705 CM4 image, flash 0x082d17a0, 26 bytes.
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
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #0xa6
 *   bl ext_0826404c
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x08328db6  @ pool +0x1c
 *   .word 0x08328df9  @ pool +0x20
 *   .word 0x0832677d  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d17a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fd324(1, 0x08328db6, 0, a3);
    (void)ext_0826404c(0x0832677d, 0x08328df9, 0xa6, a3);
    return 0;
}
