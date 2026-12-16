/*
 * fn_08203530 — S705 CM4 image, flash 0x08203530, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x1c]
 *   bl ext_081fcb00
 *   subs r4, r0, #0
 *   it ne
 *   movne r4, #1
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x8801000c  @ pool +0x20
 *   .word 0x060630aa  @ pool +0x24
 *   .word 0x083309f8  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203530(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fcb00(0x8801000c, a1, a2, a3);
    uint32_t r4 = (r0 != 0) ? 1 : 0;
    uint32_t r1 = 0x060630aa;
    r0 = 0x083309f8;
    uint32_t r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
