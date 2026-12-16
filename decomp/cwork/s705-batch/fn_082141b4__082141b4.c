/*
 * fn_082141b4 — S705 CM4 image, flash 0x082141b4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_0820e964
 *   ldr r4, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   cmp r0, #0
 *   it ne
 *   movne r4, #0
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x03fffff1  @ pool +0x20
 *   .word 0x060772e3  @ pool +0x24
 *   .word 0x0833122c  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e964(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082141b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0820e964(a0, a1, a2, a3);
    uint32_t r4 = 0x03fffff1;
    uint32_t r1 = 0x060772e3;
    if (r0 != 0) {
        r4 = 0;
    }
    r0 = 0x0833122c;
    (void)ext_08302348(r0, r1, 1, r4);
    return r4;
}
