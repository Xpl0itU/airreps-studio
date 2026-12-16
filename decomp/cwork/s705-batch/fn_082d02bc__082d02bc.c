/*
 * fn_082d02bc — S705 CM4 image, flash 0x082d02bc, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x60
 *   movs r1, #0
 *   bl ext_08262838
 *   pop.w {r3, lr}
 *   b.w ext_082d0088
 *   .word 0x142447c4  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0088(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d02bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x142447c4;
    uint32_t r2 = 0x60;
    uint32_t r1 = 0;
    r0 = ext_08262838(r0, r1, r2, a3);
    return ext_082d0088(r0, r1, r2, a3);
}
