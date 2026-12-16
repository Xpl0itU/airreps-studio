/*
 * fn_0825a1a8 — S705 CM4 image, flash 0x0825a1a8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x14]
 *   push {r3, lr}
 *   add.w r2, r1, #0xc
 *   add.w r0, r1, #0x20
 *   bl ext_08242980
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 *   .word 0x1423ae80  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242980(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a1a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08242980(0x1423aea0, 0x1423ae80, 0x1423ae8c, a3);
    return r0 != 0 ? 1 : 0;
}
